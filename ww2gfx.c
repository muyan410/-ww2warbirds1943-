#ifndef WW2GFX_BUILD
#define WW2GFX_BUILD
#endif
#include <windows.h>
#include <GL/gl.h>
#include <stdio.h>
#include <math.h>             // 【新增】解决 sqrtf 未声明
#include "ww2gfx.h"

// 【新增】补全 Windows 老 gl.h 缺失的现代 OpenGL 常量
#ifndef GL_DEPTH_COMPONENT24
#define GL_DEPTH_COMPONENT24 0x81A6
#endif
#ifndef GL_DEPTH_ATTACHMENT
#define GL_DEPTH_ATTACHMENT 0x8D00
#endif
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif
#ifndef GL_FRAMEBUFFER
#define GL_FRAMEBUFFER 0x8D40
#define GL_READ_FRAMEBUFFER 0x8CA8
#define GL_DRAW_FRAMEBUFFER 0x8CA9
#define GL_COLOR_ATTACHMENT0 0x8CE0
#endif

typedef char GLchar;
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif
#ifndef GL_FRAMEBUFFER
#define GL_FRAMEBUFFER 0x8D40
#define GL_READ_FRAMEBUFFER 0x8CA8
#define GL_DRAW_FRAMEBUFFER 0x8CA9
#define GL_COLOR_ATTACHMENT0 0x8CE0
#endif
#ifndef GL_FRAGMENT_SHADER
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_TEXTURE0 0x84C0
#define GL_TEXTURE1 0x84C1
#endif

// === 现代 OpenGL 函数指针声明 ===
typedef void (APIENTRY *PFNGLBLITFB)(GLint,GLint,GLint,GLint,GLint,GLint,GLint,GLint,GLbitfield,GLenum);
typedef void (APIENTRY *PFNGLBINDFB)(GLenum,GLuint);
typedef void (APIENTRY *PFNGLGENFB)(GLsizei,GLuint*);
typedef void (APIENTRY *PFNGLFBTEX)(GLenum,GLenum,GLenum,GLuint,GLint);
typedef GLuint (APIENTRY *PFNGLCSH)(GLenum);
typedef void (APIENTRY *PFNGLSSH)(GLuint,GLsizei,const GLchar**,const GLint*);
typedef void (APIENTRY *PFNGLCOMP)(GLuint);
typedef void (APIENTRY *PFNGLGSIV)(GLuint,GLenum,GLint*);
typedef GLuint (APIENTRY *PFNGLCPR)(void);
typedef void (APIENTRY *PFNGLATT)(GLuint,GLuint);
typedef void (APIENTRY *PFNGLLINK)(GLuint);
typedef void (APIENTRY *PFNGLUSE)(GLuint);
typedef GLint (APIENTRY *PFNGLULOC)(GLuint,const GLchar*);
typedef void (APIENTRY *PFNGLU1I)(GLint,GLint);
typedef void (APIENTRY *PFNGLU1F)(GLint,GLfloat);
typedef void (APIENTRY *PFNGLU2FV)(GLint,GLsizei,const GLfloat*);
typedef void (APIENTRY *PFNGLACT)(GLenum);

static PFNGLBLITFB xBlit; static PFNGLBINDFB xBindFB; static PFNGLGENFB xGenFB; static PFNGLFBTEX xFBTex;
static PFNGLCSH xCSH; static PFNGLSSH xSSH; static PFNGLCOMP xCOMP; static PFNGLGSIV xGSIV;
static PFNGLCPR xCPR; static PFNGLATT xATT; static PFNGLLINK xLINK; static PFNGLUSE xUSE;
static PFNGLULOC xULOC; static PFNGLU1I xU1I; static PFNGLU1F xU1F; static PFNGLU2FV xU2FV; static PFNGLACT xACT;

static GLuint fboScene,fboA,fboB,texScene,texA,texB;
static GLuint pComp,pBright,pBlur; static GLint uScene,uBloom,uVig,uTexB,uDir,uTime,uQc,uResC;
static int W=0,H=0,ready=0,quality=2;

static const char* SRC_BRIGHT = "#version 120\nuniform sampler2D uScene;void main(){vec3 c=texture2D(uScene,gl_TexCoord[0].xy).rgb;float l=dot(c,vec3(0.2126,0.7152,0.0722));gl_FragColor=vec4(c*smoothstep(0.55,1.15,l),1.0);}";
static const char* SRC_BLUR = "#version 120\nuniform sampler2D uTex;uniform vec2 uDir;void main(){vec2 uv=gl_TexCoord[0].xy;vec3 s=texture2D(uTex,uv).rgb*0.227;s+=(texture2D(uTex,uv+uDir*1.3846).rgb+texture2D(uTex,uv-uDir*1.3846).rgb)*0.3162;s+=(texture2D(uTex,uv+uDir*3.2308).rgb+texture2D(uTex,uv-uDir*3.2308).rgb)*0.0702;gl_FragColor=vec4(s,1.0);}";
static const char* SRC_COMP = "#version 120\nuniform sampler2D uScene;\nuniform sampler2D uBloom;\nuniform float uVig;\nuniform float uTime;\nuniform int uQ;\nuniform vec2 uRes;\nfloat hash(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);}\nfloat vnoise(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.0-2.0*f);return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+vec2(1,1)),f.x),f.y);}\nfloat fbm(vec2 p){float s=0.0,a=0.5;for(int k=0;k<4;k++){s+=a*vnoise(p);p*=2.03;a*=0.5;}return s;}\nvoid main(){\nvec2 uv=gl_TexCoord[0].xy;\nvec3 c0=texture2D(uScene,uv).rgb;\nvec3 c=c0;\nif(uQ>=2){vec2 px=1.0/uRes;vec3 n=(texture2D(uScene,uv+vec2(px.x,0.0)).rgb+texture2D(uScene,uv-vec2(px.x,0.0)).rgb+texture2D(uScene,uv+vec2(0.0,px.y)).rgb+texture2D(uScene,uv-vec2(0.0,px.y)).rgb)*0.25;c=c+(c-n)*0.35;float l0=dot(c,vec3(0.2126,0.7152,0.0722));c+=pow(clamp(l0,0.0,1.0),4.0)*0.10*vec3(1.0,0.98,0.94);c+=texture2D(uBloom,uv).rgb*0.18;}\nif(uQ>=1){vec3 a=c*1.02;a=(a*(2.51*a+0.03))/(a*(2.43*a+0.59)+0.14);c=mix(c,a,0.65);vec2 q=uv-0.5;c*=1.0-uVig*dot(q,q);}\nif(uQ>=3){float sky=smoothstep(0.45,0.85,uv.y);float t=uTime*0.008;float f=fbm(uv*vec2(5.0,10.0)+vec2(t,t*0.3));float cl=smoothstep(0.60,0.80,f)*sky*0.35;c=mix(c,vec3(0.95,0.97,1.0)*max(dot(c,vec3(0.3)),0.75),cl);float haze=exp(-uv.y*5.0)*0.10;c=mix(c,vec3(0.72,0.76,0.84),haze);}\ngl_FragColor=vec4(c,1.0);\n}";

static GLuint mkprog(const char*src){
    GLuint s=xCSH(GL_FRAGMENT_SHADER);
    const GLchar* srcPtr = (const GLchar*)src;
    xSSH(s,1,&srcPtr,0);
    xCOMP(s); GLint ok=0; xGSIV(s,GL_COMPILE_STATUS,&ok);
    if(!ok){printf("[gfx] shader compile fail\n");return 0;}
    GLuint p=xCPR(); xATT(p,s); xLINK(p); ok=0; xGSIV(s,GL_COMPILE_STATUS,&ok);
    if(!ok){printf("[gfx] link fail\n");return 0;}
    return p;
}
static void quad(void){glBegin(GL_QUADS);glTexCoord2f(0,0);glVertex2f(-1,-1);glTexCoord2f(1,0);glVertex2f(1,-1);glTexCoord2f(1,1);glVertex2f(1,1);glTexCoord2f(0,1);glVertex2f(-1,1);glEnd();}
static void mktx(GLuint*t,GLuint*f,int w,int h){
    glGenTextures(1,t); glBindTexture(GL_TEXTURE_2D,*t);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,0);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    xGenFB(1,f); xBindFB(GL_FRAMEBUFFER,*f);
    xFBTex(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,*t,0);
    xBindFB(GL_FRAMEBUFFER,0);
}
static void recreate(int w,int h){
    W=w; H=h;
    if(texScene){glDeleteTextures(1,&texScene);glDeleteTextures(1,&texA);glDeleteTextures(1,&texB);}
    mktx(&texScene,&fboScene,w,h); mktx(&texA,&fboA,w/2,h/2); mktx(&texB,&fboB,w/2,h/2);
}

GX int gfx_version(void){return 1;}
GX int gfx_init(void){
    xBlit=(PFNGLBLITFB)wglGetProcAddress("glBlitFramebuffer"); xBindFB=(PFNGLBINDFB)wglGetProcAddress("glBindFramebuffer");
    xGenFB=(PFNGLGENFB)wglGetProcAddress("glGenFramebuffers"); xFBTex=(PFNGLFBTEX)wglGetProcAddress("glFramebufferTexture2D");
    xCSH=(PFNGLCSH)wglGetProcAddress("glCreateShader"); xSSH=(PFNGLSSH)wglGetProcAddress("glShaderSource");
    xCOMP=(PFNGLCOMP)wglGetProcAddress("glCompileShader"); xGSIV=(PFNGLGSIV)wglGetProcAddress("glGetShaderiv");
    xCPR=(PFNGLCPR)wglGetProcAddress("glCreateProgram"); xATT=(PFNGLATT)wglGetProcAddress("glAttachShader");
    xLINK=(PFNGLLINK)wglGetProcAddress("glLinkProgram"); xUSE=(PFNGLUSE)wglGetProcAddress("glUseProgram");
    xULOC=(PFNGLULOC)wglGetProcAddress("glGetUniformLocation"); xU1I=(PFNGLU1I)wglGetProcAddress("glUniform1i");
    xU1F=(PFNGLU1F)wglGetProcAddress("glUniform1f"); xU2FV=(PFNGLU2FV)wglGetProcAddress("glUniform2fv");
    xACT=(PFNGLACT)wglGetProcAddress("glActiveTexture");

    if(!xBlit||!xBindFB||!xGenFB||!xFBTex||!xCSH||!xSSH||!xCOMP||!xGSIV||!xCPR||!xATT||!xLINK||!xUSE||!xULOC||!xU1I||!xU1F||!xU2FV||!xACT){
        printf("[gfx] wglGetProcAddress missing modern GL funcs\n"); return 0;
    }
    pBright=mkprog(SRC_BRIGHT); pBlur=mkprog(SRC_BLUR); pComp=mkprog(SRC_COMP);
    if(!pBright||!pBlur||!pComp) return 0;
    uScene=xULOC(pComp,"uScene"); uBloom=xULOC(pComp,"uBloom"); uVig=xULOC(pComp,"uVig");uTime=xULOC(pComp,"uTime");uQc=xULOC(pComp,"uQ");uResC=xULOC(pComp,"uRes");
    uTexB=xULOC(pBlur,"uTex"); uDir=xULOC(pBlur,"uDir");
    ready=1;gfx_shadow_init(2048); printf("[gfx] phase1 pipeline ready (tonemap+bloom+vignette)\n"); return 1;
}
GX void gfx_shutdown(void){ready=0;}
GX void gfx_set_quality(int q){quality=q;}
GX void gfx_apply(float dt){
    GLint vp[4]; (void)dt;
    if(!ready||quality<=0) return;
    glGetIntegerv(GL_VIEWPORT,vp);
    if(vp[2]<64||vp[3]<64) return;
    if(vp[2]!=W||vp[3]!=H) recreate(vp[2],vp[3]);
    glDisable(GL_DEPTH_TEST);
    xBindFB(GL_READ_FRAMEBUFFER,0); xBindFB(GL_DRAW_FRAMEBUFFER,fboScene);
    xBlit(0,0,W,H,0,0,W,H,GL_COLOR_BUFFER_BIT,GL_NEAREST);
    glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); glOrtho(-1,1,-1,1,-1,1);
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();

    xBindFB(GL_FRAMEBUFFER,fboA); xUSE(pBright); xACT(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D,texScene); xU1I(xULOC(pBright,"uScene"),0); quad();
    xBindFB(GL_FRAMEBUFFER,fboB); xUSE(pBlur); glBindTexture(GL_TEXTURE_2D,texA); xU1I(uTexB,0); {GLfloat d[2]={2.0f/W,0}; xU2FV(uDir,1,d);} quad();
    xBindFB(GL_FRAMEBUFFER,fboA); glBindTexture(GL_TEXTURE_2D,texB); {GLfloat d[2]={0,2.0f/H}; xU2FV(uDir,1,d);} quad();

    xBindFB(GL_FRAMEBUFFER,0); xUSE(pComp);
    xACT(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D,texScene); xU1I(uScene,0);
    xACT(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D,texA); xU1I(uBloom,1);
    xU1F(uVig,0.10f);xU1I(uQc,quality);{GLfloat rr[2];rr[0]=(GLfloat)W;rr[1]=(GLfloat)H;xU2FV(uResC,1,rr);}static float accT=0.0f;accT+=dt;xU1F(uTime,accT);quad();

    xACT(GL_TEXTURE0); xUSE(0);
    glMatrixMode(GL_MODELVIEW); glPopMatrix(); glMatrixMode(GL_PROJECTION); glPopMatrix();
    glEnable(GL_DEPTH_TEST);
}
/* ================= Phase 2: 阴影服务 (dll自有阴影FBO+光照投影) ================= */
static GLuint shFBO2=0,shDepth2=0;static int shSize=0;static float shMVP2[16];
static void gm_ident(float*m){int i;for(i=0;i<16;i++)m[i]=0.0f;m[0]=m[5]=m[10]=m[15]=1.0f;}
static void gm_mul(float*o,const float*a,const float*b){float t[16];int c,r,k;for(c=0;c<4;c++)for(r=0;r<4;r++){float s=0.0f;for(k=0;k<4;k++)s+=a[k*4+r]*b[c*4+k];t[c*4+r]=s;}for(k=0;k<16;k++)o[k]=t[k];}
static void gm_lookat(float*m,const float*e,const float*c){
    float f[3]={c[0]-e[0],c[1]-e[1],c[2]-e[2]};float fl=sqrtf(f[0]*f[0]+f[1]*f[1]+f[2]*f[2]);if(fl<1e-6f)fl=1.0f;f[0]/=fl;f[1]/=fl;f[2]/=fl;
    float up[3]={0.0f,1.0f,0.0f};float s[3]={f[1]*up[2]-f[2]*up[1],f[2]*up[0]-f[0]*up[2],f[0]*up[1]-f[1]*up[0]};
    float sl=sqrtf(s[0]*s[0]+s[1]*s[1]+s[2]*s[2]);
    if(sl<1e-6f){up[0]=1.0f;up[1]=0.0f;up[2]=0.0f;s[0]=f[1]*up[2]-f[2]*up[1];s[1]=f[2]*up[0]-f[0]*up[2];s[2]=f[0]*up[1]-f[1]*up[0];sl=sqrtf(s[0]*s[0]+s[1]*s[1]+s[2]*s[2]);if(sl<1e-6f)sl=1.0f;}
    s[0]/=sl;s[1]/=sl;s[2]/=sl;
    float u[3]={s[1]*f[2]-s[2]*f[1],s[2]*f[0]-s[0]*f[2],s[0]*f[1]-s[1]*f[0]};
    m[0]=s[0];m[1]=u[0];m[2]=-f[0];m[3]=0.0f;
    m[4]=s[1];m[5]=u[1];m[6]=-f[1];m[7]=0.0f;
    m[8]=s[2];m[9]=u[2];m[10]=-f[2];m[11]=0.0f;
    m[12]=-(s[0]*e[0]+s[1]*e[1]+s[2]*e[2]);
    m[13]=-(u[0]*e[0]+u[1]*e[1]+u[2]*e[2]);
    m[14]=(f[0]*e[0]+f[1]*e[1]+f[2]*e[2]);
    m[15]=1.0f;}
static void gm_ortho(float*m,float l,float r,float b,float t,float n,float f){gm_ident(m);m[0]=2.0f/(r-l);m[5]=2.0f/(t-b);m[10]=-2.0f/(f-n);m[12]=-(r+l)/(r-l);m[13]=-(t+b)/(t-b);m[14]=-(f+n)/(f-n);}
GX int gfx_shadow_init(int size){
    if(!ready||shFBO2)return shFBO2?1:0;
    glGenTextures(1,&shDepth2);
    glBindTexture(GL_TEXTURE_2D,shDepth2);
    glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT24,size,size,0,GL_DEPTH_COMPONENT,GL_FLOAT,0);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    xGenFB(1,&shFBO2);
    xBindFB(GL_FRAMEBUFFER,shFBO2);
    xFBTex(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,shDepth2,0);
    glDrawBuffer(GL_NONE);glReadBuffer(GL_NONE);
    xBindFB(GL_FRAMEBUFFER,0);
    shSize=size;gm_ident(shMVP2);
    printf("[gfx] shadow service ready (depth %dx%d, dll-owned)\n",size,size);
    return 1;}
GX void gfx_shadow_begin(const float*c3,const float*ld3,float extent,float*out16){
    float lv[16],lp[16];float e[3];
    if(!shFBO2){if(out16)gm_ident(out16);return;}
    e[0]=c3[0]+ld3[0]*3000.0f;e[1]=c3[1]+ld3[1]*3000.0f;e[2]=c3[2]+ld3[2]*3000.0f;
    gm_lookat(lv,e,c3);
    gm_ortho(lp,-extent,extent,-extent,extent,1.0f,11000.0f);
    gm_mul(shMVP2,lp,lv);
    if(out16)memcpy(out16,shMVP2,64);
    xBindFB(GL_FRAMEBUFFER,shFBO2);
    glViewport(0,0,shSize,shSize);
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);}
GX void gfx_shadow_end(void){if(!shFBO2)return;xBindFB(GL_FRAMEBUFFER,0);}
GX unsigned int gfx_shadow_tex(void){return shDepth2;}
GX const float* gfx_shadow_mvp(void){return shMVP2;}