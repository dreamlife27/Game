// Non-cyclic CC0 Mesh2Motion combat/action samples (Slash, Block, Roll).
#include "m2m_actions_data.hpp"
namespace M2MActions {
bool enabled=true;
struct Pose{
 float v[Features]{};
 float pelvisY()const{return v[0];}
 float spinePitch()const{return v[1];}
 float spineRoll()const{return v[2];}
 float shoulderTwist()const{return v[3];}
 float hipTilt()const{return v[4];}
 float headPitch()const{return v[5];}
 V wrist(int side)const{int i=6+side*6;return {v[i],v[i+1],v[i+2]};}
 V elbow(int side)const{int i=9+side*6;return {v[i],v[i+1],v[i+2]};}
};
Pose sample(int clip,float t){
 Pose out;
 if(clip<0||clip>=Clips)return out;
 float u=lim(t,0.f,1.f)*(Frames-1);
 int a=std::min(int(floorf(u)),Frames-2),b=a+1;
 float f=u-float(a);
 for(int j=0;j<Features;j++)out.v[j]=lerp(samples[clip][a][j],samples[clip][b][j],f);
 return out;
}
}
