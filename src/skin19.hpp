// CPU two-bone envelope skinning for continuous garment meshes. No separate
// knee/elbow balls: neighboring vertices share the same interpolated frames.
// The high detail profile adds calf/thigh/biceps volume; both LODs use same
// joint positions and UV space. Applications can replace these envelopes with
// authored weighted meshes without touching the gait or gameplay.
namespace Skin19 {
struct Ring{V p,n;};
V lateral(V along,V side){
 V t=side-along*dot(side,along);
 if(len(t)<.05f)t=cross(along,Y);
 return norm(t);
}
template<class Profile>void limb(const Rig::Pose&b,int first,V side,int m,V color,bool detail,Profile profile,int lower=-1,V lowerColor={},float split=.65f){
 V a=b.pt(first),mid=b.pt(first+1),end=b.pt(first+2);
 V d0=norm(mid-a),d1=norm(end-mid),x0=lateral(d0,side),x1=lateral(d1,side);
 if(dot(x0,x1)<0)x1=-x1;
 V z0=norm(cross(x0,d0)),z1=norm(cross(x1,d1));
 int cols=detail?20:12,rows=detail?22:12;
 Vertex prev[24],line[24];
 for(int j=0;j<=rows;j++){
  float t=j/float(rows),w=Grove::fade((t-.35f)/.30f);
  V c0=a+d0*(2*t*len(mid-a)),c1=mid+d1*((2*t-1)*len(end-mid));
  V center=mix(c0,c1,w);
  V radius=profile(t);
  for(int i=0;i<=cols;i++){
   float u=i/float(cols),ang=u*TAU,cs=cosf(ang),sn=sinf(ang);
   V n0=x0*cs+z0*sn,n1=x1*cs+z1*sn;
   float crease=.0025f*cosf(ang*7+t*33)*sinf(PI*t);
   V p0=center+x0*(cs*(radius.x+crease))+z0*(sn*(radius.z+crease));
   V p1=center+x1*(cs*(radius.x+crease))+z1*(sn*(radius.z+crease));
   V p=mix(p0,p1,w);
   V normal=norm(mix(n0,n1,w));
   bool boot=lower>=0&&t>=split;line[i]={p,normal,boot?lowerColor:color,u,t,float(boot?lower:m)};
   if(i&&j)for(auto v:{prev[i-1],line[i-1],line[i],prev[i-1],line[i],prev[i]}){
    if(nv>=cap)fail("skin19 capacity");
    verts[nv++]=v;
   }
  }
  memcpy(prev,line,(cols+1)*sizeof(Vertex));
 }
}
V legProfile(float t){
 float thigh=expf(-sq((t-.16f)/.23f)),calf=expf(-sq((t-.68f)/.17f));
 float x=.061f+.049f*thigh+.030f*calf;
 float z=.066f+.060f*thigh+.039f*calf;
 if(t>.62f){float cuff=Grove::fade((t-.62f)/.11f);x=lerp(x,.069f+.018f*calf,cuff);z=lerp(z,.074f+.022f*calf,cuff);}
 return {x,0,z};
}
V armProfile(float t){
 float bicep=expf(-sq((t-.18f)/.24f)),forearm=expf(-sq((t-.66f)/.17f));
 return {.052f+.045f*bicep+.025f*forearm,0,.055f+.036f*bicep+.024f*forearm};
}
void digits(const Rig::Pose&b,int k,V color,int mat){
 int first=k<0?Rig::LDigits:Rig::RDigits,palm=k<0?Rig::LHand:Rig::RHand;
 for(int i=0;i<4;i++){
  int j=first+i*3;
  V a=b.pt(j),m=b.pt(j+1),e=b.pt(j+2);
  float r=i==3?.009f:.0113f;
  tube(a,m,r,r*.82,mat,color,8);
  tube(m,e,r*.85f,r*.62f,mat,color,8);
  oval(e,{r*.62f,r*.62f,r*.62f},mat,color,X,7,5);
 }
 V a=b.pt(first+12),e=b.pt(first+13);
 tube(b.pt(palm)+norm(a-b.pt(palm))*.021f,a,.017,.013,mat,color,8);
 tube(a,e,.013,.0085,mat,color,8);
}
}
