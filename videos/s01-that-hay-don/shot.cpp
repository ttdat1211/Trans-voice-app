// S1 "Thật hay đồn: trà sữa và thức khuya": 35 s dọc, 30 fps. Tủ tang vật giấy sáu ô,
// từng món bị đóng dấu CHƯA ĐỦ BẰNG CHỨNG. Bộ hình dùng chung: ../chung/giay.hpp.
// Chạy: STAMP=stamp.raw ./shot WIDTH HEIGHT FIRST COUNT  -> khung RGB24 ra stdout
#include "giay.hpp"
using namespace giay;

namespace shot{
// ---- Mốc thời gian (giây). sound.py và timeline.json dùng cùng mốc. ----
constexpr float FPS=30;
constexpr float FIRST=3.4f,EACH=4.f,MOVE=.65f; // món i hiện từ FIRST+i*EACH
constexpr float HIT=1.9f;                      // dấu đập sau khi vào ô
constexpr float OUT_A=27.3f,OUT_B=28.5f;       // lùi thấy cả tủ
constexpr float CARD_A=31.3f,CARD_B=31.8f;
float hitAt(int i){return FIRST+i*EACH+HIT;}

enum{PLATE=20,SCREEN};
constexpr float CW=2.95f,CH=3.75f,DEPTH=1.5f,PW=2.36f,PH=1.07f;
const Ink water(0x4E8FB0),pale(0xCFE3E6),tea(0xC98F5C),milk(0xEBCFA6),pearl(0x3A2622),kraft(0xC9A376);
const Ink back[6]={navy,Ink(0xD98C7C),Ink(0x79AAA3),Ink(0xD99A4E),Ink(0x9FB98A),Ink(0x8A6F9E)};
V cell(int i){int r=i/2,c=(i%2)^(r%2);return V((c-.5f)*CW,(r-1)*CH,0);} // từ hàng dưới lên, hình chữ S
V plateAt(int i){return cell(i)+V(0,-CH*.5f+.7f,.18f);}
vector<unsigned char> stampMask;
float stampInk(float u,float v){                // u,v trong [0,1], v từ trên xuống
  if(u<0||v<0||u>=1||v>=1||stampMask.empty())return 0;
  float x=u*1099,y=v*499;int i=min(1098,int(x)),j=min(498,int(y));x-=i;y-=j;
  auto g=[&](int a,int b){return stampMask[b*1100+a]/255.f;};
  return mix(mix(g(i,j),g(i+1,j),x),mix(g(i,j+1),g(i+1,j+1),x),y);
}
void disc(Press&s,Basis b,float r,float depth,Ink face,int n=36){s.ring(b.p,b.x,b.y,0,r,0,tau,depth,face,n);}

// ---------- sáu tang vật. b: gốc ở chân đồ vật, z hướng người xem ----------
void clockProp(Press&s,Basis b,float t){        // thức khuya
  float ring=.05f*sinf(t*38)*(fract(t*.8f)<.45f);b=b.roll(ring);
  Basis c=b.shift(V(0,.78f,0));
  disc(s,c,.68f,.34f,red);disc(s,c.shift(V(0,0,.18f)),.62f,.03f,core);disc(s,c.shift(V(0,0,.2f)),.55f,.03f,cream);
  for(int i=0;i<12;i++){V d=xy(tau*i/12);s.box(Basis{c.at(d*.47f+Z*.225f),c.x,c.y,c.z}.roll(tau*i/12),O,V(i%3?.07f:.13f,.035f,.02f),navy);}
  auto hand=[&](float a,float l,float w,Ink k,float z){Basis h=c.shift(V(0,0,z)).roll(-a);s.box(h,V(0,l*.5f-.05f,0),V(w,l,.02f),k);};
  hand(tau*(2.f/12+t*.01f),.3f,.075f,navy,.245f);hand(tau*(t*.12f),.44f,.05f,navy,.265f);disc(s,c.shift(V(0,0,.29f)),.055f,.03f,red,14);
  for(int j:{-1,1}){
    Basis k=c.roll(-j*.55f);
    s.lathe(k.shift(V(0,.7f,0)),yellow,{{0,.27f},{.05f,.26f},{.16f,.18f},{.2f,.03f},{.21f,0}},20);
    s.rod(c.at(j*.3f,-.52f),c.at(j*.48f,-.8f),.055f,navy,7);
  }
  s.box(c,V(.09f*sinf(t*38)*(fract(t*.8f)<.45f),.77f,.08f),V(.11f,.26f,.09f),navy);
  // Trăng khuyết và sao treo
  V m=b.at(-.95f,1.72f,.35f);
  s.patch(18,1,yellow*1.08f,[&](float u,float v){float a=mix(-2.05f,2.05f,u)+pi;V o=xy(a)*.3f,i=V(.13f,0,0)+xy(mix(-1.75f,1.75f,u)+pi)*.24f;if(u<.001f||u>.999f)i=o;return m+mix(o,i,v);});
  for(int k=0;k<4;k++){V q=b.at(-.45f+.52f*k,1.95f+.16f*sinf(k*2.4f),.3f);float r=.07f+.02f*sinf(t*3+k*2);
    for(int j=0;j<2;j++)s.box(Basis{q}.roll(j*pi/4),O,V(r*1.5f,r*1.5f,.02f),core);}
}
void teaProp(Press&s,Basis b,float t){          // trà sữa
  b=b.roll(.025f*sinf(t*2.3f));
  auto wall=[](float y){return .42f+.17f*y/1.35f;};
  int n=16;
  for(int j=0;j<6;j++){float a=j*1.35f/6,c=(j+1)*1.35f/6;s.tube(b.at(0,a),b.at(0,c),wall(a),wall(c),Ink(mix(tea.color,milk.color,ease(1,5,j))),n,j==0,false);}
  for(int k=0;k<n;k++){V d=xz(tau*k/n);s.beam(b.at(d*wall(0)*1.005f),b.at(d*wall(1.35f)*1.005f+Y*1.35f),.012f,.012f,core);}
  for(int k=0;k<26;k++){float y=.09f+.15f*(k%3)+.04f*randf(k),a=tau*(k*.618f);V d=xz(a);
    s.ball(b.at(d*(wall(y)-.02f)+Y*(y+.012f*sinf(t*4+k))),V(.085f),Ink(pearl.color,DARK),10,8);}
  s.lathe(b.shift(V(0,1.35f,0)),pale,{{0,.62f},{.07f,.63f},{.09f,.57f},{.25f,.5f},{.38f,.33f},{.43f,.12f}},24);
  s.tube(b.at(0,1.33f),b.at(0,1.4f),.635f,.635f,core,24);
  Basis st=b.shift(V(.03f,1.55f,0)).roll(-.16f);s.tube(st.at(0,0),st.at(0,.95f),.085f,.085f,red,10);
  for(int k=0;k<4;k++)s.tube(st.at(0,.3f+.18f*k),st.at(0,.37f+.18f*k),.089f,.089f,core,10);
  Basis lab=b.shift(V(0,.88f,.5f)).pitch(.12f);disc(s,lab,.23f,.04f,cream,24);
  for(int j:{-1,1})disc(s,lab.shift(V(j*.055f,.03f,.03f)),.075f,.02f,red,14);
  s.tri(lab.at(-.125f,.01f,.045f),lab.at(0,-.14f,.045f),lab.at(.125f,.01f,.045f),red);
}
void showerProp(Press&s,Basis b,float t){       // tắm đêm
  auto pipe=[&](float u){return bez(b.at(-.95f,.0f,-.4f),b.at(-1.0f,2.75f,-.4f),b.at(-.2f,2.6f,-.1f),b.at(.05f,1.93f,.05f),u);};
  s.sweep(24,8,core*.97f,pipe,[](float){return V(.065f);});
  Basis h=b.shift(V(.08f,1.78f,.06f)).roll(.12f);
  s.tube(h.at(0,.18f),h.at(0,0),.12f,.5f,yellow,18,true,false);s.tube(h.at(0,0),h.at(0,-.08f),.52f,.52f,core,18);
  for(int k=0;k<30;k++){float a=k*2.39996f,r=.42f*sqrtf((k+.5f)/30),u=fract(t*.95f+randf(k+7));
    V q=h.at(xz(a)*r*(1+.35f*u)-Y*(.12f+1.5f*u));float g=ease(0,.1f,u)*ease(1,.9f,u);
    s.oval(q,X*.032f*g,Y*(.095f*g),Z*.032f*g,k%3?water:pale,7,6);}
  for(int k=0;k<3;k++){float u=fract(t*.7f+k/3.f);s.ring(b.at(.1f,.03f,.1f),b.x,b.z,.2f+.45f*u,.23f+.45f*u+.03f*(1-u),0,tau,.02f,pale,26);}
  // khăn vắt trên thanh
  s.rod(b.at(.62f,1.2f,-.45f),b.at(1.35f,1.2f,-.45f),.035f,navy,6);
  s.patch(10,8,cream,[&](float u,float v){return b.at(.72f+.5f*u,1.24f-.95f*v,-.38f+.05f*sinf(u*13+v*2+.6f*sinf(t*1.7f))*v);});
  for(int k=0;k<2;k++)s.patch(10,1,red,[&](float u,float v){return b.at(.72f+.5f*u,.5f-.12f*k-.05f*v,-.365f+.05f*sinf(u*13+1.4f+.6f*sinf(t*1.7f))*.8f);});
}
void phoneProp(Press&s,Basis b,float t){        // dùng điện thoại
  float buzz=fract(t*.7f)<.3f?1:0;b=b.shift(V(.012f*sinf(t*90)*buzz,.02f,0)).yaw(-.22f+.05f*sinf(t*1.3f)).roll(.07f);
  s.cushion(b.shift(V(0,1.05f,0)),V(1.12f,2.05f,.17f),.07f,navy,3);
  s.box(b,V(0,1.05f,.087f),V(1.0f,1.88f,.012f),Ink(0xEAF4F0,SCREEN));
  s.box(b,V(0,1.93f,.1f),V(.28f,.05f,.02f),navy);
  float scroll=fract(t*.32f)*.52f;
  for(int k=-1;k<4;k++){float y=.32f+.52f*k+scroll;float g=ease(.16f,.3f,y)*ease(1.8f,1.66f,y);if(g<.03f)continue;
    int id=k-int(floorf(t*.32f));bool r=((id%2)+2)%2;float w=.5f+.18f*randf(id+40);
    s.box(b,V(r?.44f-w*.5f:-.44f+w*.5f,y,.105f),V(w,.3f*g,.025f),r?teal:yellow);
    for(int j=0;j<2;j++)s.box(b,V((r?.44f-w*.5f:-.44f+w*.5f)-.03f-.05f*j,y+.05f-.1f*j,.122f),V((w-.16f)-.1f*j,.028f*g,.01f),core);}
  for(int k=0;k<3;k++){float u=fract(t*.45f+k/3.f),g=.13f*sinf(pi*u);V q=b.at(.72f+.09f*sinf(u*7+k*2),1.1f+1.05f*u,.15f);Basis l{q};
    for(int j:{-1,1})disc(s,l.shift(V(j*g*.45f,g*.25f,0)),g*.6f,.03f,red,12);s.quad(l.at(-g*.95f,0,.016f),l.at(0,-g*1.05f,.016f),l.at(g*.95f,0,.016f),l.at(0,g*.3f,.016f),red);}
}
void bottleProp(Press&s,Basis b,float t){       // uống ít nước: chai gần cạn
  b=b.roll(.05f*sinf(t*2.1f));
  auto rad=[](float y){return y<1.25f?.42f-.025f*sq(sinf(y*8)):mix(.42f,.17f,ease(1.25f,1.65f,y));};
  float lv=.3f;int n=16;
  for(int j=0;j<16;j++){float a=j*.105f,c=a+.105f;s.tube(b.at(0,a),b.at(0,c),rad(a),rad(c),a<lv-.05f?water:pale,n,j==0,false);}
  s.patch(32,1,core,[&](float u,float v){V d=xz(u*tau);float y=lv+.05f*sinf(u*tau*2+t*5)+.045f*v;return b.at(d*(rad(y)+.014f)+Y*y);},true);
  s.tube(b.at(0,1.68f),b.at(0,1.8f),.17f,.17f,pale,14);s.tube(b.at(0,1.78f),b.at(0,2.02f),.22f,.21f,red,14,true,false);
  s.tube(b.at(0,.7f),b.at(0,1.12f),.435f,.435f,cream,16,false,false);
  Basis d=b.shift(V(0,.88f,.44f));s.oval(d.at(0,-.03f,0),b.x*.09f,b.y*.09f,b.z*.03f,water,12,8);s.tri(d.at(-.08f,.01f,.01f),d.at(.08f,.01f,.01f),d.at(0,.17f,.01f),water);
  // ly rỗng bên cạnh
  Basis g=b.shift(V(.82f,0,.1f));s.tube(g.at(0,0),g.at(0,.62f),.2f,.27f,pale*1.05f,12,false,false);s.ring(g.at(0,.62f),b.x,b.z,.235f,.28f,0,tau,.03f,core,20);disc(s,Basis{g.at(0,.1f),b.x,b.z,b.y},.2f,.02f,water,16);
}
void yarnProp(Press&s,Basis b,float t){         // căng thẳng: cuộn len rối
  Basis c=b.shift(V(0,.82f,0)).roll(.07f*sinf(t*5.1f)).yaw(.1f*sinf(t*3.7f));
  s.ball(c.p,V(.62f),purple*.7f,18,12);
  for(int k=0;k<15;k++){V ax=unit(V(signedf(k+3),signedf(k+33),signedf(k+63))),u=orthogonal(ax),v=cross(ax,u);float tilt=.28f*signedf(k+93);
    s.patch(44,6,(k%4==0?red:k%4==1?yellow:purple)*(1+.06f*signedf(k)),[&](float a,float w){
      float th=a*tau,wob=.1f*sinf(3*th+k);V d=unit(u*cosf(th)+v*sinf(th)+ax*(tilt+wob));V side=unit(cross(ax,d));V q=unit(cross(d,side));
      float phi=w*tau,r=.7f+.05f*randf(k+20);return c.at(d*(r+.045f*cosf(phi))+q*(.045f*sinf(phi)));},true,true);}
  s.sweep(40,6,red,[&](float u){return b.at(.55f+.62f*u,.07f+.32f*sinf(pi*u*2.4f)*sinf(pi*u*2.4f)*(1-u*.6f),.35f+.25f*sinf(u*9+.3f*sinf(t*2)));},[](float){return V(.045f);});
  for(int k=0;k<4;k++){                       // tia chớp giấy quanh cuộn len
    float a=mix(.5f,2.65f,k/3.f),p=.06f*sinf(t*9+k*2);Basis z{c.p+xy(a)*(1.08f+p)+Z*.5f};z=z.roll(a-pi/2);
    s.quad(z.at(-.02f,.26f),z.at(-.1f,0),z.at(.01f,.02f),z.at(.08f,.26f),yellow);s.quad(z.at(-.03f,.05f),z.at(.1f,.05f),z.at(-.0f,-.22f),z.at(-.01f,-.02f),yellow);}
}
void stampTool(Press&s,V hit,float off){        // con dấu gỗ, mặt dấu quay về -z
  Basis b{hit+V(1.5f*off,.75f*off-.02f,3.2f*off)};b=b.yaw(.55f*off).roll(.07f-.25f*off);
  s.box(b,V(0,0,.03f),V(PW*.93f,PH*.9f,.06f),red*.8f);
  s.box(b,V(0,0,.17f),V(PW*.97f,PH*.95f,.22f),kraft);s.box(b,V(0,0,.29f),V(PW*.9f,PH*.84f,.03f),kraft*1.12f);
  Basis h{b.at(0,0,.3f),b.x,b.z,-b.y};
  s.lathe(h,red,{{0,.3f},{.08f,.29f},{.16f,.15f},{.5f,.13f},{.62f,.2f},{.78f,.27f},{.95f,.25f},{1.06f,.13f},{1.09f,0}},24);
  s.lathe(h.shift(V(0,.13f,0)),yellow,{{0,.19f},{.02f,.21f},{.05f,.21f},{.07f,.18f}},24);
}

void take(int f,int w,int h){
  float t=f/FPS,q=(f/2*2)/FPS;                 // vật thể theo nấc 15 hình/giây
  Press s;
  // tủ giấy
  float X0=CW+.08f,Y0=1.5f*CH+.08f;
  for(int c=0;c<=2;c++){float x=(c-1)*CW;s.box(V(x,0,-DEPTH*.5f+.25f),V(.16f,3*CH+.3f,DEPTH+.5f),cream);s.box(V(x,0,.515f),V(.2f,3*CH+.34f,.03f),core);}
  for(int r=0;r<=3;r++){float y=(1.5f-r)*CH;s.box(V(0,y,-DEPTH*.5f+.25f),V(2*CW+.3f,.16f,DEPTH+.5f),cream);s.box(V(0,y,.52f),V(2*CW+.36f,.2f,.03f),core);}
  s.box(V(0,Y0+.18f,-.3f),V(2*X0+.35f,.2f,DEPTH+.8f),red);
  for(int k=0;k<21;k++)s.box(Basis{V(-2.9f+.29f*k,Y0+.18f,.62f)}.roll(pi/4),O,V(.09f,.09f,.03f),core);
  for(int i=0;i<6;i++){
    V c=cell(i);float hit=hitAt(i),u=q-hit;
    float jump=u>0&&u<.7f?.2f*abs(sinf(pi*u/.35f))*expf(-4*u):0,tilt=u>0?.1f*sinf(u*26)*expf(-5*u):0;
    if(q>OUT_B){float v=q-OUT_B-.12f*i;if(v>0)jump+=.16f*abs(sinf(pi*v/.42f))*expf(-1.3f*v);}
    if(q<FIRST){float v=q-.12f*i;if(v>0)jump+=.22f*abs(sinf(pi*v/.4f))*expf(-2.2f*v);}
    s.quad(c+V(-CW*.5f,-CH*.5f,-DEPTH+.02f),c+V(CW*.5f,-CH*.5f,-DEPTH+.02f),c+V(CW*.5f,CH*.5f,-DEPTH+.02f),c+V(-CW*.5f,CH*.5f,-DEPTH+.02f),back[i]);
    for(int k=0;k<9;k++){float x=-CW*.5f+CW*(k+.5f)/9;s.quad(c+V(x-.05f,-CH*.5f,-DEPTH+.03f),c+V(x+.05f,-CH*.5f,-DEPTH+.03f),c+V(x+.05f,CH*.5f,-DEPTH+.03f),c+V(x-.05f,CH*.5f,-DEPTH+.03f),back[i]*1.1f);}
    s.box(c+V(0,-CH*.5f+.62f,-.65f),V(CW-.16f,1.1f,1.25f),back[i]*.8f);   // bục
    s.box(c+V(0,-CH*.5f+1.19f,-.63f),V(CW-.14f,.05f,1.33f),core);
    Basis b=Basis{c+V(0,-CH*.5f+1.22f+jump,-.6f)}.roll(tilt);
    // thu nhỏ đồ vật cho vừa ô
    Press o;Basis e{};float k=i==2||i==3?.86f:i==4?.94f:i==1?.9f:.98f;
    if(i==0)clockProp(o,e,q);else if(i==1)teaProp(o,e,q);else if(i==2)showerProp(o,e,q);else if(i==3)phoneProp(o,e,q);else if(i==4)bottleProp(o,e,q);else yarnProp(o,e,q);
    if(i==4)b.p.x-=.28f;
    for(auto a:o.tris){a.p=b.at(a.p*k);a.q=b.at(a.q*k);a.r=b.at(a.r*k);a.n=b.dir(a.n);a.l=b.dir(a.l);a.k=b.dir(a.k);s.tris.push_back(a);}
    // tấm thẻ sẽ bị đóng dấu
    V p=plateAt(i);s.box(p,V(PW+.12f,PH+.12f,.03f),core);s.box(p+Z*.025f,V(PW,PH,.03f),Ink(0xFFFAEE,PLATE));
    float a=ease(-.62f,-.03f,u);                // vào nhanh, giữ, rút
    if(u>-.62f&&u<.75f){float off=u<0?1-a*a:ease(.13f,.7f,u);stampTool(s,p+Z*.05f,off);}
  }
  Shade cast(s,V(-.5f,.62f,1),V(0,0,0),15,min(2200,int(w*2.1f)));
  // tường giấy phía sau
  s.quad(V(-14,-16,-2.4f),V(14,-16,-2.4f),V(14,16,-2.4f),V(-14,16,-2.4f),Ink(0xE9D9BE));
  for(int k=0;k<26;k++){float x=-13+1.05f*k;s.quad(V(x-.16f,-16,-2.38f),V(x+.16f,-16,-2.38f),V(x+.16f,16,-2.38f),V(x-.16f,16,-2.38f),Ink(0xE2CFB0));}

  Lens l(w,h);
  V aim(0,2.35f,0);float span=8.6f-.3f*ease(0,FIRST,t);
  for(int i=0;i<6;i++){float a=FIRST+i*EACH-MOVE*.5f,u=ease(a,a+MOVE,t);
    aim=mix(aim,cell(i)+V(0,.1f,0),u);span=mix(span,3.3f-.12f*step(a+MOVE,a+EACH,t),u);
    // hơi lùi khi sang ô mới
    if(i)span+=.55f*sinf(pi*step(a,a+MOVE,t));}
  float o=ease(OUT_A,OUT_B,t);aim=mix(aim,V(0,2.0f,0),o);span=mix(span,8.3f-.2f*step(OUT_B,CARD_A,t),o);
  float kick=0;for(int i=0;i<6;i++){float u=t-hitAt(i);if(u>=0)kick+=expf(-9*u)*sinf(u*60);}
  aim+=V(.012f,.03f,0)*kick;
  V eye=aim+V(-.9f+.25f*sinf(t*.7f),1.05f,13);
  l.view(eye,aim,span);
  if(t>CARD_A){
    V z=unit(aim-eye),x=unit(cross(z,Y)),y=cross(x,z);float u=ease(CARD_A,CARD_B,t),hh=span*.5f*h/w*(8/len(aim-eye));V o=eye+z*8-y*(hh*2.3f*(1-u));
    s.block(o,x*hh,y*(hh*1.12f),z*.03f,Ink(0xFBF1DE,CARD));s.block(o+y*(hh*1.12f),x*hh,y*.02f,z*.035f,Ink(0xC8423B,CARD));
    float g=hh/5.4f;auto on=[&](float a,float b){return Basis{o+x*(a*hh)-y*(b*hh)-z*.5f,x,y,-z}.roll(.06f*sinf(q*2+a*5));};
    redCell(s,on(-.36f,.72f).pitch(1.05f),.44f*g*1.25f,3);whiteCell(s,on(0,.7f),.44f*g*1.25f,4);platelet(s,on(.35f,.74f).pitch(1.f),.31f*g*1.25f,2);
  }
  l.sun=cast.sun;l.sun.resolution=1;
  auto shader=[&](Sample a){
    if(a.m==CARD)return a.base*(.985f+.018f*grain(a.p));
    V base=a.base;
    if(a.m==PLATE){
      int i=0;float best=1e9;for(int k=0;k<6;k++){float d=len2(a.p-plateAt(k));if(d<best){best=d;i=k;}}
      V d=a.p-plateAt(i);float dx=d.x,dy=d.y;
      float c=cosf(.07f),sn=sinf(.07f),x=(c*dx+sn*dy)/(PW*.9f)+.5f,y=.5f-(-sn*dx+c*dy)/(PH*.88f);
      if(q>=hitAt(i)){
        float wear=ease(-.62f,-.2f,noise(dx*19+i*9,dy*19)+.45f*noise(dx*60,dy*60+i*5));
        base=mix(base,rgb(0xC02F2B),stampInk(x,y)*mix(.35f,.97f,wear));
      }else{                                     // khung nét đứt chờ đóng dấu
        float ex=PW*.5f-.13f-abs(dx),ey=PH*.5f-.13f-abs(dy),e=min(ex,ey),along=ex<ey?dy:dx;
        if(e>0&&e<.028f&&fract(along*5.5f)<.58f)base=base*.62f;
      }
    }
    V o=paper(a,base,(a.p.z<-1.3f?.45f+.55f*cast.at(a.p,a.n):cast.at(a.p,a.n)),V(1.02f,.9f,.76f),V(.42f,.44f,.47f));
    if(a.m==SCREEN)o=mix(o,V(.86f,.97f,.95f),.55f);
    return o;
  };
  l.shoot(s,shader,[](V){return rgb(0xE9D9BE);},.4f);
  if(t<CARD_A)l.lensblur(l.cam.focus,14,1.1f,8);
  l.f.halo(.1f,.86f,.014f);
  l.print(.4f*(1-ease(CARD_A,CARD_B,t)),.008f,.86f,1.02f);
}
}

int main(int argc,char**argv){
  if(argc!=5)return 2;
  if(FILE*f=fopen(getenv("STAMP")?getenv("STAMP"):"stamp.raw","rb")){shot::stampMask.resize(1100*500);if(fread(shot::stampMask.data(),1,550000,f)!=550000)return 3;fclose(f);}else return 3;
  int w=atoi(argv[1]),h=atoi(argv[2]),f=atoi(argv[3]),n=atoi(argv[4]);
  for(int i=f;i<f+n;i++)shot::take(i,w,h);
}
