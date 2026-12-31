// Full, keyboard and mouse operable workshop ledger (1000 x 720 design grid).
void craftButton(float x,float y,float width,const char* label,bool active=true){
 rect(x,y,width,36,active?V{.15,.31,.28}:V{.095,.127,.14});rect(x,y,2,36,active?green:muted,.8);
 text(x+width*.5f,y+23,label,14,active?ivory:muted,2,1);
}
V gradeColor(int q){return q==0?muted:q==1?green:accent;}
#include "relic_ui.hpp"
void craftView(){
 using namespace Artisan;
 namespace A=Artisan;
 float x=(w-1000)*.5f,y=(h-720)*.5f;
 rect(0,0,w,h,{.006,.013,.018},.90);rect(x+13,y+15,974,690,ink);rect(x+13,y+15,974,2,accent);
 char b[256];int town=station();int selected=0;
 text(x+36,y+53,"ZANAAT DEFTERİ",28,ivory,0,0,.6);
 snprintf(b,sizeof(b),"%s  /  %d VK",town<0?"SAHA ÇANTASI":Living::townName(town),g.vk);text(x+962,y+50,b,16,green,2,2);
 const char*tabs[]={"Tarifler","Çanta","Donanım","Malzeme pazarı","Miras & rün"};
 for(int k=0;k<5;k++){float u=x+36+k*185;rect(u,y+68,179,35,k==tab?V{.16,.30,.27}:V{.082,.126,.141});if(k==tab)rect(u,y+101,179,2,green);text(u+89.5f,y+91,tabs[k],16,k==tab?ivory:muted,2,1);}
 if(tab==0){
  for(int k=0;k<6;k++){float u=x+36+k*155;rect(u,y+117,149,35,k==category?V{.30,.229,.12}:V{.09,.13,.14});snprintf(b,sizeof(b),"%d  %s",k+1,skillShort[k]);text(u+74,y+139,b,15,k==category?accent:ivory,2,1);}
  snprintf(b,sizeof(b),"%s  /  %d XP   ·   Kalfa 3  /  Usta 9  /  Başusta 18",rankNames[rank(category)],A::s.xp[category]);text(x+36,y+172,b,14,accent,2);
 }else if(tab==4)relicHeader(x,y);
 else if(tab==1)text(x+36,y+144,"Üretilen ekipmanlar ve iksirler",17,ivory,2);
 else if(tab==2)text(x+36,y+144,"12 donanım yuvası  /  Takılı ve etkin parçalar",17,ivory,2);
 else text(x+36,y+144,"20 malzeme  /  Sınırlı yerel zanaat stoğu",17,ivory,2);
 normalize();auto v=listed();if(!v.empty())selected=v[row];
 rect(x+36,y+186,398,428,{.057,.09,.104});rect(x+444,y+186,520,428,{.066,.099,.112});
 for(int k=0;k<10&&scroll+k<int(v.size());k++){
  int n=v[scroll+k];float p=y+190+k*41;bool here=row==scroll+k;V col=ivory;const char*name=nullptr;char right[60]={};
  if(tab==0){auto&r=recipes[n];name=r.name;col=A::s.known[n]?ivory:muted;snprintf(right,sizeof(right),"%s",rankNames[r.rank]);}
  if(tab==1){int i=n/3,q=n%3;name=Relic::title(i,q);col=Relic::legendary(i,q)?accent:gradeColor(q);snprintf(right,sizeof(right),recipes[i].kind==1?"%d%%":"x%d",recipes[i].kind==1?A::s.condition[i][q]:A::s.inventory[i][q]);}
  if(tab==2){name=slotNames[n];int c=A::s.worn[n];snprintf(right,sizeof(right),"%s",c<0?"Boş":matches(n,c)?"Etkin":"Pasif");}
  if(tab==3){name=materialNames[n];snprintf(right,sizeof(right),"x%d",quantity(n));}
  if(tab==4)relicRow(n,name,right,col);
  if(here){rect(x+39,p,392,39,{.15,.247,.24});rect(x+39,p,3,39,accent);}
  text(x+51,p+25,name,15,col,here?2:1);text(x+419,p+25,right,13,here?green:muted,1,2);
 }
 if(v.empty())text(x+54,y+228,tab==4?"Yerel ikinci el stoğu boş.":"Henüz üretilmiş ekipman yok.",16,muted,2);
 snprintf(b,sizeof(b),"%d / %zu    Yukarı / Aşağı",v.empty()?0:row+1,v.size());text(x+38,y+637,b,13,muted,2);
 float d=x+462;
 auto stats=[&](int i,int q,float at){
  auto&r=recipes[i];for(int k=0;k<2;k++)if(r.effect[k].effect>=0){
   auto e=r.effect[k];snprintf(b,sizeof(b),"%s  +%.1f",effectNames[e.effect],e.value*scaleGrade(q));text(d+(k%2)*246,at,b,14,green,2);}
 };
 if(tab==0&&!v.empty()){
  int i=selected;auto&r=recipes[i];int q=r.kind==0?0:qualityChoice;
  text(d,y+217,r.name,23,ivory,0);
  wrap(d,y+242,r.desc,15,482,muted);
  snprintf(b,sizeof(b),"%s  /  %s  /  %s",rankNames[r.rank],r.kind==0?"Ara malzeme":r.kind==2?"Tüketilebilir":slotNames[r.slot],r.kind==1&&family(i)>=0?setNames[family(i)]:skillNames[r.prof]);text(d,y+282,b,14,accent,2);
  if(r.kind!=0){for(int k=0;k<3;k++){float u=d+k*161;rect(u,y+297,155,31,k==q?V{.24,.29,.17}:V{.09,.14,.15});text(u+77,y+317,gradeNames[k],14,k==q?accent:muted,2,1);}}
  else{snprintf(b,sizeof(b),"Çıktı: %d x %s",r.qty,materialNames[r.output]);text(d,y+318,b,16,green,2);}
  text(d,y+353,"Gerekli malzemeler",15,ivory,2);
  int n=0;for(int m=0;m<materialCount;m++){int need=units(i,q,m);if(!need)continue;
   float u=d+(n%2)*246,at=y+379+(n/2)*27;
   snprintf(b,sizeof(b),"%s   %d / %d",materialNames[m],quantity(m),need);text(u,at,b,14,quantity(m)>=need?green:V{1,.49,.38},1);n++;
  }
  if(r.kind==1)stats(i,q,y+467);
  else if(r.kind==2){snprintf(b,sizeof(b),"Kalite etkisi: x%.2f",scaleGrade(q));text(d,y+467,b,15,green,2);}
  snprintf(b,sizeof(b),"İşçilik %d VK   /   +%d XP",productionCost(i,q),xpGain(i));text(d,y+496,b,15,accent,2);
  const char*why=block(i,q);wrap(d,y+521,why?why:"Tarif hazır. Üretim malzemeleri tüketir.",14,480,why?muted:green);
  craftButton(d,y+558,235,"Enter  /  Üret",!why);
  craftButton(d+246,y+558,235,"R  /  Plan araştır",!A::s.known[i]);
 }else if(tab==1&&!v.empty()){
  int i=find(selected),q=selected%3;auto&r=recipes[i];text(d,y+217,Relic::title(i,q),23,Relic::legendary(i,q)?accent:ivory,0);wrap(d,y+244,Relic::legendary(i,q)?Relic::legacy[Relic::relicFor(i)].effect:r.desc,15,482,muted);
  snprintf(b,sizeof(b),"%s kalite / %s",Relic::legendary(i,q)?"Efsanevi":gradeNames[q],r.kind==1?"Ekipman":"İksir");text(d,y+286,b,16,gradeColor(q),2);
  if(r.kind==1){
   snprintf(b,sizeof(b),"Dayanıklılık %d / 100  ·  %s",A::s.condition[i][q],equippedCode(selected)?"Takılı":"Çantada");text(d,y+320,b,16,ivory,2);line(d,y+332,480,A::s.condition[i][q]/100.f,gradeColor(q));
   snprintf(b,sizeof(b),"Yuva: %s",slotNames[equipSlot(i)]);text(d,y+370,b,16,accent,2);
   if(r.slot==6){craftButton(d+245,y+346,235,"A/D  /  Yüzük yuvası");}
   stats(i,q,y+409);if(family(i)>=0){int f=family(i);snprintf(b,sizeof(b),"%s seti %d/4: %s",setNames[f],setPieces(f),setEffect[f]);text(d,y+464,b,13,accent,2);}int rc=repairCost(i,q);
   snprintf(b,sizeof(b),"Onarım: %d %s + %d VK",rc,materialNames[repairMat(i)],2*rc);text(d,y+440,b,14,muted,2);
  }else{
   snprintf(b,sizeof(b),"Adet %d  /  Etki x%.2f  /  %s",A::s.inventory[i][q],scaleGrade(q),A::s.quick==selected?"X tuşunda":"Hızlı iksir değil");text(d,y+324,b,16,green,2);
   wrap(d,y+370,"Enter ile hızlı iksir yuvasına bağla. Oynanış sırasında X ile kullan.",16,470,ivory);
  }
  craftButton(d,y+508,235,r.kind==2?"Enter  /  X'e bağla":"Enter  /  Tak - çıkar");
  craftButton(d+246,y+508,235,"R  /  Onar",r.kind==1&&town>=0&&repairCost(i,q)>0);
  snprintf(b,sizeof(b),"T  /  Sat  +%d VK",resale(i,q));craftButton(d,y+558,235,b,town>=0&&!equippedCode(selected));
  craftButton(d+246,y+558,235,"K  /  Sök",town>=0&&!equippedCode(selected));
 }else if(tab==2){
  int k=selected,c=A::s.worn[k];text(d,y+217,slotNames[k],23,ivory,0);
  if(c>=0){text(d,y+247,Relic::title(find(c),c%3),17,matches(k,c)?green:muted,2);snprintf(b,sizeof(b),"%s  /  Dayanıklılık %d%%",gradeNames[c%3],A::s.condition[find(c)][c%3]);text(d,y+273,b,14,muted,2);if(!matches(k,c))text(d,y+298,"Temel donanım uyuşmuyor veya parça kırık.",14,accent,2);}
  else text(d,y+247,"Bu yuva boş. Çantadan bir ürün tak.",16,muted,2);
  text(d,y+327,"Etkin zanaat bonusları (sınırlandırılmış)",16,accent,2);
  for(int j=0;j<effectCount;j++){float u=d+(j%2)*246,at=y+354+(j/2)*29;snprintf(b,sizeof(b),"%s  +%.1f",effectNames[j],bonus(j));text(u,at,b,14,bonus(j)>0?green:muted,1);}
  for(int f=0;f<4;f++){snprintf(b,sizeof(b),"%s %d/4",setNames[f],setPieces(f));text(d+(f%2)*246,y+523+(f/2)*19,b,14,setPieces(f)>=2?green:muted,2);}
  craftButton(d,y+558,480,"Enter  /  Yuvayı boşalt",c>=0);
 }else if(tab==3){
  int m=selected,j=stockIndex(m);text(d,y+217,materialNames[m],23,ivory,0);snprintf(b,sizeof(b),"Çantanda: %d",quantity(m));text(d,y+253,b,17,green,2);
  const char*source=m<4?"Temel kaynak noktaları, V16 pazarları ve düşman ganimetleri.":m<11?"Vardün ve Vapora'daki zanaat kaynak noktaları, yerel pazar.":m==11?"Kara Duvar gölgelerinden ganimet; pazardaki çok sınırlı stok.":m<16?"Arıtma tarifleri veya yerel zanaat pazarı.":"Arıtma tarifleriyle üretilir; satışa sunulmaz.";
  wrap(d,y+289,source,16,480,ivory);
  if(town>=0&&j>=0){
   snprintf(b,sizeof(b),"Yerel stok %d / 20   ·   İtibar %+d",A::s.stock[town][j],Society::s.town[town].rep);text(d,y+363,b,16,accent,2);
   snprintf(b,sizeof(b),"Alış %d VK   /   Satış %d VK",marketPrice(town,m,false),marketPrice(town,m,true));text(d,y+397,b,16,green,2);
   craftButton(d,y+508,235,"Enter  /  1 al");
   craftButton(d+246,y+508,235,"Space  /  3 al");craftButton(d,y+558,480,"T  /  1 sat");
  }else wrap(d,y+369,j<0?"Bu malzeme için eski yerel pazarı veya arıtma tariflerini kullan.":"Alım ve satım için yerleşim atölyesine yaklaş.",16,480,muted);
 }
 if(tab==4&&!v.empty())relicDetails(d,y,selected);
 if(note[0])wrap(x+36,y+661,note,14,900,good?green:V{1,.49,.38});
 text(x+962,y+690,"Tab: Sekme   /   W S: Seç   /   A D: Kalite-yuva   /   N veya Esc: Kapat",13,ivory,2,2);
}
void craftClick(int mx,int my){
 using namespace Artisan;int sx,sy;SDL_GetWindowSize(win,&sx,&sy);if(!sx||!sy)return;
 float u=mx*w/sx-(w-1000)*.5f,v=my*h/sy-(h-720)*.5f;
 if(u>=36&&u<960&&v>=68&&v<104){tab=std::min(4,int((u-36)/185));row=scroll=0;note[0]=0;return;}
 if(tab==4&&u>=36&&u<965&&v>=117&&v<152){Relic::sub=std::min(3,int((u-36)/231));row=scroll=0;note[0]=0;return;}
 if(tab==0&&u>=36&&u<965&&v>=117&&v<152){category=std::min(5,int((u-36)/155));qualityChoice=row=scroll=0;note[0]=0;return;}
 if(u>=36&&u<434&&v>=190&&v<600){row=scroll+int((v-190)/41);normalize();return;}
 if(u<462||u>943)return;
 if(tab==4&&Relic::sub==1&&v>=296&&v<350){Relic::socketChoice=u>=707;return;}
 if(tab==0&&v>=297&&v<328){qualityChoice=std::min(2,int((u-462)/161));return;}
 if(tab==1&&v>=346&&v<382&&u>=707){ringSlot=ringSlot==6?7:6;return;}
 if(v>=508&&v<544){if(tab==1)key(u<707?40:21);if(tab==3)key(u<707?40:44);}
 if(v>=558&&v<594){if(tab==0)key(u<707?40:21);if(tab==1)key(u<707?23:14);if(tab==2)key(40);if(tab==3)key(23);if(tab==4)key(40);}
}
