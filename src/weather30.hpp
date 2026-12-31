// Weather is generated spatially, from the existing world clock. Rendering has no
// gameplay RNG calls, no permanent geometry, and never advances the simulation.
namespace Weather30 {
int preset=-1,lastArea=-1;float rain=0,wetness=0;
bool outdoors(int z){return z==0||z==1||z==3||z==8||z==11;}
bool city(int z){return z==1||z==8||z==11||z==20;}
float target(int z,float seconds){
 if(!outdoors(z))return 0;
 if(preset>=0)return preset==0?0.f:preset==1?.54f:.92f;
 // 4–7 minute fronts, smooth rain intervals, different regional climate.
 float t=fmodf(mx(0,seconds)+(city(z)?65.f:126.f),360.f);
 float k=lim(t/52.f)*lim((252.f-t)/55.f);
 return k*(city(z)?.76f:z==3?.55f:.35f);
}
void advance(int z,float s,float dt,bool immediate=false){
 float a=target(z,s);
 if(lastArea!=z||immediate){lastArea=z;rain=a;wetness=a;return;}
 rain=lerp(rain,a,lim(dt*.32f));
 wetness=lerp(wetness,rain,lim(dt*(rain>wetness?.13f:.045f)));
}
void clear(){lastArea=-1;rain=wetness=0;}
float hash(int x,int z,int i){
 u32 h=u32(x)*374761393u+u32(z)*668265263u+u32(i)*2246822519u+32957831u;
 h=(h^(h>>13))*1274126177u;return float((h^(h>>16))&0xffffff)/16777216.f;
}
struct Drop{V p,c;float alpha;};
std::vector<Drop> points;
u32 vao=0,vbo=0,programID=0;
int drops=0,splashes=0;
void init(){
 programID=program("shaders/weather.vert","shaders/weather.frag");
 glGenVertexArrays(1,&vao);glBindVertexArray(vao);
 glGenBuffers(1,&vbo);glBindBuffer(ARRAY,vbo);
 glEnableVertexAttribArray(0);glVertexAttribPointer(0,3,FLOAT,0,sizeof(Drop),(void*)0);
 glEnableVertexAttribArray(1);glVertexAttribPointer(1,3,FLOAT,0,sizeof(Drop),(void*)12);
 glEnableVertexAttribArray(2);glVertexAttribPointer(2,1,FLOAT,0,sizeof(Drop),(void*)24);
 points.reserve(100000);
}
void quad(V a,V b,V c,V d,V col,float alpha,float end){
 points.push_back({a,col,alpha});points.push_back({b,col,alpha});points.push_back({c,col,end});
 points.push_back({a,col,alpha});points.push_back({c,col,end});points.push_back({d,col,end});
}
bool exposed(int z,float x,float zz){
 if(z==1)return fabsf(x)<4.05f&&zz>-12.3f&&zz<15;
 if(z==8||z==11)return fabsf(x)<8.3f&&zz>-12.4f&&zz<13.5f;
 if(z==0)return fabsf(x)<4.65f&&zz>-11&&zz<14;
 return z==3;
}
void build(V at,V right,float t,int z,int q,float floor){
 points.clear();drops=splashes=0;
 if(rain<.015f||!outdoors(z))return;
 // Anchored world grid. No camera-space HUD overlay; geometry is depth tested.
 float cell=q==0?.88f:.60f;int radius=q==0?11:19;
 int centerX=int(floorf(at.x/cell)),centerZ=int(floorf(at.z/cell));
 for(int x=centerX-radius;x<=centerX+radius;x++)for(int zz=centerZ-radius;zz<=centerZ+radius;zz++){
  float gate=hash(x,zz,1);if(gate>rain*.98f)continue;
  float fx=(x+hash(x,zz,2))*cell,fz=(zz+hash(x,zz,3))*cell;
  if(!exposed(z,fx,fz))continue;
  float base=z==3?Grove::level({fx,0,fz}):floor;
  float p=fmodf(t*(.86f+hash(x,zz,4)*.52f)+hash(x,zz,5)*7.f,1.f);
  if(p<0)p+=1;
  float height=8.8f*(1-p);
  V head={fx+height*.095f,base+.025f+height,fz-height*.047f};
  float dst=len(head-at);if(dst>.58f&&dst<30.f){
   V tail=head+V{.041f,.43f+hash(x,zz,6)*.32f,-.023f}*(.73f+rain*.45f);
   float width=(q==0?.012f:.009f)*lim(dst*.24f,.7f,2.1f);
   V w=right*width;V tint=city(z)?V{.48,.79,1.09}:V{.61,.76,.83};
   float alpha=rain*lim((dst-.5f)*.8f)*(.24f+.21f*hash(x,zz,8));
   quad(head-w,head+w,tail+w*.40f,tail-w*.40f,tint,alpha,0);drops++;
  }
  if(city(z)&&p>.91f&&q>0&&gate<rain*.72f){
   float u=(p-.91f)/.09f,r=.025f+.145f*u;
   V a={fx,base+.029f,fz};float w=.005f;
   for(int i=0;i<8;i++){V l=flat(i*TAU/8),m=flat((i+1)*TAU/8);
    quad(a+l*r,a+m*r,a+m*(r+w),a+l*(r+w),{.54f,.81f,.96f},(1-u)*rain*.42f,(1-u)*rain*.12f);
   }
   splashes++;
  }
 }
}
void draw(Mat vp,V at,V r,int z,int q,float t){
 float floor=z==0?.325f:.345f;build(at,r,t,z,q,floor);
 if(points.empty())return;
 use(programID);uni("vp",vp);glBindVertexArray(vao);glBindBuffer(ARRAY,vbo);
 glBufferData(ARRAY,points.size()*sizeof(Drop),points.data(),0x88e0);
 glEnable(BLEND);glBlendFunc(0x0302,0x0303);glDepthMask(0);
 glDrawArrays(TRI,0,int(points.size()));glDepthMask(1);glDisable(BLEND);
}
}
