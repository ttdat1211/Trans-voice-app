// L1 "Trà sữa có gây ung thư máu không?": video ngang, tám phần. Hình bám theo mốc từng đoạn lời
// đọc (moc.py), nên khi có giọng thật chỉ cần chạy lại, không sửa file này.
// Chạy: MOC=moc.txt CHU=chu.raw ./shot WIDTH HEIGHT FIRST COUNT  -> khung RGB24 ra stdout
#include "../chung/dovat.hpp"
#include "../chung/bando.hpp"
#include "nhamay.hpp"
#include "chu.hpp"
#include <sstream>
#include <fstream>
using namespace giay;

namespace shot{
constexpr float FPS=24;
struct Sec{float at,dur;vector<float> p;};vector<Sec> secs;
struct Img{int w,h;vector<unsigned char> d;};vector<Img> imgs;

// ---------- giấy có chữ ----------
enum{GLOW=30,FLOOR=31,TABLE=32,PANEL=1000};
struct Panel{Basis b;float w,h;int tex;V ink;float show,wear;};vector<Panel> panels;
// show: 0..1 lộ dần theo dòng (viết tay); wear: mực dấu mộc loang
Ink sheet(Basis b,float w,float h,V paper,int tex,V ink,float show=1,float wear=0){panels.push_back({b,w,h,tex,ink,show,wear});return Ink(paper,PANEL+int(panels.size())-1);}
void card(Press&s,Basis b,float w,float h,V paper,int tex,V ink,float show=1,float wear=0,float depth=.05f){
  s.box(b,V(0,0,-depth*.5f-.004f),V(w,h,depth),Ink(paper*.97f,EDGE));
  s.quad(b.at(-w/2,-h/2),b.at(w/2,-h/2),b.at(w/2,h/2),b.at(-w/2,h/2),sheet(b,w,h,paper,tex,ink,show,wear));
}
V printed(const Sample&a){
  const Panel&p=panels[a.m-PANEL];if(p.tex<0)return a.base;
  V q=p.b.inv(a.p);const Img&g=imgs[p.tex];
  float s=min(p.w/g.w,p.h/g.h),x=q.x/s+g.w*.5f,y=g.h*.5f-q.y/s;if(x<0||y<0||x>=g.w-1||y>=g.h-1)return a.base;
  if(p.show<1){float rows=9,l=y/g.h*rows,n=p.show*rows,r=floorf(l);if(r>n)return a.base;if(n-r<1&&x/g.w>n-r)return a.base;}
  int i=int(x),j=int(y);x-=i;y-=j;auto at=[&](int u,int v){return g.d[v*g.w+u]/255.f;};
  float k=mix(mix(at(i,j),at(i+1,j),x),mix(at(i,j+1),at(i+1,j+1),x),y);
  if(p.wear>0)k*=mix(.4f,.97f,ease(-.7f,-.28f,noise(q.x*19+p.tex*9,q.y*19)+.45f*noise(q.x*60,q.y*60)));
  return mix(a.base,p.ink,k);
}
const V INK(.11f,.10f,.11f),PAPERW=rgb(0xFFFAEE),RED=rgb(0xC02F2B),GREEN=rgb(0x23705F),OCHRE=rgb(0x9A6A1C),RGBN=rgb(0x2F5663);

struct Look{V aim,eye;float span;V sun{-.5f,.62f,1};float reach=16;V key{1.02f,.9f,.76f},fill{.42f,.44f,.47f},sky=rgb(0xE9D9BE);float aperture=12,window=0;};
struct Cam{V aim,off;float span;};
Cam go(Cam a,Cam b,float u){return{mix(a.aim,b.aim,u),mix(a.off,b.off,u),mix(a.span,b.span,u)};}
Press g;                                        // hậu cảnh không đổ bóng
template<class F>void put(Press&s,Basis b,float k,F draw){Press o;draw(o);for(auto a:o.tris){a.p=b.at(a.p*k);a.q=b.at(a.q*k);a.r=b.at(a.r*k);a.n=b.dir(a.n);a.l=b.dir(a.l);a.k=b.dir(a.k);s.tris.push_back(a);}}
float hop(float u,float a=.2f){return u>0&&u<1.2f?a*abs(sinf(pi*u/.4f))*expf(-3*u):0;}
float land(float at,float q){return ease(at-.45f,at,q);}   // 0 -> 1 lúc vật tới chỗ

void helix(Press&s,Basis b,float len,float r,float t,int n,int odd,float turn=1.15f){
  for(int k=0;k<2;k++)s.sweep(n*3,6,k?teal:red,[&](float u){float a=u*len*turn+t+k*pi;return b.at(r*cosf(a),(u-.5f)*len,r*sinf(a));},[&](float){return V(r*.13f);});
  const Ink c[4]={yellow,cream,rose,tan_};
  for(int i=0;i<n;i++){float u=(i+.5f)/n,a=u*len*turn+t;V p=b.at(r*cosf(a),(u-.5f)*len,r*sinf(a)),q=b.at(-r*cosf(a),(u-.5f)*len,-r*sinf(a)),m=mix(p,q,.5f);
    if(i==odd){float w=1+.12f*sinf(t*7);s.tube(p,mix(p,m,.8f),r*.13f*w,r*.13f*w,purple,8);s.tube(mix(m,q,.2f),q,r*.13f*w,r*.13f*w,purple,8);continue;}
    s.tube(p,m,r*.085f,r*.085f,c[i%4],7);s.tube(m,q,r*.085f,r*.085f,c[(i+2)%4],7);}
}
void bubble(Press&s,Basis b,float w,int tex,int seed){
  float h=.92f;Ink e(PAPERW*.97f,EDGE);card(s,b,w,h,PAPERW,tex,INK);
  s.block(b.at(-w*.32f,-h*.5f-.1f,-.03f),b.x*.13f+b.y*.1f,b.y*.12f,b.z*.024f,e);
  s.ring(b.at(-w*.5f-.42f,0,-.02f),b.x,b.y,0,.34f,0,tau,.05f,seed%3==0?rose:seed%3==1?teal:yellow,24);
  s.ring(b.at(-w*.5f-.42f,.07f,.0f),b.x,b.y,0,.11f,0,tau,.03f,core,16);s.ring(b.at(-w*.5f-.42f,-.2f,.0f),b.x,b.y,0,.19f,0,pi,.03f,core,16);
  if(tex<0)for(int k=0;k<2;k++)s.box(b,V(-.12f*k-.1f,.14f-.28f*k,.015f),V(w*.72f-.5f*k,.1f,.02f),Ink(0xCFC4B2));
}

// ================= 1. MỞ ĐẦU =================
Look open(Press&s,const Sec&S,float t,float q){
  auto&p=S.p;float dim=ease(p[2]-.5f,p[2]+2,t),bone=ease(p[4]-.2f,p[4]+1.2f,q);
  s.box(V(0,-.12f,0),V(18,.24f,7),wood);for(int k=0;k<7;k++)s.box(V(0,.004f,-3+k*1.f),V(18,.01f,.03f),wood*.8f);
  g.quad(V(-16,-3,-3.6f),V(16,-3,-3.6f),V(16,10,-3.6f),V(-16,10,-3.6f),Ink(0x3F6C73));
  for(int k=0;k<20;k++)g.quad(V(-15.2f+1.6f*k,-3,-3.58f),V(-14.6f+1.6f*k,-3,-3.58f),V(-14.6f+1.6f*k,10,-3.58f),V(-15.2f+1.6f*k,10,-3.58f),Ink(0x47777D));
  put(s,Basis{V(3.7f,0,.1f)},1.72f,[&](Press&o){teaProp(o,Basis{},q);});
  if(p[2]-1<t)put(s,Basis{V(6.0f,0,-.9f)}.yaw(-.3f),1.1f,[&](Press&o){clockProp(o,Basis{},q);});
  const int tex[8]={T_C1,T_C2,T_C3,-1,-1,-1,-1,-1};const float w[8]={4.6f,5.5f,4.9f,3.6f,4.3f,3.2f,4.4f,3.4f};
  const V at[8]={{-2.2f,.72f,.5f},{-1.7f,1.78f,.25f},{-2.3f,2.84f,.0f},{-6.0f,.7f,-.7f},{-5.9f,1.8f,-1.0f},{.2f,.66f,-.9f},{-5.2f,3.8f,-1.2f},{-.7f,3.75f,-1.1f}};
  float away=ease(p[3]-.7f,p[3]+.4f,q);
  for(int i=0;i<8;i++){float when=i<3?.15f+i*1.55f:p[1]+.4f+1.3f*(i-3),u=land(when,q);if(q<when-.45f)continue;
    V a=mix(at[i]+V(-5,2.5f,3),at[i],u)+Y*hop(q-when,.12f)+V(-13*away*(1+.1f*i),0,0);
    bubble(s,Basis{a}.roll(.05f*signedf(i+4)+.5f*(1-u)+.012f*sinf(q*2+i)).yaw(.06f*signedf(i+9)),w[i],tex[i],i);}
  if(t>p[3]-.6f){float u=land(p[3]+.4f,q),out=ease(p[4]-.4f,p[4]+.5f,q);
    Basis b=Basis{V(-1.95f-12*out,2.35f+6*(1-u),.6f)}.roll(-.03f+.01f*sinf(q*1.5f));card(s,b,6.2f,3.34f,PAPERW,T_QUOTE,INK,1,0,.07f);
    s.box(b,V(0,1.67f,.02f),V(6.2f,.12f,.08f),red);}
  if(bone>0){                                    // khúc xương giấy hạ xuống, mặt cắt lộ tủy
    V c(-2.2f,1.9f+7*(1-bone),.6f);Basis b=Basis{c}.roll(pi/2-.12f);float y=2.3f;
    s.tube(b.at(0,-y),b.at(0,0),.62f,.55f,cream,24,false,false);
    s.patch(16,1,cream,[&](float u,float v){V d=xz(pi*(1.0f+u));return b.at(d*.6f+Y*(y*v));});
    for(int j:{-1,1})for(int k:{-1,1})s.ball(b.at(k*.42f,j*(y+.2f),0),V(.62f),cream,20,14);
    s.tube(b.at(0,.0f),b.at(0,y-.1f),.42f,.42f,red*.9f,20);
    for(int k=0;k<18;k++){V d=xz(pi*randf(k+3));s.ball(b.at(d*.42f+Y*(.15f+(y-.4f)*randf(k+40))),V(.12f+.05f*randf(k)),k%5==0?white:k%5==1?yellow:k%5==2?rose:red,10,8);}
  }
  Cam c=go({V(.2f,1.9f,0),V(-.8f,1.1f,13),13.6f},{V(.5f,2.0f,0),V(.2f,1.0f,13),12.8f},ease(0,p[3],t));
  c=go(c,{V(-1.1f,1.9f,.4f),V(.6f,.8f,12),2.0f},ease(p[4]+2.5f,S.dur-.2f,t));
  Look l{c.aim,c.aim+c.off,c.span};l.key=mix(V(1.05f,.9f,.72f),V(.86f,.66f,.44f),dim*(1-bone));l.fill=mix(V(.42f,.44f,.47f),V(.2f,.23f,.31f),dim*(1-.7f*bone));l.sun=V(-.55f,.8f,.9f);l.sky=rgb(0x3F6C73);return l;
}

// ================= 2. BA NHÓM BỆNH + BẢN ĐỒ =================
void cells(Press&s,V c,float r,int n,int seed,float q,float bad){
  for(int k=0;k<n;k++){float a=k*2.399f,d=r*sqrtf((k+.5f)/n);V p=c+V(d*cosf(a),d*sinf(a)*.85f,.1f*randf(k+seed)+.05f*sinf(q*2+k));
    if(randf(k*7+seed)<bad)blastCell(s,Basis{p}.roll(.1f*sinf(q*2+k)),V(.25f),k,.8f*(1-.95f*bell((fract(q/3.1f+randf(k))-.86f)*24)),V(sinf(q+k)*.6f,0,0));
    else if(k%4==1)whiteCell(s,Basis{p},.24f,k);else if(k%4==3)platelet(s,Basis{p}.pitch(1),.17f,k);else redCell(s,Basis{p}.pitch(1.05f).yaw(q*.4f+k),.25f,k);}
}
Look groups(Press&s,const Sec&S,float t,float q){
  auto&p=S.p;const Ink bg[3]={Ink(0xD98C7C),Ink(0x79AAA3),Ink(0x8A6F9E)};
  g.quad(V(-30,-12,-1.6f),V(60,-12,-1.6f),V(60,12,-1.6f),V(-30,12,-1.6f),Ink(0xE9D9BE));
  for(int k=0;k<56;k++)g.quad(V(-29+1.6f*k,-12,-1.58f),V(-28.5f+1.6f*k,-12,-1.58f),V(-28.5f+1.6f*k,12,-1.58f),V(-29+1.6f*k,12,-1.58f),Ink(0xE2CFB0));
  for(int i=0;i<3;i++){                          // ba hộp giấy
    V c((i-1)*4.5f,.55f,0);float on=land(p[1+i]+.3f,q);
    s.quad(c+V(-2,-2,-1.2f),c+V(2,-2,-1.2f),c+V(2,2,-1.2f),c+V(-2,2,-1.2f),bg[i]);
    for(int j:{-1,1}){s.box(c+V(j*2.f,0,-.5f),V(.14f,4.1f,1.4f),cream);s.box(c+V(0,j*2.f,-.5f),V(4.1f,.14f,1.4f),cream);s.box(c+V(j*2.f,0,.22f),V(.2f,4.2f,.03f),core);s.box(c+V(0,j*2.f,.22f),V(4.2f,.2f,.03f),core);}
    if(i==0){for(int k=0;k<3;k++)s.ring(c+V(0,0,-1.0f+.3f*k),X,Y,1.62f-.12f*k,1.95f,0,tau,.1f,k==0?tan_:k==1?rose*1.1f:cream,40);cells(s,c+V(0,0,-.15f),1.2f,15,3,q,.12f+.38f*on);}
    if(i==1){                                    // hạch và mạch bạch huyết
      for(int k=0;k<4;k++){float a=.5f+k*pi/2;s.sweep(20,8,leaf*.9f,[&](float u){return c+V(cosf(a)*(.7f+1.3f*u)+.16f*sinf(u*6+k),sinf(a)*(.6f+1.4f*u),-.6f);},[&](float u){return V(.12f+.025f*sinf(u*22-q*3));});}
      s.cushion(Basis{c+V(0,0,-.45f)}.pitch(pi/2),V(2.5f,.8f,2.0f),.38f,leaf,5);
      s.ring(c+V(0,0,-.03f),X*1.2f,Y,0,.8f,0,tau,.04f,cream,40);cells(s,c+V(0,0,.12f),.72f,8,20,q,.1f+.5f*on);
      for(int k=0;k<4;k++){float a=.5f+k*pi/2+.35f;s.oval(c+V(cosf(a)*1.6f,sinf(a)*1.45f,-.55f),X*.27f,Y*.2f,Z*.17f,leaf*1.1f,14,10);}}
    if(i==2)for(int k=0;k<7;k++){                // tương bào và kháng thể hình chữ Y
      float a=k*2.399f,d=1.35f*sqrtf((k+.4f)/7);V o=c+V(d*cosf(a),d*sinf(a),-.35f);bool bad=k%2==0;float r=.36f+.09f*bad*on;
      gores(s,Basis{o}.roll(a+.1f*sinf(q*2+k)),11,bad?purple:Ink(0x9FC1D6),[&](V v){return V(v.x*1.2f,v.y*.92f,v.z)*r;},k,.4f,.05f);s.ball(o+V(.13f,.06f,r*.82f),V(.16f,.16f,.08f),bad?purple*.6f:navy,12,8);
      for(int j=0;j<2;j++){float w=a+1.2f+j*2.6f+q*.25f;Basis y=Basis{o+V(.68f*cosf(w),.62f*sinf(w),.12f)}.roll(w);if(abs(y.p.x-c.x)>1.75f||abs(y.p.y-c.y)>1.75f)continue;
        s.rod(y.at(0,-.14f),y.p,.03f,yellow,6);for(int e:{-1,1})s.rod(y.p,y.at(e*.11f,.13f),.03f,yellow,6);}}
    float h=hop(q-p[1+i]-.3f,.1f);card(s,Basis{c+V(0,-2.95f+h,.25f)}.roll(.02f*(i-1)),3.7f,1.36f,PAPERW,T_G1+i,INK,1);
    if(q<p[1+i]-.2f)s.box(c+V(0,-2.95f,.32f),V(3.9f,1.5f,.05f),kraft);else if(q<p[1+i]+.6f){float u=ease(p[1+i]-.2f,p[1+i]+.6f,q);s.box(Basis{c+V(0,-2.95f-5*u,.4f)}.roll(u*.7f),O,V(3.9f,1.5f,.05f),kraft);}
  }
  {                                              // bản đồ và ba cột
    float k=.5f;Basis m{V(20.6f,.35f,-1.0f)};auto P=[&](bando::P a,float z){return m.at(a.x*k,a.y*k,z);};
    g.box(m,V(1.0f,-.1f,-.35f),V(8.2f,8.6f,.1f),Ink(0xA9CBD3));
    for(auto&a:bando::tri)s.tri(P(a[0],.16f),P(a[1],.16f),P(a[2],.16f),red);
    for(auto&a:bando::edge)s.quad(P(a[0],.16f),P(a[1],.16f),P(a[1],-.1f),P(a[0],-.1f),core);
    for(int i=0;i<int(sizeof(bando::isle)/sizeof(bando::P));i++)s.ball(P(bando::isle[i],.0f),V(.06f,.06f,.05f),red,10,8);
    card(s,Basis{m.at(1.85f+.3f,.95f,.05f)},1.75f,.3f,rgb(0xA9CBD3),T_HS,INK,1,0,.01f);card(s,Basis{m.at(2.6f,-2.05f,.05f)},1.85f,.32f,rgb(0xA9CBD3),T_TS,INK,1,0,.01f);
    const float val[3]={3.754f,3.284f,.725f};const Ink ink[3]={red,teal,purple};
    s.box(V(28.6f,-3.05f,0),V(7.4f,.14f,1.6f),wood);
    for(int i=0;i<3;i++){float at=i==0?p[6]+3:p[7]+(i==1?.3f:4.f),h=1.12f*val[i]*ease(at,at+1.4f,q);V b(26.3f+2.3f*i,-2.98f,0);
      int n=int(ceilf(h/.14f));for(int j=0;j<n;j++){float y=j*.14f,e=min(.128f,h-y);if(e>.01f)s.box(Basis{b+V(.02f*signedf(j+i*50),y+e*.5f,0)}.yaw(.05f*signedf(j*3+i)),O,V(1.35f,e,.9f),ink[i]*(1+.07f*signedf(j+i*9)));}
      if(h>.05f)card(s,Basis{b+V(0,h+.42f,.3f)}.roll(.03f*signedf(i)),1.75f,.68f,PAPERW,T_V1+i,INK);
      card(s,Basis{b+V(0,-.5f,.85f)},1.9f,.5f,PAPERW,T_L1+i,INK);}
  }
  Cam c{V(0,-.25f,0),V(-.9f,.8f,14),15.2f};
  for(int i=0;i<3;i++)c=go(c,{V((i-1)*4.1f,-.7f,0),V((i-1)*.8f,.7f,14),14.2f},ease(p[1+i]-.6f,p[1+i]+.9f,t));
  c=go(c,{V(0,-.25f,0),V(.9f,.8f,14),14.8f},ease(p[4]-.6f,p[4]+1,t));
  c=go(c,{V(21.4f,.1f,0),V(-.8f,.7f,14),14.6f},ease(p[5]-.6f,p[5]+1.4f,t));c=go(c,{V(25.0f,.0f,0),V(.6f,.7f,14),16.f},ease(p[6]-.4f,p[6]+2.2f,t));
  Look l{c.aim,c.aim+c.off,c.span};l.reach=19;return l;
}

// ================= 3. NHÀ MÁY MÁU =================
Look plant(Press&s,const Sec&S,float t,float q){
  using namespace nhamay;auto&p=S.p;
  float A=p[9],B=p[11],slow=ease(p[10],p[11]+4,q),run=q<p[10]?q*.8f:p[10]*.8f+(min(q,p[11]+4)-p[10])*.8f*.5f*(2-step(p[10],p[11]+4,q)),sleepy=ease(p[12],p[13],q);
  factory(s,run);
  int k0=int(floorf((run-PATH)/SPACE)),k1=int(ceilf(run/SPACE));
  for(int k=k0;k<=k1;k++){float d=run-k*SPACE;if(d<0||d>PATH)continue;
    float born=k*SPACE/.8f,bad=.75f*ease(A-4,B-2,born);bool sick=randf(k+400)<bad;if(!sick&&born>A&&randf(k+900)<.4f)continue;
    int m=((k%5)+5)%5,kind=m==0||m==2||m==3?0:m==1?1:2;V c=pathAt(d);float grow=ease(0,.45f,d)*(d>PATH-.5f?ease(PATH,PATH-.5f,d):1),roll=sinf(q*5+k)*.09f*(1-slow);
    if(sick){float r=.32f*grow;blastCell(s,Basis{c+Y*r}.roll(roll),V(r),k+50,.75f*(1-.8f*sleepy),V(.3f,0,0));continue;}
    if(d<GATE){float r=.28f*grow;gores(s,Basis{c+Y*r}.roll(-d/.6f),10,trainee,[&](V v){return v*r;},k,.4f,.05f);continue;}
    float pop=1-.45f*bell((d-GATE)/.22f)+.12f*bell((d-GATE-.5f)/.2f),u=q-p[3+kind],h=u>0&&u<3.2f?abs(sinf(pi*u/.65f))*.42f:0;c.y+=h;
    if(kind==0)redCell(s,Basis{c+Y*.33f}.pitch(1.02f).yaw(roll*2).roll(roll),.37f*pop*grow,k);else if(kind==1)whiteCell(s,Basis{c+Y*.36f}.roll(roll),.37f*pop*grow,k);else platelet(s,Basis{c+Y*.22f}.pitch(1).yaw(q*.6f+k),.25f*pop*grow,k);}
  int parent=0;
  for(int i=0;i<22;i++){float when=i?A+(B+6-A)*log2f(i+1.f)/log2f(23.f):p[7];if(q<when-.4f)continue;
    float e=i?ease(when-.35f,when+.35f,q):ease(p[7],p[7]+1.5f,q),r=i?.37f:.42f;parent=parentOf(i);
    V at=i?mix(standAt(parent),standAt(i),e)+Y*(.35f*sinf(pi*e)):standAt(0);float br=.025f*sinf(q*2.6f+i*1.3f)*(1-sleepy);V z=V(r*(1-br),r*(1+br),r)*(.4f+.6f*e);
    float blink=1-.95f*bell((fract(q/3.7f+randf(i+2))-.86f)*24),gx=.7f*sinf(q*.9f+i*2);
    blastCell(s,Basis{at+Y*(z.y-.36f)}.yaw(.35f*gx).roll(.05f*sinf(q*1.7f+i)*(1-sleepy)),z,i,(i?.8f:1.f)*blink*(1-.8f*sleepy),V(gx,0,0));}
  bone(g);
  Cam c{V(0,-.3f,0),V(-1.2f,1.7f,14),13.8f};
  c=go(c,{V(-2.7f,.5f,0),V(-1.3f,1.6f,14),6.6f},ease(p[1]-.6f,p[1]+1.6f,t));c=go(c,{V(.3f,.55f,0),V(-.3f,1.6f,14),6.2f},ease(p[2],p[2]+4,t));
  c=go(c,{V(2.7f,.45f,0),V(.8f,1.5f,14),6.f},ease(p[3]-.8f,p[3]+.8f,t));c=go(c,{V(0,-.3f,0),V(1.2f,1.7f,14),13.6f},ease(p[6]-.5f,p[6]+4,t));
  c=go(c,{standAt(0)+V(.35f,.0f,0),V(-.7f,1.0f,14),4.2f},ease(p[7]-.5f,p[7]+1.8f,t));c=go(c,{V(-1.4f,.75f,0),V(.5f,1.5f,14),6.6f},ease(p[9]-.4f,p[9]+2,t));
  c=go(c,{V(0,-.3f,0),V(-1.f,1.7f,14),13.6f},ease(p[9]+3.5f,p[10]+2,t));c=go(c,{V(0,-.3f,0),V(1.f,1.5f,14),12.8f},ease(p[11],p[14],t));
  Look l{c.aim,c.aim+c.off,c.span};l.sun=V(-.55f,.85f,.95f);l.sky=rgb(0x79AAA3);float w=ease(p[12]-1,p[12]+2,t);l.key=mix(V(1.02f,.9f,.76f),V(1.15f,.93f,.68f),w);l.fill=V(.37f,.42f,.48f);return l;
}

// ================= 4. TÒA ÁN BẰNG CHỨNG =================
void icon(Press&s,Basis b,int i,float q){
  auto R=[&](V c,float r0,float r1,float a0,float a1,float d,Ink k,int n=24){s.ring(b.at(c),b.x,b.y,r0,r1,a0,a1,d,k,n);};
  if(i==0){R(V(0,0,.1f),0,.56f,0,tau,.08f,yellow,40);for(int k=0;k<3;k++){float a=pi/2+k*tau/3+.12f*sinf(q*1.2f);R(V(0,0,.15f),.16f,.47f,a-.5f,a+.5f,.04f,dark);}R(V(0,0,.15f),0,.1f,0,tau,.04f,dark);}
  if(i==1){Basis d=b.shift(V(0,-.5f,.3f));s.tube(d.at(0,0),d.at(0,1.0f),.4f,.4f,navy,24);for(float y:{.02f,.34f,.66f,.98f})s.tor(d.at(0,y),d.x,d.z,.41f,.03f,yellow,28,6);R(V(0,.0f,.71f),0,.2f,0,tau,.03f,core);s.oval(b.at(0,-.03f,.74f),b.x*.08f,b.y*.1f,b.z*.03f,red,12,8);}
  if(i==2)helix(s,b.shift(V(0,0,.35f)).roll(.5f),1.25f,.24f,q*1.1f,11,5,5.2f);
  if(i==3){s.cushion(b.shift(V(-.12f,.12f,.2f)),V(.62f,.85f,.24f),.09f,pale,3);s.cushion(b.shift(V(-.12f,-.02f,.26f)),V(.5f,.5f,.2f),.08f,teal,3);s.sweep(24,6,core,[&](float u){return bez(b.at(-.12f,-.3f,.22f),b.at(-.1f,-.75f,.25f),b.at(.55f,-.7f,.25f),b.at(.45f,.15f+.04f*sinf(q*2),.25f),u);},[](float){return V(.03f);});s.ball(b.at(.45f,.2f+.04f*sinf(q*2),.25f),V(.07f),red,10,8);}
  if(i==4){Basis d=b.shift(V(-.5f,-.15f,.22f)).roll(.32f);s.tube(d.p,d.at(.32f,0),.095f,.095f,tan_,14);s.tube(d.at(.32f,0),d.at(1.0f,0),.095f,.095f,core,14);s.tube(d.at(1.0f,0),d.at(1.06f,0),.095f,.08f,red*1.2f,14);
    for(int k=0;k<4;k++){float u=fract(q*.35f+k*.25f);V o=d.at(1.05f,.08f);s.ball(o+b.y*(.6f*u)+b.x*(.09f*sinf(u*7+k)),V(.1f*sinf(pi*u)),Ink(0xC9C6C0),8,6);}}
  if(i==5){s.box(b,V(0,.02f,.12f),V(.95f,1.05f,.05f),navy*.7f);s.box(b,V(0,.36f,.16f),V(.07f,.5f,.03f),pale);for(int k=0;k<4;k++)for(int j:{-1,1})s.sweep(10,5,pale,[&](float u){float a=pi*.5f-j*u*2.3f;return b.at(.36f*cosf(a)*(1-.1f*k),.3f-.19f*k+.09f*sinf(a),.17f);},[](float){return V(.022f);});}
  if(i==6){R(V(-.08f,.0f,.2f),0,.46f,0,tau,.16f,navy,36);R(V(-.08f,.0f,.24f),0,.38f,0,tau,.1f,dark,36);s.box(b.roll(.5f),V(.66f,.06f,.2f),V(.5f,.11f,.09f),wood);}
  if(i==7){s.cushion(b.shift(V(-.05f,-.17f,.22f)),V(.5f,.68f,.34f),.12f,leaf,3);s.tube(b.at(-.05f,.16f,.22f),b.at(-.05f,.34f,.22f),.09f,.09f,core,12);s.box(b,V(-.12f,.4f,.22f),V(.42f,.15f,.17f),red);for(int k=0;k<6;k++){float u=fract(q*.6f+k/6.f);s.ball(b.at(-.35f-.35f*u,.42f+.22f*(k%3-1)*u,.22f),V(.045f*sinf(pi*u)),water,8,6);}}
  if(i==8)put(s,b.shift(V(0,-.52f,.3f)),.6f,[&](Press&o){clockProp(o,Basis{},q);});
  if(i==9)put(s,b.shift(V(0,-.55f,.3f)),.5f,[&](Press&o){teaProp(o,Basis{},q);});
  if(i==10)put(s,b.shift(V(-.0f,-.55f,.3f)),.46f,[&](Press&o){showerProp(o,Basis{},q);});
}
Look court(Press&s,const Sec&S,float t,float q){
  auto&p=S.p;const V L(-4.05f,0,0),R(4.05f,0,0);
  g.quad(V(-20,-12,-1),V(20,-12,-1),V(20,12,-1),V(-20,12,-1),Ink(0x6D4B3A));for(int k=0;k<26;k++)g.box(V(-19.5f+1.55f*k,0,-.95f),V(.08f,24,.08f),Ink(0x573A2D));
  s.box(L+V(0,-.1f,-.45f),V(7.6f,8.0f,.12f),cream);s.box(R+V(0,2.0f,-.45f),V(7.6f,3.85f,.12f),cream);s.box(R+V(0,-2.17f,-.45f),V(7.6f,3.85f,.12f),cream*.96f);
  s.box(L+V(0,-.1f,-.5f),V(7.85f,8.25f,.12f),yellow*.9f);s.box(R+V(0,-.1f,-.5f),V(7.85f,8.25f,.12f),yellow*.9f);
  card(s,Basis{L+V(0,3.42f,-.3f)},5.9f,.7f,rgb(0xC8423B),T_COT1,V(1,.98f,.93f));card(s,Basis{R+V(0,3.35f,-.3f)},5.9f,.74f,rgb(0xD99A4E),T_COT2,V(1,.98f,.93f));card(s,Basis{R+V(0,-.72f,-.3f)},5.9f,.74f,rgb(0x2F5663),T_COT3,V(1,.98f,.93f));
  const V at[11]={L+V(-2.4f,1.42f,0),L+V(0,1.42f,0),L+V(2.4f,1.42f,0),L+V(-1.25f,-1.95f,0),L+V(1.25f,-1.95f,0),R+V(-2.4f,1.5f,0),R+V(0,1.5f,0),R+V(2.4f,1.5f,0),R+V(-2.4f,-2.6f,0),R+V(0,-2.6f,0),R+V(2.4f,-2.6f,0)};
  for(int i=0;i<11;i++){
    float when=i<5?p[2+i]+.5f:i<8?p[7]+3.8f+3.2f*(i-5):p[8]+.5f+.9f*(i-8);if(q<when-.45f)continue;
    float u=land(when,q),k=i<5?1.f:.78f;V c=mix(at[i]+V(i<5?-9:9,1,3),at[i],u);Basis b=Basis{c+V(0,0,-.25f)}.roll(.03f*signedf(i+3)+.6f*(1-u));
    s.box(b,V(0,0,-.03f),V(2.2f*k,3.0f*k,.05f),Ink(PAPERW,EDGE));s.box(b,V(0,.42f*k,.01f),V(2.0f*k,1.85f*k,.03f),i<5?Ink(0xF0C9B8):i<8?Ink(0xEBD3A3):Ink(0xAFC9CC));
    icon(s,Basis{b.at(0,.42f*k,.03f),b.x*k,b.y*k,b.z*k},i,q);card(s,b.shift(V(0,-.9f*k,.03f)),2.1f*k,.74f*k,PAPERW,T_N1+i,INK,1,0,.01f);
    float hit=i<5?when+2.2f:i<8?when+1.6f:p[8]+5.2f+.5f*(i-8),v=ease(hit-.28f,hit,q);if(q>hit-.28f){  // thẻ dấu mộc dán xuống
      Basis z=b.shift(V(.12f,-1.6f*k,.12f+3*(1-v))).roll(.09f);int x=i<5?0:i<8?1:2;card(s,z,(x==2?2.15f:1.9f)*k,.46f*k,PAPERW,T_ST1+x,x==0?RED:x==1?OCHRE:RGBN,1,1,.03f);}
  }
  {                                              // cân công lý ở giữa, nghiêng theo lập luận
    float a=.16f*sinf(q*1.3f)*expf(-.0f)+.12f*window(p[1],p[1]+1,p[7]-1,p[7],q)-.12f*window(p[8],p[8]+1,p[9],p[9]+1,q);V c(0,-.2f,.3f);
    s.box(c+V(0,-3.3f,0),V(1.3f,.25f,.7f),wood);s.rod(c+V(0,-3.2f,0),c+V(0,1.0f,0),.07f,yellow,10);s.ball(c+V(0,1.05f,0),V(.15f),yellow,14,10);
    Basis m=Basis{c+V(0,.85f,.05f)}.roll(a);s.box(m,O,V(1.35f,.08f,.08f),yellow);for(int j:{-1,1}){V h=m.at(j*.62f,0),d=h-Y*.95f;for(int e:{-1,1})s.rod(h,d+X*(e*.3f),.012f,yellow,5);s.lathe(Basis{d},yellow,{{0,.06f},{.0f,.2f},{.06f,.32f},{.07f,.3f},{.02f,.0f}},20);}
  }
  Cam c{V(0,0,0),V(-1.f,.6f,15),17.2f};
  c=go(c,{L+V(0,.0f,0),V(-.8f,.5f,15),14.6f},ease(p[1]-.5f,p[1]+1.5f,t));c=go(c,{L+V(0,1.0f,0),V(.6f,.5f,15),11.2f},ease(p[2]-.4f,p[2]+1.2f,t));
  c=go(c,{L+V(0,-.9f,0),V(-.5f,.5f,15),12.6f},ease(p[5]-.7f,p[5]+.8f,t));c=go(c,{R+V(0,1.5f,0),V(.6f,.5f,15),10.2f},ease(p[7]-.7f,p[7]+1.2f,t));
  c=go(c,{R+V(0,-1.6f,0),V(-.6f,.5f,15),10.2f},ease(p[8]-.7f,p[8]+1,t));c=go(c,{V(0,0,0),V(.8f,.6f,15),16.8f},ease(p[10]-1,p[10]+1.5f,t));
  Look l{c.aim,c.aim+c.off,c.span};l.reach=18;l.sun=V(-.45f,.6f,1);l.key=V(1.05f,.88f,.7f);l.fill=V(.38f,.38f,.42f);l.sky=rgb(0x6D4B3A);return l;
}

// ================= 5. KHÔNG AI CÓ LỖI =================
Look blame(Press&s,const Sec&S,float t,float q){
  auto&p=S.p;
  if(t<p[4]-.4f){                                // trong nhân tế bào: một bậc thang gen đổi màu
    g.quad(V(-20,-12,-5),V(20,-12,-5),V(20,12,-5),V(-20,12,-5),Ink(0x2F5663));
    for(int k=0;k<40;k++)g.ring(V(-10+20*randf(k),-6+12*randf(k+50),-4.6f+randf(k+9)),X,Y,.3f+.6f*randf(k+20),.36f+.62f*randf(k+20),0,tau,.05f,Ink(0x3B6876),30);
    for(int k=0;k<3;k++)g.patch(100,1,k%2?Ink(0xD98C7C):Ink(0xF0A98C),[&](float u,float v){float a=u*tau;V d=xy(a);return V(signpow(d.x,.8f)*(8.2f-.4f*k+v*8+.12f*sinf(9*a+k)),signpow(d.y,.8f)*(4.6f-.25f*k+v*8+.1f*sinf(7*a)),1.3f-.7f*k);});
    int odd=q>p[2]+3?9:-1;helix(s,Basis{V(.0f,0,0)}.roll(-pi/2+.14f),12.5f,1.05f,mix(.5f+q*.22f,5.74f+.16f*sinf(q*.7f),ease(p[2],p[2]+4,q)),20,odd,.62f);
    for(int k=0;k<9;k++)s.ball(V(-6+12.f*randf(k+7),-2.7f+5.4f*randf(k+77),-1.6f)+V(.1f*sinf(q+k),.1f*cosf(q*.8f+k),0),V(.16f+.12f*randf(k)),k%3?rose:yellow,12,8);
    Cam c=go({V(0,0,0),V(-.8f,.6f,14),14.f},{V(-.15f,0,0),V(.8f,.5f,14),6.8f},ease(p[2]+1,p[3]+2,t));
    Look l{c.aim,c.aim+c.off,c.span};l.sky=rgb(0x2F5663);l.fill=V(.36f,.42f,.5f);return l;
  }
  // hành lang bệnh viện: không có người, chỉ có đồ để lại trên ghế
  g.quad(V(-3.2f,0,8),V(3.2f,0,8),V(3.2f,0,-16),V(-3.2f,0,-16),Ink(0xC9D6CF,FLOOR));
  s.box(V(3.3f,2,-4),V(.2f,4.2f,24),Ink(0xE9DDC6));s.box(V(3.19f,.55f,-4),V(.04f,1.1f,24),teal);s.box(V(3.17f,1.12f,-4),V(.06f,.07f,24),core);
  g.box(V(0,4.15f,-4),V(6.8f,.2f,24),Ink(0xF1E9DA));g.quad(V(-3.2f,0,-15.9f),V(3.2f,0,-15.9f),V(3.2f,4.2f,-15.9f),V(-3.2f,4.2f,-15.9f),Ink(0xE3D3B8));
  for(int k=0;k<5;k++){float z=5.5f-4.4f*k;     // tường trái có cửa sổ để nắng vào
    s.box(V(-3.3f,.5f,z-2.2f),V(.2f,1.0f,4.4f),teal);s.box(V(-3.3f,3.75f,z-2.2f),V(.2f,.9f,4.4f),Ink(0xE9DDC6));s.box(V(-3.3f,2.15f,z),V(.2f,2.4f,1.3f),Ink(0xE9DDC6));
    s.box(V(-3.28f,2.15f,z-2.2f),V(.1f,2.3f,.09f),core);s.box(V(-3.28f,2.2f,z-2.2f),V(.1f,.09f,3.1f),core);s.box(V(-3.16f,1.03f,z-2.2f),V(.36f,.07f,3.3f),core);
    g.quad(V(-3.6f,.8f,z-4),V(-3.6f,.8f,z),V(-3.6f,3.6f,z),V(-3.6f,3.6f,z-4),Ink(0xFFF1CF,GLOW));
    g.box(V(0,4.03f,z-2),V(1.5f,.05f,.5f),Ink(0xFFF6E0,GLOW));}
  s.box(V(3.16f,1.55f,-6.6f),V(.1f,3.1f,1.7f),wood);s.box(V(3.1f,2.2f,-6.6f),V(.05f,.7f,.6f),pale);s.ball(V(3.05f,1.4f,-6.0f),V(.07f),yellow,10,8);
  for(int k=0;k<4;k++){V c(2.55f,0,1.2f-1.15f*k);Ink a=k%2?navy:teal;     // hàng ghế, quay mặt về cửa sổ
    s.box(c+V(0,.62f,0),V(.85f,.09f,.95f),a);s.box(c+V(.42f,1.12f,0),V(.09f,.85f,.95f),a);for(int i:{-1,1})for(int j:{-1,1})s.rod(c+V(i*.36f,0,j*.4f),c+V(i*.36f,.6f,j*.4f),.03f,core*.8f,6);}
  {V c(2.5f,.67f,1.2f);s.patch(12,10,rose,[&](float u,float v){return c+V(mix(.4f,-.42f,sat(v*1.7f-.35f)),v<.35f?1.0f-1.9f*v:.32f-.24f*sat(v*1.7f-.5f)+.03f*sinf(u*9),(u-.5f)*.8f*(1-.1f*sinf(v*5)));}); // áo khoác
   s.cushion(Basis{V(2.45f,.98f,-1.1f)}.yaw(.2f),V(.34f,.55f,.72f),.12f,tan_,3);s.sweep(16,6,wood,[&](float u){return V(2.45f,1.22f,-1.1f)+V(0,.32f*sinf(pi*u),.24f*cosf(pi*u));},[](float){return V(.028f);});}
  float buzz=ease(p[4]+8,p[4]+8.6f,q)*ease(p[5]+2,p[5],q);
  {Basis b=Basis{V(2.42f,.7f,.05f)}.yaw(.4f);s.box(b,V(0,.02f,0),V(.3f,.05f,.56f),dark);s.box(b,V(0,.05f,0),V(.26f,.012f,.5f),Ink(mix(rgb(0x47605f),rgb(0xEAF8F4),buzz),buzz>.1f?int(GLOW):int(PAPER)));
   for(int k=0;k<3;k++){float u=ease(p[4]+8.3f+1.2f*k,p[4]+8.8f+1.2f*k,q)*ease(p[5]+3,p[5]+1.2f,q);if(u<.03f)continue;Basis z=Basis{V(1.95f-.16f*k,1.22f+.44f*k,.2f-.1f*k)}.yaw(-.4f).roll(.05f*sinf(q*2+k));Basis y{z.p,z.x*(.72f*u),z.y*(.72f*u),z.z};
     s.box(y,O,V(1.5f,.42f,.04f),core);s.block(y.at(.3f,-.26f),y.x*.07f+y.y*.05f,y.y*.07f,y.z*.018f,core);for(int j=0;j<2;j++)s.box(y,V(-.1f*j,.08f-.17f*j,.03f),V(1.1f-.3f*j,.06f,.015f),Ink(0xCFC4B2));}}
  {V c(-2.75f,1.07f,-1.3f);s.lathe(Basis{c},red,{{0,.15f},{.26f,.2f},{.27f,.17f},{.2f,.0f}},18);for(int k=0;k<9;k++){float a=k*2.4f;s.patch(8,2,leaf*(1+.15f*signedf(k)),[&](float u,float v){V d=xz(a);return c+V(0,.22f,0)+d*(.42f*u*u+.04f)+Y*(.62f*u*(1-.35f*u)+.02f*sinf(q*1.4f+k)*u)+cross(Y,d)*((v-.5f)*.17f*sinf(pi*(.05f+.93f*u)));});}}
  float dawn=ease(p[5]-1,p[6]+2,t);
  Cam c=go({V(.3f,1.55f,-3.f),V(-1.3f,.45f,10.5f),8.6f},{V(1.25f,1.25f,-1.2f),V(-3.4f,.75f,8.2f),7.0f},ease(p[4],p[5],t));c=go(c,{V(.4f,1.6f,-3.f),V(-1.6f,.4f,10.f),8.2f},ease(p[6]-1,S.dur,t));
  Look l{c.aim,c.aim+c.off,c.span};l.sun=V(-1,.62f,.28f);l.reach=20;l.key=mix(V(.95f,.8f,.66f),V(1.25f,.98f,.68f),dawn);l.fill=mix(V(.4f,.45f,.53f),V(.5f,.48f,.46f),dawn);l.aperture=9;return l;
}

// ================= 6. KHÔNG LÂY =================
void hug(Press&s,V c,float q){                    // hai chiếc gối ôm quàng chung một chiếc khăn
  for(int j:{-1,1}){Basis b=Basis{c+V(j*.68f,.15f,.4f)}.roll(j*(.13f+.03f*sinf(q*1.6f)));s.cushion(b,V(1.45f,2.5f,.62f),.26f,j<0?rose:teal,4);for(int e=0;e<3;e++)s.box(b,V(0,-.95f+.16f*e,.31f),V(1.2f,.05f,.03f),core);}
  auto wrap=[&](float u,float v){float x=mix(-1.5f,1.5f,u);return c+V(x,.42f-.16f*sinf(pi*u)+(v-.5f)*.46f+.03f*sinf(x*4),.76f+.13f*sinf(pi*fract(u*2))-.45f*sq(sq(x/1.5f)));};
  for(int k=0;k<12;k++)s.patch(3,2,k%2?yellow:red,[&](float u,float v){return wrap((k+u)/12,v);});
  for(int k=0;k<5;k++)s.patch(3,3,k%2?yellow:red,[&](float u,float v){return c+V(.0f+.42f*(v-.5f)+.05f*sinf(k+u+q),.12f-.24f*(k+u),.86f-.03f*k);});
  heart(s,Basis{c+V(0,.5f,.98f+.05f*sinf(q*4.4f))},.25f*(1+.08f*sinf(q*4.4f)),.08f,red);
}
Look touch(Press&s,const Sec&S,float t,float q){
  auto&p=S.p;const float X0[4]={-7.2f,-2.4f,2.4f,7.2f};float each=(p[4]-p[3])/4;
  g.quad(V(-26,-16,0),V(26,-16,0),V(26,18,0),V(-26,18,0),Ink(0xEBDCC2,TABLE));
  for(int i=0;i<4;i++){float hit=p[3]+each*i+1.6f,u=q-hit;V c(X0[i],1.05f,hop(u,.13f));
    if(i==0)meal(s,c,q);else if(i==1)hug(s,c,q);else if(i==2)bed(s,c,q);else bag(s,c,q,ease(-1,-.3f,u));
    V m(X0[i],-2.1f,.05f);disc(s,Basis{m},1.02f,.04f,core,52);disc(s,Basis{m+Z*.03f},.95f,.03f,Ink(PAPERW,EDGE),52);
    if(u>=0){disc(s,Basis{m+Z*.045f},.95f,.01f,sheet(Basis{m+Z*.05f}.roll(.1f),1.72f,1.72f,PAPERW,T_KL,GREEN,1,1),52);}
    float a=ease(-.55f,-.03f,u);if(u>-.55f&&u<.8f){float o=u<0?1-a*a:ease(.13f,.75f,u);Basis b=up(m+V(1.7f*o,-1.1f*o,.08f+3.4f*o)).roll(-.5f*o).pitch(.35f*o);
      s.lathe(b,kraft,{{0,0},{0,.93f},{.3f,.93f},{.34f,.86f},{.36f,.3f}},44);s.lathe(b.shift(V(0,.34f,0)),teal*.8f,{{0,.34f},{.18f,.17f},{.55f,.15f},{.85f,.31f},{1.13f,.14f},{1.16f,0}},26);}}
  Cam c{V(0,.2f,0),V(-.9f,-7,14),21.5f};
  for(int i=0;i<4;i++)c=go(c,{V(X0[i],-.5f,0),V(-.6f,-6.2f,12.5f),11.6f},ease(p[3]+each*i-.5f,p[3]+each*i+.7f,t));
  c=go(c,{V(0,.2f,0),V(.8f,-7,14),21.f},ease(p[4]-.5f,p[4]+1.5f,t));c=go(c,{V(X0[0]+1.2f,.4f,0),V(-.6f,-6,12.5f),8.6f},ease(p[5]-.5f,p[5]+3,t));
  Look l{c.aim,c.aim+c.off,c.span};l.sun=V(-.55f,.5f,1);l.reach=max(15.f,c.span*1.35f);l.key=V(1.06f,.92f,.75f);l.window=1;return l;
}

// ================= 7. KHI NÀO ĐI KHÁM =================
Look clinic(Press&s,const Sec&S,float t,float q){
  auto&p=S.p;g.quad(V(-20,-14,0),V(20,-14,0),V(20,14,0),V(-20,14,0),Ink(0x5F8F8B));
  for(int k=0;k<18;k++)g.quad(V(-20,-13+1.5f*k,.004f),V(20,-13+1.5f*k,.004f),V(20,-12.96f+1.5f*k,.004f),V(-20,-12.96f+1.5f*k,.004f),Ink(0x527F7C));
  float s1=step(p[1]-.5f,p[2]-1.5f,q),s2=step(p[3],p[4]-.8f,q);
  for(int i=0;i<2;i++){Basis b=Basis{V(i?3.45f:-3.15f,.0f,.16f)}.roll(i?-.04f:.035f);
    s.box(b,V(0,0,-.08f),V(6.0f,6.5f,.1f),wood);Ink k=i?red:teal;card(s,b.shift(V(0,-.12f,.06f)),5.5f,5.9f,PAPERW,i?T_LS2:T_LS1,i?RED:V(.12f,.27f,.3f),i?max(.12f*ease(p[2]+4,p[3],q),s2*.72f):max(.12f,s1*1.0f),0,.03f);
    s.box(b,V(0,3.05f,.14f),V(1.9f,.42f,.16f),k);s.tube(b.at(-.5f,3.3f,.16f),b.at(.5f,3.3f,.16f),.1f,.1f,yellow,12);}
  {int i=q>p[3]-.6f;float sh=(i?s2*.72f:s1)*9,r=floorf(sh),u=sh-r;V o(i?3.45f:-3.15f,0,.25f);V tip=o+V(-2.4f+4.2f*u,2.75f-5.5f*(r+.55f)/9,.05f);bool on=(i?s2:s1)>.02f&&(i?s2:s1)<.99f;if(!on)tip=mix(tip,V(.15f,-1.6f,.2f),.9f);
   V d=unit(V(.55f,-.62f,.85f));tip+=V(0,.05f*sinf(q*17)*on,0);s.tube(tip,tip+d*.28f,.01f,.085f,core,10);s.tube(tip+d*.28f,tip+d*2.2f,.085f,.095f,i?red:navy,12);s.tube(tip+d*2.2f,tip+d*2.32f,.097f,.09f,yellow,12);}
  auto tube=[&](float u){return bez(V(-8.2f,3.4f,.12f),V(-7.4f,-1.5f,.12f),V(-9.4f,-3.6f,.12f),V(-7.1f,-3.4f,.14f),u);};
  s.sweep(40,8,navy,tube,[](float){return V(.09f);});disc(s,Basis{V(-6.95f,-3.35f,.2f)},.5f,.16f,core,30);disc(s,Basis{V(-6.95f,-3.35f,.26f)},.38f,.08f,pale,30); // ống nghe
  {Basis b=up(V(7.6f,-2.8f,0));s.lathe(b,yellow,{{0,.55f},{.06f,.6f},{.85f,.72f},{.88f,.66f},{.7f,.6f},{.7f,0}},30);disc(s,Basis{V(7.6f,-2.8f,.72f)},.6f,.01f,Ink(0x8D5A34),30);s.sweep(14,8,yellow,[&](float u){float a=-pi/2+pi*u;return V(7.6f+.68f+.32f*cosf(a),-2.8f,.45f+.28f*sinf(a));},[](float){return V(.07f);});}
  Cam c{V(0,.1f,0),V(-.7f,-4.5f,14),17.6f};c=go(c,{V(-2.6f,.1f,0),V(-.5f,-4,14),12.2f},ease(p[1]-.6f,p[1]+1.2f,t));c=go(c,{V(0,.1f,0),V(.4f,-4.4f,14),16.8f},ease(p[2]-.4f,p[2]+2,t));
  c=go(c,{V(3.f,.1f,0),V(.5f,-4,14),12.2f},ease(p[3]-.5f,p[3]+1.1f,t));c=go(c,{V(0,.1f,0),V(-.6f,-4.5f,14),17.4f},ease(p[4]-.4f,p[4]+2,t));
  Look l{c.aim,c.aim+c.off,c.span};l.sun=V(-.55f,.5f,1);l.window=1;l.sky=rgb(0x5F8F8B);return l;
}

// ================= 8. KẾT =================
Look finish(Press&s,const Sec&S,float t,float q){
  auto&p=S.p;bool doors=t>p[4]-.5f;
  if(!doors){
    s.box(V(0,-.12f,0),V(20,.24f,7),wood);g.quad(V(-16,-3,-3.6f),V(16,-3,-3.6f),V(16,10,-3.6f),V(-16,10,-3.6f),Ink(0x79AAA3));for(int k=0;k<20;k++)g.quad(V(-15.2f+1.6f*k,-3,-3.58f),V(-14.6f+1.6f*k,-3,-3.58f),V(-14.6f+1.6f*k,10,-3.58f),V(-15.2f+1.6f*k,10,-3.58f),Ink(0x84B3AC));
    const float w[6]={4.6f,5.5f,4.9f,3.6f,4.3f,3.4f};const V at[6]={{-1.9f,.6f,.5f},{-1.3f,1.66f,.25f},{-2.0f,2.72f,0},{2.6f,.6f,-.6f},{2.9f,1.66f,-.8f},{2.4f,2.7f,-1.f}};
    for(int i=0;i<6;i++){float u=ease(p[1]+1.5f+.35f*i,p[2]+.6f+.35f*i,q);                            // từng bình luận vo tròn rồi lăn đi
      if(u<.55f){float k=1-u*1.5f;Basis b=Basis{at[i]}.roll(.04f*signedf(i)+u*3);b.x=b.x*max(.12f,k);b.y=b.y*max(.3f,k);bubble(s,b,w[i],i<3?i:-1,i);}
      else{float v=(u-.55f)/.45f;V c=mix(at[i],V((i<3?-1:1)*(6.2f+.6f*(i%3)),.34f,.6f*(i%3)-.4f),v);c.y=mix(at[i].y,.34f,v*v)+.8f*sinf(pi*v)*(1-v);s.patch(14,10,Ink(PAPERW,EDGE),[&](float a,float b){V d=V(sinf(pi*b)*cosf(tau*a),cosf(pi*b),sinf(pi*b)*sinf(tau*a));return c+rotate(d,Z,-v*7*(i<3?-1:1))*(.34f*(1+.22f*noise(d.x*5+i,d.y*5+d.z*4)));},true,false,true);}}
    float u=ease(p[2]+1,p[2]+2.4f,q);if(u>0){float f=ease(p[2]+2,p[2]+3.4f,q);Basis b=Basis{V(0,2.3f+5*(1-u),.7f)}.roll(.01f*sinf(q*1.3f));for(int j:{-1,1}){V o=b.at(0,0);  // tờ giấy trắng mở ra
        float a=(1-f)*1.35f;Basis h=Basis{o,b.x,b.y,b.z}.turn(b.y,-j*a);(void)h;}
      card(s,b,6.6f*max(.5f,f),3.55f,PAPERW,f>.98f?int(T_END):-1,INK,1,0,.05f);}
    Cam c=go({V(.2f,1.8f,0),V(-.8f,1,13),13.4f},{V(0,2.1f,.4f),V(.4f,.7f,13),10.4f},ease(p[2],p[3]+3,t));Look l{c.aim,c.aim+c.off,c.span};l.sun=V(-.55f,.8f,.9f);l.sky=rgb(0x79AAA3);return l;}
  // ba cánh cửa hé mở
  g.quad(V(-20,0,8),V(20,0,8),V(20,0,-9),V(-20,0,-9),Ink(0x35505C,FLOOR));g.quad(V(-20,0,-2.6f),V(20,0,-2.6f),V(20,12,-2.6f),V(-20,12,-2.6f),Ink(0x2F4753));
  for(int i=0;i<3;i++){V c((i-1)*3.7f,0,-.6f);Ink k=i==0?red:i==1?yellow:teal;float o=.95f*ease(p[4]+1+1.1f*i,p[4]+3.2f+1.1f*i,q)+.02f*sinf(q*1.1f+i);
    for(int j:{-1,1})s.box(c+V(j*1.12f,1.95f,0),V(.24f,3.9f,.4f),cream);s.box(c+V(0,3.98f,0),V(2.7f,.3f,.5f),cream);s.box(c+V(0,.04f,.1f),V(2.6f,.08f,.8f),cream*.9f);
    g.quad(c+V(-1,0,-.18f),c+V(1,0,-.18f),c+V(1,3.85f,-.18f),c+V(-1,3.85f,-.18f),Ink(mix(rgb(0x5B4632),rgb(0xFFE7B0),min(1.f,o*1.6f)),GLOW));
    if(o>.03f)g.quad(c+V(-1,.012f,.3f),c+V(1,.012f,.3f),c+V(1+1.2f*o,.012f,3.6f*o+.3f),c+V(-1+.7f*o,.012f,3.6f*o+.3f),Ink(rgb(0xE8C27C)*(.55f+.45f*o),PAPER));
    Basis d=Basis{c+V(-1,0,.12f)}.yaw(-o);s.box(d,V(1,1.93f,0),V(1.98f,3.8f,.12f),k);for(int a=0;a<2;a++)s.box(d,V(1,1.05f+1.75f*a,.07f),V(1.4f,1.35f,.04f),k*.82f);s.ball(d.at(1.8f,1.85f,.14f),V(.1f),yellow,12,8);
    Basis n=d.shift(V(1,2.8f,.11f));card(s,n,.95f,.95f,k.color*.82f,T_D1+i,V(1,.97f,.9f),1,0,.01f);}
  Cam c=go({V(0,1.75f,0),V(-1.2f,1.1f,14),14.4f},{V(0,1.8f,0),V(1.f,.9f,14),12.f},ease(p[4],S.dur,t));
  Look l{c.aim,c.aim+c.off,c.span};l.sun=V(-.5f,.7f,1);l.key=V(.8f,.72f,.64f);l.fill=V(.32f,.38f,.46f);l.sky=rgb(0x2F4753);return l;
}

void take(int f,int w,int h){
  float T=f/FPS,Q=(f/2*2)/FPS;int i=0;while(i<7&&T>=secs[i+1].at)i++;
  const Sec&S=secs[i];float t=T-S.at,q=max(0.f,Q-S.at);Press s;g.tris.clear();panels.clear();
  Look(*scene[8])(Press&,const Sec&,float,float)={open,groups,plant,court,blame,touch,clinic,finish};
  Look k=scene[i](s,S,t,q);
  Shade cast(s,k.sun,k.aim,k.reach,min(2600,int(w*1.5f)));
  s.tris.insert(s.tris.end(),g.tris.begin(),g.tris.end());
  Lens l(w,h);l.view(k.eye,k.aim,k.span*w/(w-w/30.f));l.sun=cast.sun;l.sun.resolution=1;
  auto shader=[&](Sample a){
    if(a.m==GLOW)return a.base*1.12f;
    V base=a.m>=PANEL?printed(a):a.base;float sh=cast.at(a.p,a.n);
    if(a.m==FLOOR){float x=a.p.x/1.1f,y=a.p.z/1.1f;if((int(floorf(x))+int(floorf(y)))&1)base=base*.93f;}
    if(a.m==TABLE){auto band=[](float v){float u=fract(v/1.5f);return ease(0,.02f,u)*ease(.5f,.48f,u);};float x=a.p.x*.966f+a.p.y*.259f,y=-a.p.x*.259f+a.p.y*.966f;
      base=mix(base,rgb(0xD5C6A6),.5f*band(x)+.5f*band(y));float e=min(abs(fract(x/1.5f)-.75f),abs(fract(y/1.5f)-.75f));base=mix(base,rgb(0xC98A78),.55f*ease(.016f,.008f,e));}
    if(k.window>0){float wx=a.p.x*.93f+a.p.y*.36f+a.p.z*.4f+1.4f,wy=-a.p.x*.36f+a.p.y*.93f-a.p.z*.3f;auto pane=[](float v,float n,float b){float u=abs(fract(v/n)-.5f)*n;return ease(b,b+.35f,n*.5f-u);};
      sh*=mix(.7f,1.f,pane(wx,4.6f,.16f)*pane(wy,5.6f,.16f));}
    return paper(a,base,sh,k.key,k.fill);
  };
  l.shoot(s,shader,[&](V){return k.sky;},.4f);
  l.lensblur(l.cam.focus,k.aperture,1.1f,7);l.f.halo(.1f,.86f,.012f);
  float cut=min(1.f,min(t/.35f,(S.dur-t)/.35f));if(i==0&&t<1)cut=1;         // chuyển phần: chớp tối ngắn
  l.print(.36f,.008f,.86f,1.02f*(.15f+.85f*cut));
}
}

int main(int argc,char**argv){
  using namespace shot;if(argc!=5)return 2;
  std::ifstream m(getenv("MOC"));for(std::string line;getline(m,line);){std::istringstream z(line);Sec s;z>>s.at>>s.dur;for(float v;z>>v;)s.p.push_back(v);if(s.p.size())secs.push_back(s);}
  std::ifstream c(getenv("CHU"),std::ios::binary);int n=0;c.read((char*)&n,4);for(int i=0;i<n;i++){Img g;c.read((char*)&g.w,4);c.read((char*)&g.h,4);g.d.resize(g.w*g.h);c.read((char*)g.d.data(),g.d.size());imgs.push_back(g);}
  if(secs.size()!=8||!c)return 3;
  int w=atoi(argv[1]),h=atoi(argv[2]),f=atoi(argv[3]),k=atoi(argv[4]);for(int i=f;i<f+k;i++)take(i,w,h);
}
