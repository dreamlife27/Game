namespace Border74Draw {
void draw(){
 if(!Border74::active())return;
 using namespace Tech28;
 auto &b=Border74::s;
 V t=Border74::target();circle(t+Y*.04f,1.12f,.034f,cyan,36);
 if(zone!=20){
  if(b.phase==1){for(int k:{-1,1}){V p=t+X*(k*1.55f);block(p+Y*1.35f,X,Y,Z,.16f,2.70f,.17f,Steel,gun,.015f);strip(p+Y*.30f,p+Y*2.62f,.035f,cyan);}block(t+Y*2.76f,X,Y,Z,3.3f,.15f,.20f,Steel,gun);sign(t+Y*2.90f+Z*.13f,X,Z,"CIKIS",1.15f,.22f,cyan);}
  return;
 }
 V c=b.permit?cyan:warn;
 sign({0,2.75f,.38f},X,Z,b.permit?"GECIS":"KAPALI",1.7f,.25f,c);
 if(b.permit!=1)block({0,1.42f,0},X,Y,Z,3.1f,2.2f,.15f,Steel,gun,.04f);
 if(b.permit!=2)block({-5.22f,.94f,0},X,Y,Z,1.9f,1.24f,.15f,Steel,gun,.04f);
 for(int i=0;i<2;i++){
  float z=3.1f+.7f*sinf(elapsed*.8f+i*PI);
  person({i?2.25f:-2.25f,.323f,z},i?-.6f:.6f,5,elapsed*2.1f,.36f,i);
 }
 int units=std::min(5,Border74::cargo(false)),held=Border74::cargo(true);float q=held||b.raid==1?-16.5f:-19+3*sinf(elapsed*.17f);
 V cart={-4.75f,.81f,q};
 block(cart,X,Y,Z,1.55f,.42f,2.9f,Steel,gun,.08f);
 for(int k:{-1,1})for(int j:{-1,1}){V p=cart+X*(k*.76f)+Z*(j*.9f)-Y*.30f;tube(p-X*.12f,p+X*.12f,.32f,.32f,Steel,carbon,12);}
 for(int i=0;i<units;i++){V p=cart+Y*(.45f+.32f*(i/3))+Z*((i%3-1)*.75f);block(p,X,Y,Z,1.15f,.40f,.65f,Ceramic,shell,.04f);strip(p-X*.50f+Z*.34f,p+X*.50f+Z*.34f,.025f,held?warn:cyan);}
 sign(cart+Y*.51f+Z*1.5f,X,Z,held?"AMBARGO":"KARGO",1.05f,.15f,held?warn:cyan);
 // Civilian cargo handlers work between staging crates and the roadside queue.
 for(int i=0;i<3;i++){
  float u=fmodf(elapsed+i*5,16.f);float z=-18+ (u<8?u:16-u)*.48f;
  person({3.15f+i*.49f,.323f,z},u<8?PI:0,4,elapsed*2,.35f,i);
 }
 if(b.raid==1&&!b.settled){
  for(int i=0;i<5;i++){
   float x=-5.1f+i*2.55f;
   block({x,.85f,-12},X,Y,Z,2.25f,1.0f,.32f,Steel,gun,.04f);
   strip({x-1,.95f,-11.8f},{x+1,.95f,-11.8f},.05f,warn);
  }
  for(int i=0;i<3;i++){
   V p={-3.2f+i*3.2f,.323f,-13.2f+.7f*sinf(elapsed+i)};
   person(p,turnTo(hero-p),5,elapsed*1.8f,.33f,i);
  }
  for(int i=0;i<4;i++)circle({0,.36f,-11.2f},.4f+fmodf(elapsed*.9f+i*.65f,3.0f),.018f,warn*.65f,24);
 }
}
}
