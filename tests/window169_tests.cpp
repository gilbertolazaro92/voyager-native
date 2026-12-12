#include "../src/presentation_view.hpp"
#include <cmath>
#include <climits>
#include <iostream>
#include <stdexcept>
using vy::presentation::fit;
int checks=0,currentW=0,currentH=0;
void ck(bool b){++checks;if(!b)throw std::runtime_error("viewport contract w="+std::to_string(currentW)+" h="+std::to_string(currentH)+" check="+std::to_string(checks));}
void test(int w,int h){currentW=w;currentH=h;auto v=fit(w,h);if(w<=0||h<=0){ck(v.w==0&&v.h==0);return;}
 long double ratio=std::min((long double)w/480,(long double)h/270);
 // Independent floating-point oracle, allow only an exact-boundary floor rounding.
 ck(std::abs(v.w-(long long)std::floor(480*ratio+1e-9L))<=1);
 ck(std::abs(v.h-(long long)std::floor(270*ratio+1e-9L))<=1);
 ck(v.w<=w&&v.h<=h&&v.w>=0&&v.h>=0);ck(v.w==w||v.h==h);
 ck(v.x==(w-v.w)/2&&v.y==(h-v.h)/2);ck(std::abs((int64_t)v.w*270-(int64_t)v.h*480)<480);
 if(v.w>0&&v.h>0){long double x=v.x+v.w*.73L,y=v.y+v.h*.31L;ck(std::abs((x-v.x)*480/v.w-350.4)<1e-6);ck(std::abs((y-v.y)*270/v.h-83.7)<1e-6);}
}
int main(){try{
 for(int w=1;w<=2100;w+=17)for(int h=1;h<=1250;h+=19)test(w,h);
 for(int w:{-1,0,1,480,960,1024,1366,1920,INT_MAX})for(int h:{-1,0,1,270,540,568,600,768,INT_MAX})test(w,h);
 auto v=fit(1024,600);ck(v.w==1024&&v.h==576&&v.x==0&&v.y==12);v=fit(1024,568);ck(v.w==1009&&v.h==568&&v.x==7&&v.y==0);
 v=fit(1366,768);ck(v.w==1365&&v.h==768);v=fit(960,540);ck(v.w==960&&v.h==540&&v.x==0&&v.y==0);
 std::cout<<"WINDOW169_CASES_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
