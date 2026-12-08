// New087 dataset from unmodified1.6.11. Historical test body/assertions unchanged.
// Redirect ONLY the historical corpus pathname, never regenerate the missing old corpus.
#include <zlib.h>
#include <cstring>
static gzFile cargo87open(const char*path,const char*mode){return gzopen(std::strcmp(path,"reference/cargo-1.6.7/operations.gz")==0?"reference/cargo-087-1.6.11/operations.gz":path,mode);}
#define gzopen cargo87open
#include "cargo_tests.cpp"
#undef gzopen
