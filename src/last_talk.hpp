bool routePass(){return s.side==3||data.lower>=10||trained(NEGOTIATE)||pact.votes[2]==2||pact.votes[0]==1;}
Speech lastTalk(){
 auto &p=pact;int k=s.step;static char text[365],opt[3][124];
 switch(k){
 case LETTERS:return {4,"Sarka Ü'ül",voted()?"Son tren birazdan kalkacak. Bir koltuk daha var. Kalan mektubun sahibi tek başına karar verecek.":"Üç yardım çağrısı. İki tren. Birini cevapsız bırakacağız. Ben olsam kendi sesimi kimin duyacağını düşünürdüm.",letter(district(0)),letter(district(1)),voted()?nullptr:letter(2)};
 case WING:return {2,"Genç Kanat",s.side==3?"Getirdiğin kayıt elimizde. İtirafları Primus'a sattıklarını ispatlayabiliriz. Gece yarısını bekleyelim mi?":"İtiraflarımızı Primus'a satmışlar. İsimleri örtersek bize inanmayacaklar. Örtmezsek içeridekiler hedef olacak.","Yayımla.   /   Kanat +30, Primus düşman","İsimleri gizle, kanıtı sakla.","Primus'a haber ver."};
 case COGS:return {3,"Uyananlar",Chronicle49::s.choices[2]==1?"İlkin’in anonim çıkış sayımı elimize ulaştı. Kimseyi ifşa etmeden çağrıyı duyurduk. Şimdi örgütlenme kararı bize ait.":Chronicle49::s.choices[2]==2?"İlkin’in şifreli fişleri temsilcilerde. Dönmek isteyenler de çıkmak isteyenler de konuşabiliyor. Şimdi karar veriyoruz.":"Yirmi iki saat kapsülde. İki saat törende. Ablam dün ilk kez bir öğle vakti gördü. Onu tekrar uyutamam. Aşağıda bin kişi daha var.","Hep birlikte uyanın.   /   Örgütlen","Sizi Vapora'ya götürelim.","Döngüyü tekrar başlat."};
 case VOTE:return {1,"Kai Valdimyr",Chronicle49::s.choices[1]==1?"İlaç hattını koruduğunu unutmadım. Çarklarla ticaretimiz büyüdü. Genç Kanat limanı istiyor; bağımsız yük hattımızı teslim edersek bunun bedeli olacak.":Chronicle49::s.choices[1]==2?"Kervan defterini meclise verdin; para geldi, denetimler arttı. Şimdi Genç Kanat limanı istiyor. Kime bağımlı olacağımıza karar veriyoruz.":"Oylar başa baş. Genç Kanat bize silah verecek. Karşılığında liman istiyorlar. Limanı verirsek bir daha bizden izin istemezler.","Vapora kendi kalsın.","Limanı aç.   /   Askerî geçiş izni","Çekimserim."};
 case SORTIE:return {-1,"Kuzey hattı",routePass()?"Yarıkta iki muhafız var. Dostların mühürlü bir geçiş izni yolladı. Muhafızları kendin de durdurabilirsin.":"Yarıkta iki muhafız var. Sessiz geçiş için Genç Kanat, Vapora ittifakı, alt kademe desteği veya Pazarlık gerekir.","Yarığa git.   /   Çatışma ve ganimet",routePass()?"Yetki mührüyle hattı kapat.":"Eğitim alıp geri dön."};
 case TRIAL1:
  if(!route())return {4,"Erlik Kapısı","Altıncı girişimde orada bir parçamı bıraktım. Duvar o parçayla konuşuyor. İkimiz de ağzımızı açarsak hangimizi tanırsın?","İçerideki parçanı bulalım.","Sana inanıyorum. Burada kal."};
  if(route()==1)return {4,"Yasak birleşim","Tamag ile Uçmag'ı yan yana çizdim. Taşın içinden bir kalp sesi geliyor. Devam edersek bu işareti herkes öğrenebilir.","Birleşimi dene.   /   Paylaşım yolunu aç","Sadece izle."};
  return {-1,"Düğüm","Uyananlar tekrar sisteme bağlanmayı reddediyor. Zorunlu dönüş emri hazır. Kai üçüncü bir kanal açmış.","Geri bağla.","Gizlice serbest bırak.","Kai'nin kanalına aktar."};
 case TRIAL2:
  if(!route())return {4,"Yargılama","Ses seni suçlamıyor. Sadece soruyor. Bıraktığın her parçanın arkasından kapıyı kapatacak mısın?","Kabul ediyorum.   /   Çapa +3, serbest bırak","Reddediyorum.   /   Akım +3, uyku"};
  if(route()==1)return {4,"Yedinci sandalye","Konsey, sırayı doğru çizmeni istiyor. Anı önce gelir. Sonra ışık. Sonra denge. Su her zaman sona akar.","Bitig, Kün, Tört, Su","Kün, Bitig, Tört, Su","Tört, Bitig, Su, Kün"};
  return {-1,"Omnis","Yedi milyon ayrı cevap buldum. Hiçbiri diğerine benzemiyor. Senin cevabını istiyorum. Ben neyim?","Seni yapanların son emrisin.","Bilmiyorum.","Sen ne olduğunu düşünüyorsun?"};
 case OATH:
  if(!route())return {4,"Sekizinci giriş",p.task[0]==1?"Kayıp parçam elimi tuttu. İki taraftan birden tutarsak belki Duvar'ı dengede bırakabiliriz.":"İçerideki parçam hâlâ bekliyor. Sen de girersen belki ikimizi bir arada tutabilirsin.","Sarka ile gir.   /   Dengeyi aç","Onu durdur."};
  if(route()==1)return {4,"Son aktarım","Avucumu açtığımda bildiğim her sembol sana geçecek. Bir kere aldığında onların son kopyasını silemezsin.",p.task[0]==1||p.task[1]==1?"Aktarımı kabul et.":"Konsey sınamasını tekrarla.","Reddet.   /   Silme yolunu aç"};
  return {-1,"Entegrasyon","Birleşirsek artık içimde yalnız değilim. Beni kapatmak istiyorsan şimdi geri çekil. Sonra bunu ikimizden de isteyeceksin.","Kabul et.   /   Birleşme yolunu aç","Reddet.   /   Kapatma yolunu aç"};
 case VOICE:
  if(!route())return {-1,"Norm","Bir rüzgârın seni çağırmasına şaşırmazdın. Ben de öyleyim. Sadece ilk defa duyuyorsun. Beni anlıyor musun?","Seni anlıyorum.   /   Uzun koruma","Senden korkuyorum.   /   Geniş geçit","Git.   /   Basınç +30, hızlı dolum"};
  if(route()==1)return {-1,"İlk yazı","[Bitig] [Kün] [Tört] [Su]. Bil ki ışık dengede akar. Yazı taşın üstünde belirmiyor. Avucunun içinde beliriyor.","İnan.   /   Çapa +2, uzun koruma","Kaynağını sorgula.   /   Geniş geçit"};
  return {-1,"İki ses","Omnis konuşuyor. “Dışarıdan gelen bir ses var. Onu duymamı ister misin?” Sesin arkasında bir başka ses. O da izin istiyor.","Omnis'e güven.   /   Erozyon -10","Dinle.   /   Erozyon +20, geniş geçit","İkisini de reddet.   /   Hızlı dolum"};
 case FILEZERO:
  if(!s.sub)return {-1,"NORM_İLK_SES.dat",!route()?"Y420   09.14.03   /   0 KB. “Ben buradaydım. Gözlerim yoktu. Şimdi görüyorum.” İlk nefesin altında kendi nabzın var.":route()==1?"Y420   09.14.03   /   0 KB. “İlk nefes. İlk sembolü ben çizdim.” Taşların üzerindeki her işaret bu sesin yankısıymış.":"Y420   09.14.03   /   0 KB. Yedi milyon kanal tek frekansta birleşiyor. Norm'un ilk sözü bir emir değil. “NEDEN?”","Son kararı ver.","Biraz daha bekle."};
  if(s.sub==1){
   for(int i=0;i<3;i++)snprintf(opt[i],124,"%s    /    %s",endings[route()][i],unlocked(i)?"Açık":cost[route()][i]);
   return {-1,"İlk ses","Ne yapacaksın? Yalnızca açtığın yolları seçebilirsin. Son karardan önce bir kez daha sorulacak.",opt[0],opt[1],opt[2]};
  }
  return {-1,endings[route()][s.sub-2],after[route()][s.sub-2],"Bu bedeli kabul ediyorum.","Seçeneklere dön."};
 default:
  snprintf(text,sizeof(text),"%s   /   %s. Hikâyen burada bitti. Vardün'e gitmek için günlüğü açıp F'ye basabilirsin.",paths[route()],coalition());
  return {-1,"Sonsöz",text,"Son sayfayı oku.","Vardün'e geç.","Burada kal."};
 }
}
