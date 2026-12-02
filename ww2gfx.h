#ifndef WW2GFX_H
#define WW2GFX_H
#ifdef WW2GFX_BUILD
#define GX __declspec(dllexport)
#else
#define GX __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C"{
#endif
GX int  gfx_version(void);
GX int  gfx_init(void);
GX void gfx_shutdown(void);
GX void gfx_apply(float dt);
GX void gfx_set_quality(int q);
GX int  gfx_shadow_init(int size);
GX void gfx_shadow_begin(const float*c3,const float*ld3,float extent,float*out16);
GX void gfx_shadow_end(void);
GX unsigned int gfx_shadow_tex(void);
GX const float* gfx_shadow_mvp(void);
#ifdef __cplusplus
}
#endif
#endif