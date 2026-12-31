// Subset of the stable SDL2 and desktop GL ABIs. Only the shared libraries are needed.
#include <initializer_list>
#include <algorithm>
#include <vector>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <unistd.h>
#include <zlib.h>
using u32=uint32_t;
using u8=uint8_t;
using Window=void*;
union Event {
 u32 type;
 struct {u32 type,ts,window;u8 state,repeat,pad[2];int code,key;unsigned short mod;} key;
 struct {u32 type,ts,window,id,buttons; int x,y,dx,dy;} motion;
 struct {u32 type,ts,window,id;u8 button,state,count,pad;int x,y;} click;
 struct {u32 type,ts,window,id;int x,y;u32 direction;} wheel;
 struct {u32 type,ts,window;u8 action;} window;
 uint64_t data[8];
};
struct AudioSpec {int freq; unsigned short format;u8 channels,silence;unsigned short samples,pad;u32 size; void(*callback)(void*,u8*,int);void*ud;};
extern "C" {
int SDL_Init(u32);int SDL_InitSubSystem(u32);void SDL_Quit();const char* SDL_GetError();
int SDL_GL_SetAttribute(int,int); Window SDL_CreateWindow(const char*,int,int,int,int,u32);void* SDL_GL_CreateContext(Window);
int SDL_GL_SetSwapInterval(int);void SDL_GL_SwapWindow(Window);void SDL_GL_GetDrawableSize(Window,int*,int*);void SDL_GetWindowSize(Window,int*,int*);
u32 SDL_GetWindowFlags(Window);int SDL_SetWindowFullscreen(Window,u32);void SDL_GL_DeleteContext(void*);void SDL_DestroyWindow(Window);
const u8* SDL_GetKeyboardState(int*); int SDL_PollEvent(Event*); int SDL_SetRelativeMouseMode(int);int SDL_ShowCursor(int);int SDL_SetHint(const char*,const char*);
uint64_t SDL_GetPerformanceCounter();uint64_t SDL_GetPerformanceFrequency();void SDL_Delay(u32);
u32 SDL_OpenAudioDevice(const char*,int,const AudioSpec*,AudioSpec*,int);void SDL_CloseAudioDevice(u32);void SDL_PauseAudioDevice(u32,int);void SDL_LockAudioDevice(u32);void SDL_UnlockAudioDevice(u32);
void glPolygonMode(u32,u32);
void glClearColor(float,float,float,float);void glClear(u32);void glEnable(u32);void glDisable(u32);void glDepthMask(u8);void glDepthFunc(u32);void glBlendFunc(u32,u32);void glViewport(int,int,int,int);
void glGenVertexArrays(int,u32*);void glBindVertexArray(u32);void glGenBuffers(int,u32*);void glBindBuffer(u32,u32);void glBufferData(u32,long,const void*,u32);
void glVertexAttribPointer(u32,int,u32,u8,int,const void*);void glEnableVertexAttribArray(u32);void glDrawArrays(u32,int,int);void glMultiDrawArrays(u32,const int*,const int*,int);
u32 glCreateShader(u32);void glShaderSource(u32,int,const char*const*,const int*);void glCompileShader(u32);void glGetShaderiv(u32,u32,int*);void glGetShaderInfoLog(u32,int,int*,char*);
u32 glCreateProgram();void glAttachShader(u32,u32);void glLinkProgram(u32);void glGetProgramiv(u32,u32,int*);void glGetProgramInfoLog(u32,int,int*,char*);void glUseProgram(u32);void glDeleteShader(u32);
int glGetUniformLocation(u32,const char*);void glUniform1i(int,int);void glUniform1f(int,float);void glUniform2f(int,float,float);void glUniform3f(int,float,float,float);void glUniformMatrix4fv(int,int,u8,const float*);
void glActiveTexture(u32);void glGenTextures(int,u32*);void glBindTexture(u32,u32);void glTexImage2D(u32,int,int,int,int,int,u32,u32,const void*);void glTexImage3D(u32,int,int,int,int,int,int,u32,u32,const void*);void glTexParameteri(u32,u32,int);void glGenerateMipmap(u32);void glDeleteTextures(int,const u32*);
void glGenFramebuffers(int,u32*);void glDeleteFramebuffers(int,const u32*);void glBindFramebuffer(u32,u32);void glFramebufferTexture2D(u32,u32,u32,u32,int);u32 glCheckFramebufferStatus(u32);void glDrawBuffer(u32);void glReadBuffer(u32);
void glGetIntegerv(u32,int*);void glGetFloatv(u32,float*);void glTexParameterf(u32,u32,float);void glGetTexLevelParameteriv(u32,int,u32,int*);void glTexBuffer(u32,u32,u32);void glDrawElements(u32,int,u32,const void*);
void glTransformFeedbackVaryings(u32,int,const char*const*,u32);void glBindBufferBase(u32,u32,u32);void glBeginTransformFeedback(u32);void glEndTransformFeedback();void glGetBufferSubData(u32,long,long,void*);void glDeleteBuffers(int,const u32*);void glDeleteProgram(u32);
void glFinish();void glReadPixels(int,int,int,int,u32,u32,void*);void glPixelStorei(u32,int);u32 glGetError();const u8* glGetString(u32);const u8* glGetStringi(u32,u32);
}
constexpr int TRI=4,FLOAT=0x1406,UB=0x1401,ARRAY=0x8892,T2=0xde1,TA=0x8c1a,T0=0x84c0,FB=0x8d40,RGB=0x1907,RGBA=0x1908,RED=0x1903,DEPTH=0x1902,DT=0xb71,BLEND=0xbe2;
constexpr float PI=3.14159265359f,TAU=PI*2;
inline float mn(float a,float b){return a<b?a:b;}
inline float mx(float a,float b){return a>b?a:b;}
inline float lim(float a,float l=0,float h=1){return mn(mx(a,l),h);}
inline float sq(float a){return a*a;}
inline float lerp(float a,float b,float t){return a+(b-a)*t;}
u32 seed=345677;
float rnd(){seed=1664525*seed+1013904223;return (seed>>8)*(1.f/16777216.f);}
float R(float a,float b){return lerp(a,b,rnd());}
struct V{
 float x,y,z;
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(float b)const{return {x*b,y*b,z*b};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator/(float b)const{return *this*(1/b);}
};
V X={1,0,0},Y={0,1,0},Z={0,0,1},white={1,1,1};
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float len(V a){return sqrtf(dot(a,a));}
V norm(V a){return a/mx(.000001,len(a));}
V mix(V a,V b,float f){return a+(b-a)*f;}
V wheel(float a){return {cosf(a),sinf(a),0};}
V flat(float a){return {cosf(a),0,sinf(a)};}
struct Mat{
 float m[16];
 Mat operator*(const Mat&b)const{Mat c={};for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++)c.m[4*i+j]+=m[k*4+j]*b.m[i*4+k];return c;}
};
Mat view(V p,V d,V up=Y){
 V a=norm(cross(d,up)),b=cross(a,d);
 return {{a.x,b.x,-d.x,0,a.y,b.y,-d.y,0,a.z,b.z,-d.z,0,-dot(a,p),-dot(b,p),dot(d,p),1}};
}
Mat perspective(float f,float asp,float n=.06f,float z=570.f){
 return {{f/asp,0,0,0,0,f,0,0,0,0,-(z+n)/(z-n),-1,0,0,-2*z*n/(z-n),0}};
}
Mat ortho(float r,float h){return {{1/r,0,0,0,0,1/r,0,0,0,0,-1/h,0,0,0,0,1}};}
void fail(const char*msg){fprintf(stderr,"Kızıl Eşik | %s\n",msg);exit(1);}
void* readfile(const char*name,long*size=nullptr){
 FILE*f=fopen(name,"rb"); if(!f)fail(name); fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);
 char*s=(char*)malloc(n+1);if(!s||fread(s,1,n,f)!=(size_t)n)fail(name);s[n]=0;fclose(f);if(size)*size=n;return s;
}
int zone=0,loadedZone=-1;
float redHit=0,slowFx=0;
int cameraMode=0;
void drawCast();
void prepCast();
void contactUniforms();
bool inFight();
extern "C" void glUniform4fv(int,int,const float*);
extern "C" void glDrawArraysInstanced(u32,int,int,int);
