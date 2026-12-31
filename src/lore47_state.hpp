// V47 narrative extension. All runtime pages are transient; only completed episodes
// and explicit evidence decisions are saved in the same atomic CRC envelope.
namespace Lore47 {
constexpr int logPage=86;
enum Beat { HOME, DEATH, DEPARTURE, MARKET, RELAY, COG, BORDER, PATH,
  PRICE, TEMPLE, FERRUM, SARKA, PROOF, WALL, CRYSTAL, RETURN, LETTERS,
  ALLY, VOICE, FILE, EPILOGUE, MEM_HOME, MEM_MARKET, MEM_NODE, SHADOW, COUNT };
struct State {
 int magic=470247;
 uint32_t seen=0;
 int witness=0,temple=0,record=0;
 bool valid() const {
  const uint32_t mask=(uint32_t(1)<<COUNT)-1;
  return magic==470247&&!(seen&~mask)&&witness>=0&&witness<=2&&temple>=0&&temple<=2&&record>=0&&record<=2
   &&(!witness||seen&(1u<<COG))&&(!temple||seen&(1u<<TEMPLE))&&(!record||seen&(1u<<PROOF));
 }
} s;
int beat=-1,line=0,selected=0;
bool testMode=false,wrong=false;
void clearRuntime(){beat=-1;line=selected=0;wrong=false;}
bool enabled();
bool seen(Beat b){return (s.seen&(1u<<b))!=0;}
void onPage(int);
bool advance(int);
int chapter();
void openLog();
void logKey(int);
}
