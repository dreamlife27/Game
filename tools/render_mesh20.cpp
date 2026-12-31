// CPU z-buffer technical render for systems without a working Blender EGL context.
#include <vector>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <cstdint>
struct V{float x,y,z,r,g,b;};struct T{uint32_t a,b,c;};struct E{uint32_t a,b;};
int main(int argc,char**argv){
 if(argc!=3)return 1;FILE*f=fopen(argv[1],"rb");if(!f)return 2;
 uint32_t w,h,n,nt,ne;fread(&w,4,1,f);fread(&h,4,1,f);fread(&n,4,1,f);fread(&nt,4,1,f);fread(&ne,4,1,f);
 std::vector<V> v(n);std::vector<T>t(nt);std::vector<E>e(ne);fread(v.data(),sizeof(V),n,f);fread(t.data(),sizeof(T),nt,f);fread(e.data(),sizeof(E),ne,f);fclose(f);
 std::vector<float> z(w*h,-1e9);std::vector<uint8_t> img(w*h*3);
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){int k=3*(y*w+x);float g=float(y)/h;img[k]=uint8_t(25+g*7);img[k+1]=uint8_t(31+g*8);img[k+2]=uint8_t(39+g*10);}
 auto edge=[](V a,V b,float x,float y){return (x-a.x)*(b.y-a.y)-(y-a.y)*(b.x-a.x);};
 for(T q:t){
  V a=v[q.a],b=v[q.b],c=v[q.c];float area=edge(a,b,c.x,c.y);if(fabs(area)<1e-7)continue;
  int loX=std::max(0,int(floor(std::min({a.x,b.x,c.x})))),hiX=std::min(int(w)-1,int(ceil(std::max({a.x,b.x,c.x}))));
  int loY=std::max(0,int(floor(std::min({a.y,b.y,c.y})))),hiY=std::min(int(h)-1,int(ceil(std::max({a.y,b.y,c.y}))));
  for(int y=loY;y<=hiY;y++)for(int x=loX;x<=hiX;x++){
   float u=edge(b,c,x+.5,y+.5)/area,ww=edge(c,a,x+.5,y+.5)/area,k=1-u-ww;
   if(u<-.00001f||ww<-.00001f||k<-.00001f)continue;float d=u*a.z+ww*b.z+k*c.z;int j=y*w+x;if(d<z[j])continue;z[j]=d;
   img[j*3]=uint8_t(std::clamp(u*a.r+ww*b.r+k*c.r,0.f,255.f));img[j*3+1]=uint8_t(std::clamp(u*a.g+ww*b.g+k*c.g,0.f,255.f));img[j*3+2]=uint8_t(std::clamp(u*a.b+ww*b.b+k*c.b,0.f,255.f));
  }
 }
 // Only visible edges of the actual retopology quads, not diagonal triangles.
 for(E q:e){
  V a=v[q.a],b=v[q.b];int steps=int(std::max(fabs(b.x-a.x),fabs(b.y-a.y))*1.6f)+1;
  for(int i=0;i<=steps;i++){float k=float(i)/steps;int x=int(a.x+(b.x-a.x)*k),y=int(a.y+(b.y-a.y)*k);if(x<0||x>=int(w)||y<0||y>=int(h))continue;
   int j=y*w+x;float d=a.z+(b.z-a.z)*k;if(d>=z[j]-.004f){img[j*3]=22;img[j*3+1]=46;img[j*3+2]=53;}
  }
 }
 f=fopen(argv[2],"wb");fprintf(f,"P6\n%d %d\n255\n",w,h);fwrite(img.data(),1,img.size(),f);fclose(f);return 0;
}
