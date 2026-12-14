#include "../src/rect_batch.hpp"
#include <stdexcept>
#include <iostream>
#include <limits>
using namespace vy::expedition;
static int checks193=0;static void test193(bool b,const char*m){++checks193;if(!b)throw std::runtime_error(m);}
int main(){try{RectBatch b;size_t quads=0,flushes=0;auto flush=[&](){test193(b.vertices.size()<=RectBatch::VERTICES&&b.vertices.size()%4==0,"bounded complete quads");quads+=b.vertices.size()/4;++flushes;b.vertices.clear();};
 for(size_t i=0;i<100000;++i){b.rect(double(i),2,double(i)+1,3,0x12345678,flush);test193(b.vertices.size()<=RectBatch::VERTICES,"hard cap");auto&v=b.vertices.back();test193(v.x==double(i)&&v.y==3&&v.color==std::array<uint8_t,4>{0x12,0x34,0x56,0x78},"coordinates and byte order exact");}flush();test193(quads==100000&&flushes==25,"no dropped reordered or extra quads");auto capacity=b.vertices.capacity();b.rect(3,0,2,1,0,flush);b.rect(0,1,2,1,0,flush);b.rect(std::numeric_limits<double>::quiet_NaN(),0,1,1,0,flush);test193(b.vertices.empty()&&b.vertices.capacity()==capacity,"reject degenerate no alloc");
std::cout<<"RENDER193_CPU_PASS checks="<<checks193<<" quads="<<quads<<" cap="<<RectBatch::QUADS<<" bits="<<sizeof(void*)*8<<'\n';return 0;}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
