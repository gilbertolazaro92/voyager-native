#include "return90_support.hpp"
int main(){try{cpu90();return 0;}catch(const std::exception&e){std::cerr<<"RETURN90_FAIL "<<e.what()<<"\n";return 1;}}
