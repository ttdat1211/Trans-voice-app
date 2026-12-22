// Bộ hình giấy cắt dùng chung cho loạt "Tuần ung thư máu": màu, tế bào, bóng, chất giấy.
// Tách từ s02-te-bao-blast. Kỹ thuật theo #426, C++ 3D Styles (MIT, petergpt/cpp-3d-styles).
#pragma once
#include "bench.hpp"
namespace giay{
enum{PAPER,EDGE,DARK,CARD};
const Ink red(0xC8423B),white(0xF6F5F0),yellow(0xE9B949),purple(0x7455B4),trainee(0xF0A98C),
  core(0xFFF6E6,EDGE),cream(0xF4EDE0),teal(0x79AAA3),navy(0x2F5663),tan_(0xD99A4E),rose(0xD98C7C),dark(0x2B2230,DARK);

// ---------- bộ tế bào giấy dùng chung (A02) ----------
// shape(dir) trả điểm trên bề mặt trong hệ tọa độ của tế bào. Mỗi múi là một mảnh giấy riêng.
template<class F>void gores(Press&s,const Basis&b,int n,Ink ink,F shape,int seed,float twist=.3f,float lip=.035f){
  for(int k=0;k<n;k++){
    Ink c=ink*(1+.05f*signedf(seed*31+k));
    auto panel=[&](float u,float v){
      float ph=(.002f+.996f*v)*pi,a=(k+u*1.05f+twist*sinf(pi*v))*tau/n;
      V d={sinf(ph)*cosf(a),cosf(ph),sinf(ph)*sinf(a)};
      return b.at(shape(d)*(1+lip*(1-u)*sinf(ph)));
    };
    s.patch(3,12,c,panel);
    s.patch(1,12,core,[&](float u,float v){V q=panel(u*.075f,v);return q+unit(q-b.p)*.004f;});
  }
}
void redCell(Press&s,Basis b,float r,int seed){
  gores(s,b,11,red,[&](V d){
    float rho=min(1.f,sqrtf(d.x*d.x+d.z*d.z));
    float h=.62f*sqrtf(max(0.f,1-rho*rho))*(.3f+1.9f*rho*rho-1.05f*rho*rho*rho*rho);
    return V(d.x,copysignf(h,d.y),d.z)*r;},seed,.15f,.03f);
}
void whiteCell(Press&s,Basis b,float r,int seed){
  gores(s,b,12,white,[&](V d){return d*(r*(1+.07f*sinf(5*d.x+seed)*sinf(5*d.y+1)));},seed,.45f,.06f);
}
void platelet(Press&s,Basis b,float r,int seed){
  gores(s,b,8,yellow,[&](V d){float a=atan2f(d.z,d.x);return V(d.x,d.y*.42f,d.z)*(r*(1+.2f*cosf(8*a)));},seed,0,.05f);
}
// Blast: hệ b.z hướng về người xem. open 0..1 độ mở mắt, look: hướng nhìn.
void blastCell(Press&s,Basis b,V size,int seed,float open,V look){
  gores(s,b,13,purple,[&](V d){float k=1+.05f*sinf(4*d.x+seed)*cosf(4*d.y+seed*.7f);return V(d.x*size.x,d.y*size.y,d.z*size.z)*k;},seed,.4f,.05f);
  float r=size.x;
  for(int j:{-1,1}){
    Basis e=b.shift(V(j*.34f*r,.17f*size.y,.0f)).yaw(j*.3f);
    float h=max(.05f,open);
    V q=e.at(0,0,.92f*r);
    if(open<.24f){                           // mắt nhắm: một nét cong
      s.sweep(10,5,dark,[&](float t){float x=2*t-1;return e.at(x*.2f*r,(-.02f-.09f*(1-x*x))*r,(1.0f-.05f*x*x)*r);},[&](float){return V(.02f*r);},e.z);
      continue;}
    s.oval(q,e.x*(.215f*r),e.y*(.27f*r*h),e.z*(.09f*r),core,16,10);
    if(open>.2f)s.oval(q+e.x*(look.x*.07f*r)+e.y*(look.y*.1f*r*h)+e.z*(.062f*r),e.x*(.115f*r),e.y*(.15f*r*min(1.f,h*1.1f)),e.z*(.05f*r),dark,12,8);
    // mí mắt giấy
    s.patch(8,2,purple*.72f,[&](float u,float v){float a=pi*u;return q+e.x*(cosf(a)*.235f*r)+e.y*((sinf(a)*.27f*h+.03f*v+.015f)*r)+e.z*((.03f+.09f*v)*r);});
  }
  s.sweep(10,5,dark,[&](float t){float x=2*t-1;return b.at(x*.15f*r,(-.25f-.05f*x*x)*size.y,1.0f*size.z*(1-.02f*x*x));},[&](float){return V(.018f*r);},b.z);
}


// Bóng đổ mềm từ một cảnh riêng (chọn được vật nào đổ bóng).
struct Shade{
  Raster r{16,16};Sun sun;
  Shade(Press&s,V dir,V target,float extent,int size):sun{unit(dir),target,extent,size,.012f}{Camera c;c.look(V(0,0,60),O);r.draw(s,c,sun);}
  float at(V p,V n)const{float e=.5f/r.smul;V o=p+n*(1.4f/r.smul),x=r.light.x*e,y=r.light.y*e;
    return .25f*(r.shadow(o+x+y)+r.shadow(o-x+y)+r.shadow(o+x-y)+r.shadow(o-x-y));}
};
inline float grain(V p){return noise(p.x*70+p.z*31,p.y*70)+.6f*noise(p.x*23,p.y*160+p.z*40);}
inline V paper(const Sample&a,V base,float sh,V key,V fill){
  V b=base*(1+.045f*grain(a.p));float wrap=sat((a.nl+.18f)/1.18f);
  V o=b*(fill*(1.05f-.75f*a.ao)*(.8f+.2f*a.n.y)+key*(wrap*mix(.12f,1.f,sh)*(1-.3f*a.ao)));
  if(a.m==EDGE)o+=b*.1f;
  if(a.m==DARK)o+=V(1)*.5f*pow16(sat(dot(a.ref,unit(V(-.4f,.6f,.9f)))));else o+=b*.1f*pow4(1-sat(a.nv));
  return o;
}
}
