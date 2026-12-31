void relicHeader(float x,float y){
 const char* names[]={"1  Efsanevi miras","2  Şamanik rünler","3  Yerel ekonomi","4  İkinci el"};
 for(int k=0;k<4;k++){float u=x+36+k*231;rect(u,y+117,224,35,k==Relic::sub?V{.30,.229,.12}:V{.09,.13,.14});text(u+112,y+139,names[k],15,k==Relic::sub?accent:ivory,2,1);}
}
void relicRow(int n,const char*&name,char*right,V&col){
 namespace R=Relic;namespace A=Artisan;int sub=R::sub;
 if(sub==0){name=R::legacy[n].name;col=R::s.earned[n]?accent:Grove::clearCount(R::legacy[n].site)>0?green:muted;snprintf(right,60,"%s",R::s.earned[n]?"Uyanmış":Grove::clearCount(R::legacy[n].site)>0?"İz var":"Kilitli");}
 if(sub==1){name=n==R::seals?"Yuvayı temizle":R::sigil[n].name;col=n==R::seals?ivory:green;int c=R::currentCode();if(c>=0&&n<R::seals&&R::s.socket[c/3][c%3][R::socketChoice]==n+1)snprintf(right,60,"Takılı");else if(n<R::seals)snprintf(right,60,"%d VK",R::sigil[n].cost);}
 if(sub==2){name=Living::townName(n);col=R::s.town[n].demand>=0?accent:ivory;snprintf(right,60,"%d VK",R::s.town[n].treasury);}
 if(sub==3){auto&l=R::s.town[A::station()].used[n];name=R::title(l.code/3,l.code%3);col=gradeColor(l.code%3);snprintf(right,60,"%d VK",l.ask);}
}
void relicDetails(float d,float y,int n){
 namespace R=Relic;namespace A=Artisan;char b[230];int sub=R::sub;
 if(sub==0){auto&r=R::legacy[n];text(d,y+217,r.name,24,accent,0);text(d,y+245,R::s.earned[n]?"UYANMIŞ MİRAS":"BAĞLANMAMIŞ EŞSİZ MİRAS",14,R::s.earned[n]?green:muted,2);wrap(d,y+274,r.effect,17,480,ivory);
  snprintf(b,sizeof(b),"Ustalık temeli: %s",A::recipes[r.recipe].name);wrap(d,y+330,b,15,480,A::s.inventory[r.recipe][2]?green:muted);
  snprintf(b,sizeof(b),"Aranan iz: %s / Zafer %d",Grove::site[r.site],Grove::clearCount(r.site));wrap(d,y+365,b,15,480,Grove::clearCount(r.site)>0?green:muted);
  text(d,y+400,"24 VK + 1 Kara çekirdek + 2 Ruh mührü",15,ivory,2);text(d,y+425,"2 Kün kristali + ilgili Başusta meslek rütbesi",15,ivory,2);
  const char*why=R::legendBlock(n);wrap(d,y+474,why?why:"Ustalık parçasını tekil mirasa dönüştür.",15,480,why?muted:green);craftButton(d,y+558,480,"Enter  /  Mirası uyandır",!why);
 }else if(sub==1){int c=R::currentCode();text(d,y+217,n==R::seals?"Yuvayı temizle":R::sigil[n].name,24,accent,0);
  if(c>=0){text(d,y+247,R::title(c/3,c%3),16,green,2);snprintf(b,sizeof(b),"Silah kalitesi: %s",A::gradeNames[c%3]);text(d,y+273,b,14,muted,1);}else text(d,y+251,"Sağlam zanaat silahı kuşan.",16,muted,2);
  for(int k=0;k<2;k++){float u=d+k*245;rect(u,y+296,235,54,k==R::socketChoice?V{.28,.24,.14}:V{.09,.14,.15});int m=c>=0?R::s.socket[c/3][c%3][k]-1:-1;snprintf(b,sizeof(b),"Yuva %s  /  %s",k?"II":"I",c>=0&&c%3>=k+1?"Açık":"Kilitli");text(u+12,y+316,b,14,k==R::socketChoice?accent:muted,2);text(u+12,y+337,m>=0?R::sigil[m].name:"Boş",14,m>=0?green:muted,1);}
  if(n<R::seals){auto&r=R::sigil[n];wrap(d,y+386,r.effect,17,480,ivory);snprintf(b,sizeof(b),"%d VK + %d %s + 1 Ruh mührü",r.cost,r.amount,A::materialNames[r.material]);text(d,y+434,b,15,green,2);snprintf(b,sizeof(b),"Siber zanaat: %s",A::rankNames[r.rank]);text(d,y+459,b,14,muted,2);}else wrap(d,y+389,"Seçilen rünü kaldırır. Harcanan malzemeler geri dönmez.",16,480,ivory);
  const char*why=R::sigilBlock(n,R::socketChoice);wrap(d,y+492,why?why:"Rün bağlamaya hazır. Önceki rün değişebilir.",14,480,why?muted:green);craftButton(d,y+558,480,n==R::seals?"Enter  /  Temizle":"Enter  /  Rün işle",!why);
 }else if(sub==2){auto&v=R::s.town[n];text(d,y+217,Living::townName(n),24,ivory,0);
  snprintf(b,sizeof(b),"Tüccar kasası %d / 240 VK  ·  İtibar %+d",v.treasury,Society::s.town[n].rep);text(d,y+253,b,16,green,2);
  snprintf(b,sizeof(b),"Toplanan %d  /  İşlenen %d  /  Tüketilen %d",v.gathered,v.refined,v.consumed);text(d,y+287,b,15,ivory,1);snprintf(b,sizeof(b),"Gönderilen %d  /  Teslim alınan %d",v.sent,v.received);text(d,y+313,b,15,ivory,1);
  if(v.cargo.item>=0){snprintf(b,sizeof(b),"%d %s → %s  /  %d sn",v.cargo.n,A::materialNames[v.cargo.item+4],Living::townName(v.cargo.dest),std::max(0,v.cargo.eta-A::s.stockTick)*30);wrap(d,y+350,b,15,480,green);}else text(d,y+350,"Sevkiyat beklemede.",15,muted,1);
  text(d,y+398,"Yerel ihtiyaç",17,accent,2);
  if(v.demand>=0){snprintf(b,sizeof(b),"%d %s / Çantada %d / Ödül %d VK",v.amount,A::materialNames[v.demand+4],A::quantity(v.demand+4),R::pay(n));wrap(d,y+429,b,15,480,ivory);text(d,y+472,A::station()==n?"Teslimat +2 itibar kazandırır.":"Bu yerleşimin atölyesine git.",15,A::station()==n?green:muted,1);}else text(d,y+433,"Şu anda acil ihtiyaç yok.",15,muted,1);
  snprintf(b,sizeof(b),"Tamamlanan sipariş %d",v.orders);text(d,y+505,b,14,muted,1);craftButton(d,y+558,480,"Enter  /  İhtiyacı teslim et",A::station()==n&&v.demand>=0);
 }else if(sub==3){int t=A::station();if(t<0)return;auto&l=R::s.town[t].used[n];int i=l.code/3,q=l.code%3;text(d,y+217,R::title(i,q),24,ivory,0);snprintf(b,sizeof(b),"%s / Dayanıklılık %d%%",A::gradeNames[q],l.condition);text(d,y+250,b,16,gradeColor(q),2);
  for(int k=0;k<2;k++)if(A::recipes[i].effect[k].effect>=0){auto e=A::recipes[i].effect[k];snprintf(b,sizeof(b),"%s +%.1f",A::effectNames[e.effect],e.value*A::scaleGrade(q));text(d,y+292+k*25,b,15,green,1);}
  wrap(d,y+382,"Bu eşya yerel pazara satılmıştır. Diğer sakinler de satın alabilir.",16,480,muted);snprintf(b,sizeof(b),"Fiyat %d VK / Çantada %d VK",l.ask,g.vk);text(d,y+465,b,16,accent,2);craftButton(d,y+558,480,"Enter  /  Satın al",g.vk>=l.ask&&!A::s.inventory[i][q]);
 }
}
void workView(){
 namespace R=Relic;float t=lim(R::work.time/R::work.duration),x=w*.5f-290,y=h-135;rect(x,y,580,106,ink,.94);rect(x,y,580,2,accent);text(w*.5f,y+27,R::jobName(),20,ivory,2,1);
 const char* phases[]={"Hazırlanıyor","İşleniyor","Mühürleniyor"};text(x+18,y+51,phases[t<.26?0:t<.8?1:2],14,green,2);char b[48];snprintf(b,sizeof(b),"%%%d",int(t*100));text(x+560,y+51,b,14,accent,2,2);line(x+18,y+62,544,t,accent);text(w*.5f,y+89,"Esc / İptal   ·   Malzemeler tamamlandığında harcanır",14,muted,1,1);
}
