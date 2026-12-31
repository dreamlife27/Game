// Independent durable quest state. Never infer a missed quest when loading V48.
namespace Chronicle49 {
struct State {
 int magic=490247;
 int steps[3]={},choices[3]={}; // 0 offer, 1/2 field traces, 3 return, 4 finished
 int memory=0,conclusion=0; // 0 unopened, 1-3 walking reconstruction, 4 finished
 V anchor={0,.323f,6.4f};float view=0;
 bool valid() const{
  if(magic!=490247||memory<0||memory>4||conclusion<0||conclusion>2||((memory==4)!=(conclusion>0)))return false;
  if(!std::isfinite(anchor.x)||!std::isfinite(anchor.y)||!std::isfinite(anchor.z)||!std::isfinite(view)||fabsf(anchor.x)>8.5f||fabsf(anchor.y)>2||fabsf(anchor.z)>12.6f)return false;
  for(int i=0;i<3;i++)if(steps[i]<0||steps[i]>4||choices[i]<0||choices[i]>2||((steps[i]==4)!=(choices[i]>0)))return false;
  return true;
 }
} s;
bool testMode=false;
const V sites[3][3]={
 {{-2.9f,.323f,-7.0f},{-3.35f,.323f,-3.75f},{3.75f,.323f,5.7f}},
 {{3.45f,.323f,6.6f},{-3.2f,.323f,-1.3f},{3.1f,.323f,-3.0f}},
 {{4.85f,.323f,11.95f},{-4.9f,.323f,8.2f},{-4.92f,.323f,2.1f}}
};
const V terminal={0,.323f,6.4f},memAt[3]={{-1.95f,.323f,3.25f},{2.15f,.323f,-.9f},{-1.65f,.323f,-5.0f}};
const char* titles[]={"Kırık mercek","Kervanın borcu","Kendi adımız"};
bool enabled();int localArea();int local();bool projection();bool memoryAvailable();bool owns(int);
V target(int);const char* label(int);const char* guide(int);
int near();const char* prompt(int);void interact(int);Speech talk();void apply(int,int);
const char* recap(int);int completed();
}
