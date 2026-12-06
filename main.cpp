#include "src/io/MerkelMain.h"
#include <exception>
#include <iostream>
int main(int argc,char** argv) {
    if(argc>3) {std::cerr<<"Usage: main [csv] [PriceTime|ProRata|Hybrid]\n"; return 2;}
    try { MerkelMain{}.init(argc>1?argv[1]:"2020317.csv",argc>2?argv[2]:"PriceTime"); }
    catch(const std::exception& e) {std::cerr<<e.what()<<'\n'; return 1;}
}
