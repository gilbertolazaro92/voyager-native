// Literal historical CPU186 assertions run through a renamed entry, unchanged.
#define main classic186_regression191
#include "classic186_tests.cpp"
#undef main
int main(int argc,char**argv){try{ck(argc==2,"191 fresh oracle directory");ck(classic186_regression191(argc,argv)==0,"191 historical HUD and pause CPU assertions");auto historical=checks;int cases=0;
 for(bool game:{false,true})for(bool help:{false,true})for(bool settings:{false,true}){bool show=ClassicHUD::recoveryLayer(game,help,settings);ck(show==(game&&!help&&!settings),"191 foreground always wins over recovery layer");++cases;}
 // Underlying pack, selected LR, rescue phase and pause do not grant permission
 // to overpaint the foreground. This is presentation, not recovery cancellation.
 for(unsigned mask=0;mask<128;++mask){bool game=mask&1,help=mask&2,settings=mask&4;auto flags=mask;auto visible=ClassicHUD::recoveryLayer(game,help,settings);ck(mask==flags,"191 policy does not consume input/change retained modal");if(help||settings||!game)ck(!visible,"191 no inherited overlay may bypass top-level sheet");else ck(visible,"191 ordinary Game LR layer retained");++cases;}
 std::ifstream in(std::string(argv[1])+"/footer191.tsv");ck(bool(in),"191 independent original1750 footer vectors");std::string line;int labels=0;while(std::getline(in,line)){std::istringstream row(line);bool es,pad;row>>es>>pad;std::string expected;std::getline(row,expected);ck(expected=="\t"+StartupConsole::menuHint(es,pad),"191 original keys/pad labels + existing native back");auto text=StartupConsole::menuHint(es,pad);int w=StartupConsole::width(text);ck(w<=240&&240-w/2>60&&240+w/2<390,"191 footer does not collide with identity/base");Canvas c(480,270);uiText(c,text,240,260,"#f7ecd1",1);size_t pixels=0;for(int y=0;y<270;++y)for(int x=0;x<480;++x)if(c.r.data[(size_t(y)*480+x)*4+3]){ck(y>=260&&y<268&&x>=100&&x<380,"191 actual bitmap footer bounds");++pixels;}ck(pixels>10,"191 footer has actual glyphs");++labels;}
 ck(cases==136&&labels==4,"191 complete context/label matrix");std::cout<<"INTERFACE191_CPU_PASS added_checks="<<checks-historical<<" historical186_checks="<<historical<<" contexts="<<cases<<" labels="<<labels<<" bits="<<sizeof(void*)*8<<'\n';return 0;
 }catch(const std::exception&e){std::cerr<<"INTERFACE191_CPU_FAIL "<<e.what()<<'\n';return 1;}}
