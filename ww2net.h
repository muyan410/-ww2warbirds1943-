#ifndef WW2NET_H
#define WW2NET_H
#pragma pack(push,1)
typedef struct{float px,py,pz,yaw,pitch,roll,spd,thr;unsigned char alive,spec,ce,ca,cr,pad;}NetSlot; /*32B*/
typedef struct{unsigned char kind,spec,hid;}SeatEnt;   /*kind:0=AI 1=真人; seat=side*10+idx*/
typedef struct{unsigned char biome,host_hid;SeatEnt e[20];}SeatMap;
typedef struct{unsigned char type,ver,seat,a,b;unsigned short tick;}NetEv;
#pragma pack(pop)
#ifdef __cplusplus
extern "C"{
#endif
 int  netdll_init(void(*sendcb)(unsigned int,unsigned short,const void*,int));
 void netdll_host_role(unsigned char biome);
 void netdll_client_role(void);
 int  netdll_host_add_client(unsigned int ip,unsigned short port,unsigned char spec);
 int  netdll_host_begin(void);
 void netdll_packet(unsigned int ip,unsigned short port,const void*d,int n);
 int  netdll_match_ready(SeatMap*out,int*out_my_seat);
 void netdll_host_set_seat(int seat,const NetSlot*s);
 void netdll_tick(float dt,const NetSlot*my,int my_seat,NetSlot*out,unsigned int*mask,NetEv*evs,int*nev);
 void netdll_push_event(unsigned char type,unsigned char seat,unsigned char a,unsigned char b);
#ifdef __cplusplus
}
 void netdll_mm_begin(unsigned int,unsigned short,unsigned char);
 void netdll_mm_cancel(void);
 void netdll_mm_status(int*,float*,int*);
 void netdll_mm_tick(float);
 void netdll_relay_begin(unsigned long long,unsigned char);
 void netdll_relay_stop(void);
#endif
#endif