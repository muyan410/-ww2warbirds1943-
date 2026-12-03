#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "ww2net.h"

#define MSG_REGISTER 1
#define MSG_WAIT     2
#define MSG_START    3
#define MSG_BATTLE   4
#define MSG_EVENT    5

#define PKT_BATTLE 0x41     // ww2.c net_send 类型; 载荷前 4 字节 = 发送者 slot 
#define PKT_EVENT  0x42

static SOCKET g_us = INVALID_SOCKET;   // UDP (局域网房主模式备用) 
static SOCKET g_ts = INVALID_SOCKET;   // TCP 匹配/中继 
static int  g_host = 0;
static int  g_myseat = -1;
static int  g_ready = 0;
static unsigned char g_hid = 1;
static SeatMap g_map;
static unsigned int   g_peer_ip[20];
static unsigned short g_peer_port[20];

// 匹配状态 
static int   g_mm_state = 0;
static int   g_mm_n = 0;
static float g_mm_cd = 30.0f;
static unsigned char g_mm_spec = 0;
static unsigned char g_inbuf[8192];
static int   g_inlen = 0;

static void (*g_sendcb)(unsigned int,unsigned short,const void*,int) = NULL;

static int  mmSend(const void *payload, int n);
static void mmSendTyped(unsigned char type, const void *payload, int n);
static void mmClose(void);
static void mmFrame(float dt);

// ---------------- UDP ---------------- 
static int udp_init(void){
    WSADATA w; struct sockaddr_in a;
    if(WSAStartup(MAKEWORD(2,2),&w)!=0) return 0;
    if(g_us==INVALID_SOCKET){
        g_us=socket(AF_INET,SOCK_DGRAM,0);
        if(g_us==INVALID_SOCKET) return 0;
        memset(&a,0,sizeof a); a.sin_family=AF_INET;
        a.sin_addr.s_addr=htonl(INADDR_ANY); a.sin_port=0;
        if(bind(g_us,(struct sockaddr*)&a,sizeof a)==SOCKET_ERROR){closesocket(g_us);g_us=INVALID_SOCKET;return 0;}
        { unsigned long m=1; ioctlsocket(g_us,FIONBIO,&m); }
    }
    return 1;
}
static void sendUDP(unsigned int ip,unsigned short port,const void*d,int n){
    struct sockaddr_in a;
    if(!ip||!port||g_us==INVALID_SOCKET||n<=0) return;
    memset(&a,0,sizeof a); a.sin_family=AF_INET; a.sin_addr.s_addr=ip; a.sin_port=port;
    sendto(g_us,(const char*)d,n,0,(struct sockaddr*)&a,sizeof a);
}
static int recvUDP(unsigned int*ip,unsigned short*port,unsigned char*buf,int cap){
    struct sockaddr_in a; int al=(int)sizeof a; int r;
    if(g_us==INVALID_SOCKET) return 0;
    r=recvfrom(g_us,(char*)buf,cap,0,(struct sockaddr*)&a,&al);
    if(r<=0) return 0;
    *ip=a.sin_addr.s_addr; *port=a.sin_port; return r;
}

// ---------------- 导出: 初始化/角色 ---------------- 
__declspec(dllexport) int netdll_init(void(*cb)(unsigned int,unsigned short,const void*,int)){
    g_sendcb=cb; return udp_init();
}
__declspec(dllexport) void netdll_host_role(unsigned char biome){
    if(!udp_init()) return;
    g_host=1; g_myseat=0; g_ready=0; g_mm_state=0;
    memset(&g_map,0,sizeof g_map);
    g_map.biome=biome; g_map.host_hid=g_hid;
    g_map.e[0].kind=1; g_map.e[0].spec=0; g_map.e[0].hid=g_hid;
}
__declspec(dllexport) void netdll_client_role(void){
    if(!udp_init()) return;
    g_host=0; g_myseat=-1; g_ready=0; g_mm_state=0;
    memset(&g_map,0,sizeof g_map);
}
__declspec(dllexport) int netdll_host_add_client(unsigned int ip,unsigned short port,unsigned char spec){
    int i;
    if(!g_host) return -1;
    for(i=1;i<20;i++) if(g_map.e[i].kind==1&&g_peer_ip[i]==ip&&g_peer_port[i]==port) return i;
    for(i=1;i<20;i++) if(g_map.e[i].kind==0){
        g_map.e[i].kind=1; g_map.e[i].spec=spec; g_map.e[i].hid=(unsigned char)(i+1);
        g_peer_ip[i]=ip; g_peer_port[i]=port;
        return i;
    }
    return -1;
}
__declspec(dllexport) int netdll_host_begin(void){
    unsigned char s[3]; int i;
    if(!g_host) return 0;
    s[0]=1; s[1]=g_map.biome; s[2]=(unsigned char)g_myseat;
    for(i=1;i<20;i++) if(g_map.e[i].kind==1&&g_peer_ip[i])
        sendUDP(g_peer_ip[i],g_peer_port[i],s,3);
    g_ready=1; return 1;
}
__declspec(dllexport) void netdll_packet(unsigned int ip,unsigned short port,const void*d,int n){
    const unsigned char*p=(const unsigned char*)d;
    if(!g_host||!p||n<1) return;
    if(p[0]==0){                         // 加入请求: [0][spec] 
        unsigned char spec = n>1 ? p[1] : 0;
        int seat=netdll_host_add_client(ip,port,spec);
        unsigned char ack[3];
        if(seat<0) return;
        ack[0]=2; ack[1]=(unsigned char)seat; ack[2]=g_map.biome;
        sendUDP(ip,port,ack,3);
    }else if(p[0]==3){                   // 客户端就绪 
        int i;
        for(i=1;i<20;i++) if(g_peer_ip[i]==ip&&g_peer_port[i]==port) g_ready=1;
    }
}

// ---------------- 导出: 座位表 ---------------- 
__declspec(dllexport) int netdll_match_ready(SeatMap*out,int*out_my_seat){
    if(!g_ready) return 0;
    if(out) *out=g_map;
    if(out_my_seat) *out_my_seat=g_myseat;
    return 1;
}
__declspec(dllexport) void netdll_host_set_seat(int seat,const NetSlot*s){
    if(g_host&&seat>=0&&seat<20&&s) g_map.e[seat].spec=s->spec;
}

// ---------------- 对局数据 ---------------- 
static void sendEventTo(unsigned int ip,unsigned short port,const NetEv*ev){
    unsigned char b[1+sizeof(NetEv)];
    b[0]=MSG_EVENT; memcpy(b+1,ev,sizeof(NetEv));
    sendUDP(ip,port,b,(int)sizeof b);
}
// 局域网房主模式: 收到客户端包 -> 换来源座位 -> 广播给其他人 
// 局域网房主模式: ww2.c 的 UDP 包 = [类型byte][发送者slot][载荷] 
static void handleBattleUDP(unsigned int ip,unsigned short port,const unsigned char*p,int n){
    int src=-1,i;
    unsigned char type; const unsigned char*body; int bn;
    if(!p||n<5) return;
    type=p[0]; body=p+1; bn=n-1;               // body = [slot][...] 
    if(g_host){
        if(type==0xFF){ src=body[0]; body++; bn--; }        // 已经是转发格式 
        else { src=netdll_host_add_client(ip,port,0); }
        if(src<0||src>=20) return;
        for(i=0;i<20;i++){
            if(i==src||!(g_map.e[i].kind==1&&g_peer_ip[i])) continue;
            unsigned char f[3+512]; int fn = bn<512?bn:512;
            f[0]=MSG_BATTLE; f[1]=(unsigned char)src; f[2]=type;
            memcpy(f+3,body,fn);
            sendUDP(g_peer_ip[i],g_peer_port[i],f,3+fn);
        }
    }else{
        // 客户端收到: [MSG_BATTLE][来源座位][原类型][载荷] -> 还原成 ww2.c 的 UDP 包 
        if(type!=MSG_BATTLE||bn<2) return;
        if(g_sendcb) g_sendcb(ip,port,body+1,bn-1);
        { int s=body[0]; if(s<20){ g_peer_ip[s]=ip; g_peer_port[s]=port; } }
    }
}
__declspec(dllexport) void netdll_tick(float dt,const NetSlot*my,int my_seat,NetSlot*out,unsigned int*mask,NetEv*evs,int*nev){
    unsigned char buf[1500]; unsigned int ip=0; unsigned short port=0; int r;
    (void)dt; (void)my_seat;
    if(nev) *nev=0;
    if(mask) *mask=0;
    if(out&&my) memcpy(out,my,sizeof(NetSlot));
    if(g_ts!=INVALID_SOCKET) mmFrame(dt);
    while((r=recvUDP(&ip,&port,buf,sizeof buf))>0){
        unsigned char t=buf[0];
        if(t==PKT_BATTLE){
            handleBattleUDP(ip,port,buf,r);
        }else if(t==PKT_EVENT&&r>=1+(int)sizeof(NetEv)){
            NetEv ev; memcpy(&ev,buf+1,sizeof(NetEv));
            if(g_sendcb) g_sendcb(ip,port,&ev,(int)sizeof ev);
            if(evs&&nev&&*nev<32) evs[(*nev)++]=ev;
        }
    }
    // 发送本机状态: 每 33ms 一次 
    if(my&&g_ready&&my_seat>=0&&my_seat<20){
        static DWORD last=0; DWORD now=GetTickCount();
        if(now-last>=33u||now<last){
            unsigned char body[1+sizeof(NetSlot)];
            last=now;
            body[0]=(unsigned char)my_seat;
            memcpy(body+1,my,sizeof(NetSlot));
            if(g_host){
                handleBattleUDP(0,0,body,(int)sizeof body);   // type 字段被忽略, 内部按房主处理 
            }else if(g_peer_ip[0]){
                unsigned char u[1+sizeof(NetSlot)+1];
                u[0]=PKT_BATTLE; memcpy(u+1,body,sizeof body);
                sendUDP(g_peer_ip[0],g_peer_port[0],u,(int)sizeof u);
            }else if(g_ts!=INVALID_SOCKET){
                mmSend(body,(int)sizeof body);   // dm_sendcb 加长度头 
            }
        }
    }
}
__declspec(dllexport) void netdll_push_event(unsigned char type,unsigned char seat,unsigned char a,unsigned char b){
    NetEv ev; ev.type=type; ev.ver=1; ev.seat=seat; ev.a=a; ev.b=b; ev.tick=0;
    if(g_host){
        int i; unsigned char f[1+sizeof(NetEv)];
        f[0]=PKT_EVENT; memcpy(f+1,&ev,sizeof ev);
        for(i=1;i<20;i++) if(g_map.e[i].kind==1&&g_peer_ip[i]) sendUDP(g_peer_ip[i],g_peer_port[i],f,(int)sizeof f);
    }else if(g_peer_ip[0]){
        sendEventTo(g_peer_ip[0],g_peer_port[0],&ev);
    }else if(g_ts!=INVALID_SOCKET){
        mmSendTyped(MSG_EVENT,&ev,(int)sizeof ev);
    }
}

// ---------------- TCP 匹配/中继 ---------------- 
static void mmClose(void){
    if(g_ts!=INVALID_SOCKET){ closesocket(g_ts); g_ts=INVALID_SOCKET; }
    g_inlen=0;
}
// 帧格式与 ww2.c dm_sendcb 一致: [len_lo][len_hi][payload...] 
static int mmSend(const void*payload,int n){
    unsigned char hdr[2];
    if(g_ts==INVALID_SOCKET||n<0||n>65535) return 0;
    hdr[0]=(unsigned char)(n&255); hdr[1]=(unsigned char)((n>>8)&255);
    if(send(g_ts,(const char*)hdr,2,0)==SOCKET_ERROR) return 0;
    if(n>0&&send(g_ts,(const char*)payload,n,0)==SOCKET_ERROR) return 0;
    return 1;
}
static void mmSendTyped(unsigned char type,const void*payload,int n){
    unsigned char buf[2+sizeof(NetSlot)];
    if(n<0||n+1>(int)sizeof buf) return;
    buf[0]=(unsigned char)((n+1)&255); buf[1]=(unsigned char)(((n+1)>>8)&255);
    buf[2]=type;
    if(n>0) memcpy(buf+3,payload,n);
    if(send(g_ts,(const char*)buf,n+3,0)==SOCKET_ERROR) mmClose();
}
static void mmOnStart(const unsigned char*d,int n){
    // 服务器格式: cnt(1) biome(1) seat(1) hid(1) rsv(1) names[20][16]
    int i,cnt;
    if(n<5) return;
    cnt=d[0]; if(cnt>20) cnt=20;
    g_map.biome=d[1]; g_myseat=(signed char)d[2];
    for(i=0;i<20;i++){
        g_map.e[i].kind = (i<cnt)?1:0;
        g_map.e[i].spec = 0;             // 服务器暂未发机型, 待补
        g_map.e[i].hid  = (unsigned char)(i+1);
    }
    g_ready=1; g_mm_state=3;
    printf("[ww2net] START biome=%d seat=%d players=%d\n",g_map.biome,g_myseat,cnt);
}
static void mmFrame(float dt){
    int r;
    (void)dt;
    if(g_ts==INVALID_SOCKET) return;
    r=recv(g_ts,(char*)g_inbuf+g_inlen,(int)sizeof(g_inbuf)-g_inlen,0);
    if(r>0) g_inlen+=r;
    else if(r==0||(r==SOCKET_ERROR&&WSAGetLastError()!=WSAEWOULDBLOCK)){
        printf("[ww2net] 匹配连接断开\n"); mmClose(); g_mm_state=0; g_ready=0; return;
    }
    while(g_inlen>=2){
        int need=g_inbuf[0]|(g_inbuf[1]<<8);
        unsigned char msgType; int n;
        if(need<=0||need>1500){ mmClose(); g_mm_state=0; g_ready=0; return; }
        if(g_inlen<2+need) break;
        msgType=g_inbuf[2]; n=need-1;
        if(msgType==MSG_WAIT&&n>=2){
            g_mm_n=g_inbuf[3]; g_mm_cd=(float)g_inbuf[4]; g_mm_state=2;
        }else if(msgType==MSG_START){
            mmOnStart(g_inbuf+3,n);
        }else if(msgType==MSG_BATTLE&&n>=2){
            // [来源座位][ww2.c 原始 UDP 包] -> 交给 dm_sendcb  
            if(g_sendcb) g_sendcb(0,0,g_inbuf+4,n-1);   // 去掉来源座位 
        }else if(msgType==MSG_EVENT&&n>=(int)sizeof(NetEv)){
            // [来源座位][NetEv] -> [PKT_EVENT][NetEv] 
            unsigned char o[1+sizeof(NetEv)];
            o[0]=PKT_EVENT; memcpy(o+1,g_inbuf+4,sizeof(NetEv));
            if(g_sendcb) g_sendcb(0,0,o,(int)sizeof o);
        }
        g_inlen-=2+need;
        memmove(g_inbuf,g_inbuf+2+need,g_inlen);
    }
}
// ww2.c TCP 连上后调用: 接管 socket 并发登记 
__declspec(dllexport) void netdll_relay_begin(unsigned long long s,unsigned char spec){
    unsigned long m=1;
    if(g_ts!=INVALID_SOCKET&&g_ts!=(SOCKET)(unsigned long long)s) mmClose();
    g_ts=(SOCKET)(unsigned long long)s;
    g_host=0; g_ready=0; g_mm_state=1; g_mm_spec=spec; g_inlen=0; g_myseat=-1;
    memset(&g_map,0,sizeof g_map);
    ioctlsocket(g_ts,FIONBIO,&m);
    mmSendTyped(MSG_REGISTER,&spec,1);
    printf("[ww2net] 已登记 spec=%d\n",spec);
}
__declspec(dllexport) void netdll_relay_stop(void){ mmClose(); g_mm_state=0; g_ready=0; }

// mm_begin / mm_cancel / mm_status / mm_tick: ww2.c 当前没调用, 保留以防以后用 
__declspec(dllexport) void netdll_mm_begin(unsigned int ip,unsigned short port,unsigned char spec){
    struct sockaddr_in a; unsigned long m=1;
    mmClose();
    if(!udp_init()) return;
    g_host=0; g_ready=0; g_myseat=-1; g_mm_spec=spec; g_mm_n=0; g_mm_cd=30.0f; g_mm_state=1;
    memset(&g_map,0,sizeof g_map);
    g_ts=socket(AF_INET,SOCK_STREAM,0);
    if(g_ts==INVALID_SOCKET){ g_mm_state=0; return; }
    ioctlsocket(g_ts,FIONBIO,&m);
    memset(&a,0,sizeof a); a.sin_family=AF_INET; a.sin_addr.s_addr=ip; a.sin_port=port;
    connect(g_ts,(struct sockaddr*)&a,sizeof a);
    mmSendTyped(MSG_REGISTER,&spec,1);
}
__declspec(dllexport) void netdll_mm_cancel(void){ mmClose(); g_mm_state=0; g_ready=0; }
__declspec(dllexport) void netdll_mm_status(int*n,float*cd,int*st){
    if(n) *n=g_mm_n;
    if(cd) *cd=g_mm_cd;
    if(st) *st=g_mm_state;
}
__declspec(dllexport) void netdll_mm_tick(float dt){ mmFrame(dt); }
