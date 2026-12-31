// Bounded particle + bolt pool, no allocations during fights. Geometry uses the HDR emissive material.
namespace CombatFX {
struct Particle{V pos,vel,col;float life,total,scale;int kind;};
struct Bolt{V from,to,col;float life,total,width;int kind;};
struct Wave{V p,col;float life,total,radius;int kind;};
Particle p[384];Bolt b[16];Wave w[12];int head=0,beamHead=0,waveHead=0,serial=0;
int budget(){return quality==0?112:quality==1?240:384;}
void clear(){for(auto &v:p)v.life=0;for(auto &v:b)v.life=0;for(auto &v:w)v.life=0;}
void tick(float dt){
 for(auto &v:p)if(v.life>0){v.life-=dt;v.pos=v.pos+v.vel*dt;if(v.kind==0||v.kind==4)v.vel=v.vel*expf(-dt*1.65f);if(v.kind==3)v.vel=v.vel*expf(-dt*.9f);v.vel=v.vel-Y*(dt*(v.kind==1?-.16f:v.kind==3?-.32f:v.kind==5?8.f:2.5f));}
 for(auto &v:b)v.life-=dt;
 for(auto &v:w)v.life-=dt;
}
void emit(V at,V col,int count,float speed,float time,int kind){
 if(quality==0)count=(count+1)/2;
 for(int j=0;j<count;j++){
  int i=++serial;float angle=i*2.399963f;float h=.28f+.7f*fabsf(sinf(i*3.11f));
  float life=time*(.48f+.52f*fabsf(cosf(i*2.67f)));
  p[head++%budget()]={at,flat(angle)*(speed*h)+Y*(speed*(.18f+.52f*fabsf(sinf(i*1.58f)))),col,life,life,.014f+.028f*h,kind};
 }
}
void beam(V from,V to,V col,float life,float width,int kind){b[beamHead++%16]={from,to,col,life,life,width,kind};}
void wave(V at,V col,float radius,float life,int kind){w[waveHead++%12]={at,col,life,life,radius,kind};}
V tint(int weapon){return weapon==4?V{.09,3.0,1.9}:weapon==5?V{3.6,1.27,.12}:pathGlow();}
void hit(V at){emit(at,{3.0,1.04,.19},15,2.8,.60,0);}
void shot(V from,V to,int weapon,bool heavy,bool hitTarget){
 V c=tint(weapon);beam(from,to,c,weapon==6?.39f:.22f,heavy?.07f:.038f,weapon==6?1:0);
 emit(from,c,heavy?30:17,2.4,.37f,0);
 if(hitTarget){emit(to,c,heavy?42:25,3.8,.8f,weapon==6?1:0);wave(to-Y*.85f,c,heavy?2.1f:.78f,.48f,weapon==6?1:0);}
 if(heavy&&weapon==6)wave(to-Y, c,3.1f,.65f,1);
 if(weapon==5)wave(from,c*.45f,heavy?.59f:.34f,.26f,0);
}
void cast(int path,int power,V from,V to){
 V col=colors[path];
 int n=power==2?88:power==3?52:34;
 emit(from+Y*1.1f,col,n,path==0?4.5:3.2,1.2f,path==2?2:path==1?1:0);
 wave(from+Y*.12f,col,power==2?9.f:power==3?5.f:2.2f,power==2?1.2f:.82f,path);
 if(path!=0||power==0){beam(from+Y*1.42f,to+Y*1.35f,col,power==2?.70f:.42f,power==2?.12f:.049f,path==2?2:1);
  emit(to+Y*1.24f,col,n/2,2.9f,.92f,path==2?2:1);}
 if(path==1)wave(to+Y*.12f,col,power==2?4.3f:1.9f,1.1f,1);
}
}
