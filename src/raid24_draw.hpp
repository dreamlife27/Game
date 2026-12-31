namespace Raid24Draw {
void actors(){
 using namespace Raid24;
 // The bed and the raid victims are scenery in the same playable map.
 oriented(bed+Y*.055f,X*.55f,Y*.055f,Z*1.06f,52,{.41f,.21f,.13f},.022f);
 oriented(bed+Y*.16f+Z*.73f,X*.40f,Y*.095f,Z*.24f,44,{.34f,.14f,.06f},.045f);
 float time=active?t:duration;
 if(active){
  for(int i=0;i<3;i++){
   if(t<18.7f){V p=priest(i);person(p,PI,5,t*5+i,(t>2.7f&&t<11.6f)?.68f:0,i%2);}
   else if(t<24){V p=mix(priest(i),V{-1.2f+i*1.2f,.32f,-9.85f},ease((t-18.7f)/5.3f));person(p,0,5,t*5+i,.82f,i%2);}
  }
  for(int i=0;i<3;i++){float q=ease((t-4.7f-i*.8f)/10);V a={-3.6f+i*3.2f,.32f,1.2f-i*.9f},b={-3.9f+i*3.65f,.32f,12.8f};V p=mix(a,b,q);if(q<.98f)person(p,PI,2+i,t*7+i,.86f);}
  V ep=mix(eren,bed+V{-.55f,0,-.91f},ease((t-10.5f)/5.f)*(1-ease((t-21.3f)/5.4f)));
  person(ep,turnTo(hero-ep),0,t*5,(t>10.5f&&t<15.5f)||(t>21.3f&&t<26.7f)?.62f:0);
 }else if(Evac25::s.enabled)Evac25Draw::oba();else{
  V ep=Drum24::open&&dxz(hero,eren)<3.6f?hero-flat(bodyAngle)*1.40f+cross(Y,flat(bodyAngle))*.26f:eren;
  person(ep,turnTo(hero-ep),0);
  if(!s.rescued){person(rescue,PI*.70f,4);oriented(rescue+X*.38f+Y*.13f,X*.28f,Y*.13f,Z*.19f,44,{.48f,.14f,.09f},.02f);}
  else person({-3.6f,.32f,7.5f},.6f,4);
 }
 if(burning()&&Evac25::fireScale()>0){
  for(V at:{fireA,fireB}){
   for(int i=0;i<6;i++){V d=flat(i*1.97f);rod(at+Y*.055f+d*.14f,at+Y*(.22f+.07f*(i%3))+d*(.73f+i*.05f),.075f,37,{.081f,.044f,.028f});
    V p=at+flat(i*2.9f)*(.36f+.1f*i)+Y*.046f;oriented(p,X*.13f,Y*.044f,Z*.12f,1,{.10f,.072f,.049f},.008f);}
   for(int i=0;i<12;i++){float u=fmodf(elapsed*.77f+i*.238f,1.f);V pos=at+flat(i*2.4f)*(.09f+.44f*(1-u))+Y*(.07f+u*2.45f)+X*(.35f*u*u);
    float r=.019f*(1-u)+.004f;oval(pos,{r,r*2.2f,r},33,V{5.0f,1.5f,.2f}*(1-u),X,5,3);}
  }
  if(!s.evidence&&!Evac25::s.enabled){V p=evidence+Y*.07f;oriented(p,X*.23f,Y*.07f,Z*.14f,39,{.24f,.29f,.32f},.01f);streak(p+Y*.08f-X*.14f,p+Y*.08f+X*.14f,.012f,{.09f,2.1f,2.5f});}
 }
 if(active&&t>6.5f&&t<11.8f){
  for(int i=0;i<2;i++){float cycle=fmodf((t-6.5f)*1.8f+i*.38f,1.f);if(cycle>.23f)continue;
   V a=priest(i*2)+Y*1.39f,b=(i?fireB:fireA)+Y*.61f;V c={.25f,2.7f,4.f};streak(a,b,.032f*(1-cycle),c);oval(a,{.10f,.1f,.1f},33,c,X,8,5);}
 }
}
struct Card {V pos;float width,height;int m;float phase;};
u32 vao=0,buf=0;
void fx(){
 if(!Raid24::burning()||Evac25::fireScale()<=0)return;
 std::vector<Card> cards;
 float intensity=Evac25::fireScale();
 for(V at:{Raid24::fireA,Raid24::fireB}){
  for(int j=0;j<24;j++){
   float u=fmodf(elapsed*(.53f+.033f*(j%5))+j*.173f,1.f);
   V p=at+flat(j*2.399f)*(.15f+.34f*float(j%9)/9)*(1-.74f*u)+Y*(.17f+u*1.5f*intensity)+X*u*.23f;
   cards.push_back({p,(.21f+.14f*(j%4))*intensity*(1-.45f*u),(.57f+.13f*(j%5))*intensity,56,float(j)});
  }
  for(int j=0;j<18;j++){
   float u=fmodf(elapsed*.16f+j*.073f,1.f);V p=at+Y*(1.0f+u*6.9f)+X*(u*u*2.1f)+Z*(u*.61f)+flat(j*2.39f)*(.22f+u*.52f);
   cards.push_back({p,(.45f+1.7f*u)*intensity,(.52f+1.25f*u)*intensity,57,float(j)+u});
  }
 }
 std::sort(cards.begin(),cards.end(),[](Card a,Card b){return len(a.pos-eye)>len(b.pos-eye);});
 V d=forward(),r=norm(cross(d,Y)),u=norm(cross(r,d));std::vector<Vertex> data;data.reserve(cards.size()*6);
 for(auto c:cards){
  for(int i:{0,1,2,0,2,3}){float a=i==0||i==3?-1.f:1.f,b=i<2?-1.f:1.f;
   data.push_back({c.pos+r*(a*c.width)+u*(b*c.height),-d,{c.phase,intensity,1},a,b,float(c.m)});}
 }
 if(!vao){glGenVertexArrays(1,&vao);glBindVertexArray(vao);glGenBuffers(1,&buf);glBindBuffer(ARRAY,buf);for(int i=0;i<4;i++){glEnableVertexAttribArray(i);glVertexAttribPointer(i,3,FLOAT,0,sizeof(Vertex),(void*)(long)(12*i));}}
 glBindVertexArray(vao);glBindBuffer(ARRAY,buf);glBufferData(ARRAY,data.size()*sizeof(Vertex),data.data(),0x88e0);
 glEnable(BLEND);glBlendFunc(0x302,0x303);glDepthMask(0);glDrawArrays(TRI,0,int(data.size()));glDepthMask(1);glDisable(BLEND);
}
}
void raidUniforms(){uni("raidFire",Raid24::burning()?Evac25::fireScale():0.f);}
void drawRaidFX(){Raid24Draw::fx();}
