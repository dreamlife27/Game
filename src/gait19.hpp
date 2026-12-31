// Distance-driven walking and running gait. Phase 0 is heel strike, stance
// occupies 62% of a walk and 43% of a run. Constant backward stance travel
// cancels forward root travel; swing uses an eased airborne return.
namespace Gait19 {
float cycle(float run){return lerp(1.31f,2.10f,lim(run));}
float duty(float run){return lerp(.62f,.43f,lim(run));}
struct Foot {float travel,lift,roll;bool planted;};
Foot sample(float phase,float run){
 float t=phase/TAU-floorf(phase/TAU),d=duty(run),a=.5f*cycle(run)*d;
 if(t<d){
  float u=t/d;
  float roll=.25f*(1-Grove::fade(u/.23f))-.30f*Grove::fade((u-.72f)/.28f);
  return {a*(1-2*u),0,roll,true};
 }
 float u=(t-d)/(1-d),s=Grove::fade(u);
 // Keep endpoint derivatives continuous at takeoff/landing.
 return {lerp(-a,a,s)-cycle(run)*(1-d)*u*(1-u)*(1-2*u),lerp(.145f,.285f,run)*powf(mx(0,sinf(PI*u)),1.27f),lerp(-.30f,.25f,s),false};
}
float pelvis(float phase,float run){
 // Lowest in double support/landing; higher across midstance or flight.
 return lerp(.036f,.052f,run)*(.5f-.5f*cosf(phase*2));
}
}
