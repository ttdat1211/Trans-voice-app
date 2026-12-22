// Đồ vật giấy dùng chung, trích từ S1 (sáu thói quen) và S3 (bữa cơm, giường, túi máu).
#pragma once
#include "giay.hpp"
namespace giay{
enum{SCREEN=21};
const Ink water(0x4E8FB0),pale(0xCFE3E6),tea(0xC98F5C),milk(0xEBCFA6),pearl(0x3A2622),kraft(0xC9A376),
  leaf(0x7FA365),wood(0xA8703F),blood(0xA92F2B),glass(0xE3EEEC);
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
Basis up(V p){return{p,X,Z,-Y};}               // y của vật đứng lên khỏi mặt bàn
void heart(Press&s,Basis b,float g,float d,Ink k){
  s.patch(40,1,k,[&](float u,float v){float a=u*tau;V q(16*cube(sinf(a)),13*cosf(a)-5*cosf(2*a)-2*cosf(3*a)-cosf(4*a),0);return b.at(q*(g/16*v)+Z*d);});
  s.patch(40,1,k*.8f,[&](float u,float v){float a=u*tau;V q(16*cube(sinf(a)),13*cosf(a)-5*cosf(2*a)-2*cosf(3*a)-cosf(4*a),0);return b.at(q*(g/16)+Z*(d*v));});
}

// ---------- bữa cơm chung ----------
void bowl(Press&s,Basis b,float r,Ink k){
  s.lathe(b,k,{{0,r*.45f},{.06f,r*.5f},{.16f,r*.62f},{.34f,r*.88f},{.52f,r},{.54f,r*.96f},{.36f,r*.8f}},30);
  s.tor(b.at(0,.53f),b.x,b.z,r*.985f,.03f,core,36,6);
}
void sticks(Press&s,V tip,V tail,float open){
  V d=unit(tail-tip),n=unit(cross(d,Z));
  for(int j:{-1,1})s.tube(tip+n*(j*open),tip+n*(j*(.07f+open*.5f))+d*2.1f,.022f,.05f,wood,8);
}
void meal(Press&s,V c,float t){
  s.patch(48,1,Ink(0xE9DCC3),[&](float u,float v){V d=xy(u*tau);return c+V(d.x*2.05f*v,d.y*1.68f*v,.03f);});
  s.patch(48,1,teal,[&](float u,float v){V d=xy(u*tau);return c+V(d.x*(1.86f+.07f*v),d.y*(1.5f+.07f*v),.04f);});
  Basis D=up(c+V(0,.62f,.04f));                // đĩa chung: rau, trứng, cà chua
  s.lathe(D,glass,{{0,.6f},{.07f,.66f},{.17f,.92f},{.19f,.93f},{.14f,.84f},{.12f,0}},36);s.tor(D.at(0,.185f),X,Y,.9f,.028f,water,40,6);
  for(int k=0;k<16;k++){float a=k*2.399f,r=.6f*sqrtf((k+.5f)/16);Basis e=up(c+V(r*cosf(a),.62f+r*sinf(a),.23f+.1f*(1-r))).yaw(a*3).pitch(.4f*signedf(k));
    if(k%4==1)s.oval(e.p,e.x*.15f,e.y*.1f,e.z*.15f,red*1.1f,12,8);else if(k%4==3)s.cushion(e,V(.27f,.12f,.2f),.05f,yellow,2);
    else s.patch(6,2,leaf*(1+.2f*signedf(k+5)),[&](float u,float v){return e.at((u-.5f)*.5f,.05f+.07f*sinf(u*7+k),(v-.5f)*.3f*sinf(pi*(.08f+.84f*u)));});}
  V bA=c+V(-.98f,-.62f,.04f),bB=c+V(.98f,-.62f,.04f);
  for(int j=0;j<2;j++){V p=j?bB:bA;bowl(s,up(p),.62f,j?water:Ink(0xD98C7C));
    for(int k=0;k<46;k++){float a=k*2.399f,r=.5f*sqrtf((k+.5f)/46);Basis e=up(p+V(r*cosf(a),r*sinf(a),.44f+.17f*(1-sq(r/.52f)))).yaw(randf(k)*6).pitch(.5f*signedf(k+9));s.oval(e.p,e.x*.085f,e.y*.045f,e.z*.05f,core,7,5);}}
  // hai đôi đũa thay nhau gắp từ đĩa chung về bát
  for(int j=0;j<2;j++){float side=j?1:-1,ph=fract(t*.42f+.5f*j);
    V dish=c+V(side*.22f,.6f,.34f),own=(j?bB:bA)+V(0,.05f,.68f),tip=mix(dish,own,window(.2f,.45f,.7f,.95f,ph));tip.z+=.55f*sinf(pi*step(.2f,.45f,ph))+.45f*sinf(pi*step(.7f,.95f,ph));
    bool hold=ph>.14f&&ph<.54f;sticks(s,tip,tip+V(side*1.45f,-1.05f,1.15f),hold?.035f:.085f);
    if(hold)s.cushion(up(tip-V(0,0,.03f)).yaw(j+.5f),V(.24f,.11f,.18f),.05f,j?leaf:yellow,2);}
  for(int j:{-1,1})for(int k=0;k<2;k++){       // hơi nóng: dải giấy mảnh
    float u=fract(t*.4f+k*.5f+j*.2f);V p=(j<0?bA:bB)+V(.16f*(k*2-1),.05f,.75f+.9f*u);float g=sinf(pi*u);
    s.patch(12,1,core,[&](float a,float v){return p+V(.09f*sinf(a*6+t*2.5f+k*2)+(v-.5f)*.045f*g,(a-.3f)*.52f*g,.3f*a);});}
}
// ---------- giường chung ----------
void bed(Press&s,V c,float t){
  s.cushion(up(c+V(0,-.05f,.12f)),V(3.7f,.3f,3.25f),.1f,core,3);
  s.box(c+V(0,1.68f,.3f),V(3.95f,.16f,.6f),wood);
  float br=.05f*sinf(t*2.2f);
  for(int j:{-1,1}){Basis p=up(c+V(j*.86f,1.02f+.02f*sinf(t*2.2f+j),.42f)).yaw(j*.07f+.03f*sinf(t*1.4f+j));
    s.cushion(p,V(1.52f,.36f,.92f),.17f,j<0?rose:teal,4);
    s.oval(p.at(0,.17f),p.x*.34f,p.y*.05f,p.z*.2f,j<0?rose*.86f:teal*.86f,16,8);}
  heart(s,Basis{c+V(0,.98f,.62f+.06f*sinf(t*4.4f))}.roll(.12f*sinf(t*2.6f)),.27f*(1+.08f*sinf(t*4.4f)),.1f,red);
  auto quilt=[&](float u,float v){             // chăn phủ hai chỗ nằm
    float x=(u-.5f)*4.0f,y=mix(.42f,-1.72f,v),l=x+.86f,r=x-.86f;
    float h=.36f+(.24f+br)*expf(-l*l*3.2f)+(.24f-br)*expf(-r*r*3.2f)+.035f*sinf(x*5+y*3+t*.8f);
    h*=mix(1.f,.92f,ease(.7f,1.f,v));h-=.3f*ease(1.78f,2.f,abs(x));return c+V(x,y+.03f*sinf(x*4),h);};
  for(int a=0;a<8;a++)for(int d=0;d<5;d++){    // chần ô vuông
    Ink k=(a+d)%2?navy:(a*3+d)%4==0?yellow:Ink(0xE8D7BF);
    s.patch(5,5,k,[&](float u,float v){float U=(a+u)/8,W=(d+v)/5;return quilt(U,W)+Z*(.05f*sqrtf(max(0.f,sinf(pi*u)*sinf(pi*v))));});}
  s.sweep(30,6,core,[&](float u){return quilt(.01f+.98f*u,.0f)+V(0,.02f,.06f);},[](float){return V(.085f);});
}
// ---------- túi máu được sàng lọc ----------
void bag(Press&s,V c,float t,float ok){
  s.cushion(up(c+V(0,-.02f,.08f)),V(3.5f,.12f,3.15f),.05f,glass,2);           // khay
  Basis b=Basis{c+V(-.45f,.1f,.32f)}.roll(.06f+.015f*sinf(t*2));
  s.cushion(b,V(1.75f,2.3f,.42f),.17f,pale,4);
  float lev=.78f+.05f*sinf(t*2.4f);
  s.patch(20,12,blood,[&](float u,float v){float x=(u*2-1),y=mix(-1.03f,lev+.05f*sinf(u*8+t*4),v);return b.at(x*.76f,y,.215f+.09f*sqrtf(max(0.f,(1-x*x)*(1-sq(y/1.12f)))));});
  s.box(b,V(0,1.22f,0),V(.9f,.2f,.14f),core);for(int j:{-1,1})s.tube(b.at(j*.22f,1.28f),b.at(j*.22f,1.55f),.07f,.07f,j<0?red:core,10);
  s.box(b,V(0,-.12f,.34f),V(1.05f,.98f,.035f),core);                             // nhãn
  for(int k=0;k<3;k++)s.box(b,V(-.12f-.05f*k,.2f-.13f*k,.365f),V(.62f-.1f*k,.045f,.015f),navy);
  Basis ck=b.shift(V(.08f,-.35f,.38f));if(ok>.02f){                            // dấu tích xanh
    V a(-.2f,.02f,0),m(-.05f,-.14f,0),e(.27f,.22f,0);float g=min(1.f,ok*2),h=sat(ok*2-1);
    s.beam(ck.at(a),ck.at(mix(a,m,g)),.085f,.04f,leaf*.85f);if(h>0)s.beam(ck.at(m-V(.03f,-.0f,0)),ck.at(mix(m,e,h)),.085f,.04f,leaf*.85f);}
  auto tube=[&](float u){return bez(b.at(-.22f,1.5f),c+V(.1f,2.2f,.25f),c+V(2.1f,1.9f,.2f),c+V(1.28f,-1.15f,.25f),u);};
  s.sweep(40,8,red,tube,[](float){return V(.05f);});
  for(int k=0;k<5;k++){float u=fract(t*.22f+k/5.f);V p=tube(u);s.ball(p,V(.095f*ease(0,.08f,u)*ease(1,.92f,u)),red*1.15f,10,8);}
  // kính lúp soi qua túi: bước sàng lọc
  float a=t*1.5f;V m=c+V(-.3f+.62f*sinf(a),.32f+.62f*sinf(a*.63f+1),1.05f);m=mix(m,c+V(.98f+.05f*sinf(a),-.55f+.04f*sinf(a*1.3f),.95f),ease(.0f,.6f,ok));Basis L{m};L=L.roll(-.7f+.1f*sinf(a));
  s.tor(m,L.x,L.y,.52f,.075f,navy,40,8);s.tube(L.at(0,-.56f),L.at(0,-.74f),.06f,.06f,core,10);s.tube(L.at(0,-.72f),L.at(0,-1.5f),.1f,.12f,yellow,12);
}
}
