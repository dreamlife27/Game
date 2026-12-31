// Shared settlement/off-road hubs; clearance is part of the real collision layout.
namespace Living {
int revision=0;
const V forestPosts[]={{-29,0,-98},{-114,0,-132},{-127,0,129},{-29,0,120},{24,0,80},{113,0,80}};
const V tradePosts[]={{72,0,132},{150,0,-15},{56,0,-146},{-96,0,-122},{-139,0,0},{-55,0,118}};
int hubs(){return (Grove::ex.fields?6:3)+6;}
int settlements(){return Grove::ex.fields?6:3;}
V center(int i){return i<settlements()?(Grove::ex.fields?Grove::port[i]:Grove::camps[i]):(Grove::ex.fields?tradePosts[i-settlements()]:forestPosts[i-settlements()]);}
V bench(int i){return center(i)+X*2.7f+Z*4.8f;}
bool clearing(V p){for(int i=0;i<hubs();i++)if(Grove::dist(p,center(i))<(i<settlements()?0:8.4f))return true;return false;}
}
