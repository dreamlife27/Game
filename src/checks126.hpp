void checks126(bool save){
 namespace W=World76;namespace P=Polity23;
 Age84::testMode=true;Slice58::active=false;woodland=true;
 arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Living::ensure();
 for(int i=0;i<9;i++){
  for(int &n:Society::s.town[i].stock)n=12;
  Relic::s.town[i].treasury=80;
 }
 auto bench=[](int i){positionAt(Living::bench(i)+Z*1.1f);};
 bench(0);auto &src=Society::s.town[0];src.stock[0]=24;
 Society::s.town[3].stock[0]=4;
 keyDown(64);decide(2);expect(page==W::relief&&W::viewed==3,"V91 shortage first");
 decide(2);decide(2);
 expect(page==W::comparePage&&W::offers(false).count==1,"V124 one demand");
 for(int i=0;i<4;i++)rpg.material[i]=4;
 Society::s.town[0].stock[3]=3;Society::s.town[1].stock[2]=6;
 auto list=W::offers(false);
 expect(list.count==3&&list.rows[0].pay>=list.rows[1].pay&&list.rows[1].pay>=list.rows[2].pay,"V124 ranked");
 screen("v126-market.ppm",save);
 decide(2);expect(W::offset==2,"V125 next");
 decide(1);expect(!W::offset,"V125 wrap");
 decide(0);expect(page==W::supplyPage&&W::viewed==list.rows[0].town&&W::quoted.pay==list.rows[0].pay,"V125 details");
 Relic::s.town[1].treasury=0;rpg.material[0]=0;
 decide(3);auto fit=W::offers(true);
 expect(page==W::comparePage&&fit.count==1&&fit.rows[0].town==0,"V126 filter");
 decide(0);expect(W::quoted.town==0&&rpg.material[3]==4&&Relic::s.town[0].treasury==80,"V126 browsing free");
 int fee=W::quoted.pay;decide(0);
 expect(page==W::relief&&rpg.material[3]==2&&Relic::s.town[0].treasury==80-fee,"V126 local payout");
 rpg.material[3]=0;decide(2);decide(3);expect(!W::offers(true).count&&options()==1,"V126 empty");
 decide(0);expect(page==W::supplyPage,"V126 return");
 checks123(false);
 puts("PASS V124-V126: comparison, pagination, inventory, treasury, settlement.");
}
