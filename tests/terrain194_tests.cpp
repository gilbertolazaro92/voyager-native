#include "../src/texture_quad_batch.hpp"
#include <iostream>
#include <stdexcept>
using vy::expedition::TextureQuadBatch;
static size_t checks=0;
static void ck194(bool value,const char*label){++checks;if(!value)throw std::runtime_error(label);}
int main(){try{
 TextureQuadBatch b;size_t emitted=0,flushes=0;auto flush=[&](){ck194(b.size<=b.VERTICES&&b.size%4==0,"bounded whole quads");emitted+=b.size/4;++flushes;b.clear();};
 for(int n=0;n<100000;++n){double x=n*.125,y=n*.03125,u=(n%1024)/1024.,v=(n%512)/512.;b.quad(x,y,x+19.25,y+7.75,u,v,u+.0625,v+.125,flush);ck194(b.size<=b.VERTICES,"hard cap");const auto*p=b.vertices.data()+b.size-4;ck194(p[0].x==x&&p[0].y==y&&p[0].u==u&&p[0].v==v,"first XYUV exact");ck194(p[1].x==x+19.25&&p[1].y==y&&p[1].u==u+.0625&&p[1].v==v,"second XYUV exact");ck194(p[2].x==x+19.25&&p[2].y==y+7.75&&p[2].u==u+.0625&&p[2].v==v+.125,"third XYUV exact");ck194(p[3].x==x&&p[3].y==y+7.75&&p[3].u==u&&p[3].v==v+.125,"last XYUV exact");}
 flush();ck194(emitted==100000&&flushes==782,"no dropped reordered or extra quads at capacity");
 ck194(sizeof(b)<17000,"fixed modest CPU footprint, no heap");
 std::cout<<"TERRAIN194_CPU_PASS checks="<<checks<<" quads="<<emitted<<" cap="<<b.QUADS<<" bits="<<sizeof(void*)*8<<'\n';return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
