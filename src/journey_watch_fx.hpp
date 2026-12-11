#pragma once
#include "watch_runtime.hpp"
#include <cstring>
namespace vy::expedition::watchfx162 {
// Runtime keeps original localization keys for differential tests. Translate
// only its displayed copy, using the existing Spanish material labels.
inline std::string receipt(std::string s){
 for(auto p:{std::pair<const char*,const char*>{"scrapName","Chatarra"},{"ironName","Hierro"},{"copperName","Cobre"}}){size_t at=0;while((at=s.find(p.first,at))!=std::string::npos){s.replace(at,std::strlen(p.first),p.second);at+=std::strlen(p.second);}}
 return s;
}
inline double round(double n){return std::floor(n+.5);}
// Rectangle-command faithful port of original1750 robot_response.burstInk.
template<class R>void burst(double x,double y,double t,R r){
 if(!(t>=0&&t<.43))return;double u=t/.43;
 auto rr=[&](double dx,double dy,double w,double h,uint32_t c){r(round(x+dx),round(y+dy),w,h,c);};
 for(int j=0;j<9;++j){double a=j*2.39996,rad=3+u*(13+(j%4)*3),dx=std::cos(a)*rad,dy=std::sin(a)*rad+u*u*8;rr(dx-1,dy-1,3,2,u<.45?0xffb657ff:0xab795eff);if(u<.6)rr(dx,dy,1,1,0xfff2c0ff);}
 if(u<.55){double n=std::max(1.,round(6*(1-u/.55)));rr(-n,-2,n*2+1,5,0xff8351ff);rr(-2,-n,5,n*2+1,0xffe198ff);}
}
template<class R>void line(double x,double y,double xx,double yy,uint32_t c,double width,R r){
 if(!std::isfinite(x+y+xx+yy)||std::max({std::abs(x),std::abs(y),std::abs(xx),std::abs(yy)})>4096)return;
 int n=int(std::ceil(std::max(std::abs(xx-x),std::abs(yy-y))));for(int k=0;k<=n;++k){double t=n?double(k)/n:0;r(round(x+(xx-x)*t),round(y+(yy-y)*t),width,width,c);}
}
template<class R>void warning(const watchroom::Guard&g,const watchroom::Runtime&z,R r){
 if(!g.hp)return;auto b=watchroom::watchShape(g,watchroom::RuntimeView{z.t,z.x});const auto&d=watchroom::definition(g.kind);bool armed=z.mode=="wind";double post=armed||z.pulse||z.stung>0?z.mark:b.scan;
 auto L=[&](double x,double y,double xx,double yy,uint32_t c,double w=1){line(x,y,xx,yy,c,w,r);};
 if(armed||z.mode=="scan"&&d.rail){double apex=b.x+z.facing*(d.rail?12:5),top=b.y+2,rad=armed?d.radius:b.span;int lo=int(std::ceil(top));for(int y=lo;y<0;++y){double u=(y-top)/(-1-top);double a=apex+(post-rad-apex)*u,bb=apex+(post+rad-apex)*u;r(std::min(a,bb),y,std::max(1.,std::abs(bb-a)),1,armed?0xffca822b:0x9ae2ce19);}}
 if(!(armed||z.pulse||z.stung>0))return;double rad=d.radius;bool fire=z.stung>0;
 for(int side:{-1,1}){double ex=post+side*rad;L(ex,-2,ex-side*6,-2,0xffca82ff,2);L(ex,-2,ex,-8,0xff9469ff,2);r(ex-2,-9,5,2,0xffca82ff);r(ex,-7,1,3,0xffca82ff);}
 double fill=fire||z.pulse?1:1-z.left/d.wind;r(post-rad,-4,std::max(1.,fill*rad*2),1,fire?0xece0bdff:0xff9469ff);
 if(fire)for(int k:{-1,1}){L(post+k*2,-21,post+k*(rad*.65),-15,0xff9469ff,2);L(post+k*(rad*.65),-15,post+k*rad,-4,0xffca82ff);L(post+k*3,-22,post+k*8,-28,0xece0bdff,2);}
 else if(armed){r(b.x-4,b.y-27,8,11,0x14222cff);r(b.x-1,b.y-25,2,5,0xffca82ff);r(b.x-1,b.y-19,2,1,0xece0bdff);}
}
template<class R>void projectiles(const watchroom::Guard&g,const watchroom::Runtime&z,R r){
 auto L=[&](double x,double y,double xx,double yy,uint32_t c,double w=1){line(x,y,xx,yy,c,w,r);};
 if(g.hp&&z.pulse){auto&p=*z.pulse;double n=std::hypot(p.toX-p.fromX,p.toY-p.fromY);if(!n)n=1;double ux=(p.toX-p.fromX)/n,uy=(p.toY-p.fromY)/n;if(z.flash>0){r(p.fromX-4,p.fromY-1,9,3,0xff9469ff);r(p.fromX-1,p.fromY-4,3,9,0xffca82ff);}L(p.x-ux*12,p.y-uy*12,p.x,p.y,0xb34d62ff,4);L(p.x-ux*8,p.y-uy*8,p.x,p.y,0xffca82ff,2);r(p.x-2,p.y-2,5,5,0xece0bdff);}
 for(auto&p:z.bolts){L(p.x-p.vx*.024,p.y-p.vy*.024,p.x,p.y,0x77bec7ff,2);r(p.x,p.y,3,2,0xecffeaff);}
 if(z.shot){auto&p=*z.shot;for(int k:{-1,1}){L(p.x+k*3,p.y-2,p.x+k*7,p.y-5,0xffca82ff);L(p.x+k*2,p.y+1,p.x+k*5,p.y+5,0xece0bdff);}}
 if(z.burst)burst(z.burst->x,z.burst->y,z.burst->t,r);
}
template<class R>void suit(double x,const watchroom::Runtime&z,R r){if(z.hitSuit&&z.stung>0)for(int k:{-1,1}){line(x+k*11,-34,x+k*15,-28,0x9ae2ceff,2,r);line(x+k*15,-28,x+k*14,-19,0xece0bdff,1,r);}}
template<class R>void drop(const watchroom::Guard&g,const watchroom::Runtime*z,R r){
 if(!g.drop)return;auto b=watchroom::watchShape(g,z?std::optional<watchroom::RuntimeView>{{z->t,z->x}}:std::nullopt);const auto&d=watchroom::definition(g.kind);double k=std::max(0.,1-(z?z->fall:0)/watchroom::DROP_TIME),dx=round(b.x+(g.drop->x-b.x)*k),dy=round(-5+(d.y+5)*(1-k*k)-5*std::sin(k*3.141592653589793));r(g.drop->x-8,-2,17,2,0x14222cff);
 std::array<uint32_t,3>pieces{};int n=0;if(g.drop->n)pieces[n++]=0x9e8970ff;if(g.drop->iron)pieces[n++]=0xbbbbb5ff;if(g.drop->copper)pieces[n++]=0xcf956fff;for(int i=0;i<n;++i){double x=dx+round((i-(n-1)/2.)*9*k);r(x-3,dy-4,7,5,pieces[i]);r(x-2,dy-5,4,1,0xece0bdff);}
 if(k>=1){r(dx-9,dy-1,1,5,0xffca82ff);r(dx-9,dy+3,3,1,0xffca82ff);r(dx+7,dy+3,3,1,0xffca82ff);}
}
}
