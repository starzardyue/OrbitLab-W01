#include "mesh.hpp"
#include <fstream>
#include <iostream>
#include <chrono>
int main(int argc,char** argv){
    if(argc!=2){std::cerr<<"usage: orbit_info FILE.obj\n";return 2;}
    const auto start=std::chrono::steady_clock::now();
    std::ifstream input(argv[1]);
    if(!input){std::cerr<<"cannot open file\n";return 2;}
    try{
        auto m=readObj(input);
        const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
        std::cout<<"vertices="<<m.vertices.size()<<" faces="<<m.faces.size()<<" load_ms="<<ms<<'\n';
    } catch(const std::exception& err){std::cerr<<err.what()<<'\n';return 1;}
}
