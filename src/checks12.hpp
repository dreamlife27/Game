// Render once to set up actor caches, then exercise live rig geometry with all outfits.
void costumeChecks(bool save){
 reset();camera();keyDown(6);showHUD=false;orbit=3.29f;
 screen("kam-back.ppm",save);
 orbit=.332f;zoomFace=.32f;screen("kam-front.ppm",save);
 Kit::Bag start=Kit::bag;
 for(int c=0;c<5;c++)for(int w=0;w<4;w++){
  Kit::bag.wear[0]=w;Kit::bag.wear[1]=c;
  for(float alpha:{0.f,.21f,.6f,1.f}){
   Kit::draw=alpha;
   Rig::total=0;Sculpt::count=0;nv=0;verts=castData;
   person(hero,bodyAngle,6,alpha*4.61f,.79f);
   auto& b=Rig::cast[0];V h=b.pt(Rig::Grip);
   int socket=alpha<.3f?Rig::Mount:Rig::RHand;
   expect(b.j[Rig::Grip].parent==socket&&len(h-b.pt(socket))<.0001,"Silah yuvası");
   if(!alpha){
    V axis=b.j[Rig::Chest].world.world(Rig::sheathed(w));
    expect(dot(axis,norm(b.pt(Rig::Blade)-h))>.9999f,"Silah ve askı açısı");
    expect(((w==0||w==2)==(h.y<b.pt(Rig::Chest).y)),"Bel veya sırt");
   }
   bool has[4]={};bool fabric=false,plate=false;
   for(int i=0;i<nv;i++){
    auto v=verts[i];float d=dot(v.p-hero,v.p-hero);
    expect(d<25&&dot(v.n,v.n)<2&&fabsf(v.u)<90&&fabsf(v.v)<90,"Kostüm köşeleri");
    int n=int(v.mat)-52;if(n>=0&&n<4)has[n]=true;fabric|=int(v.mat)>=64&&int(v.mat)<6000&&int(v.mat)%64==Style31::get(Style31::actor(6,c,zone,-1)).fabric;plate|=int(v.mat)==Style31::get(Style31::actor(6,c,zone,-1)).hard;
   }
   expect(fabric&&plate&&has[1]&&has[2]&&has[3],"Kam malzemeleri");
   verts=nullptr;
  }
 }
 Kit::bag=start;Kit::draw=0;keyDown(6);showHUD=true;
 reset();puts("PASS | V12/V31 kam and fitted outfit materials, 5 coats x 4 weapons x 4 poses, scabbard alignment");
}
