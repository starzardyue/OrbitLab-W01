#include "mesh.hpp"
#include <string>
#include <sstream>
#include <stdexcept>

int main(int argc,char** argv){
    if(argc!=2) return 2;
    const std::string t=argv[1], verts="v 0 0 0\nv 0 1 0\nv 1 0 0\n";
    auto parse=[](const std::string& text){std::istringstream in(text);return readObj(in);};
    auto rejected=[&](const std::string& text){
        try{parse(text);}catch(const std::runtime_error&){return true;}
        return false;
    };
    if(t=="triangle"){
        auto m=parse(verts+"f 1 2 3 # test\n");
        return !(m.vertices.size()==3 && m.faces.size()==1 && m.faces[0]==Face{0,1,2});
    }
    if(t=="indices")return !(rejected(verts+"f 0 2 3")&&rejected(verts+"f 1 2 4")&&rejected(verts+"f 1 1 3"));
    if(t=="extra")return !(rejected(verts+"f 1 2 3 4")&&rejected(verts+"f 1/3 2 3")&&rejected(verts+"o Group\nf 1 2 3"));
    if(t=="empty")return !(rejected("")&&rejected(verts));
    if(t=="coords")return !(rejected("v 1e9 0 0\n"+verts+"f 1 2 3")&&rejected("v 0 nan 0\n"+verts+"f 1 2 3"));
    return 2;
}
