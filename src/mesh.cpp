#include "mesh.hpp"
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>
#include <locale>

Mesh readObj(std::istream& source) {
    Mesh m;
    std::string line;
    std::size_t n=0;
    while(std::getline(source,line)) {
        ++n;
        auto bad=[&](const std::string& why) {
            throw std::runtime_error("line "+std::to_string(n)+" / "+why);
        };
        if(line.size()>4096) bad("line too long");
        const auto comment=line.find('#');
        if(comment!=std::string::npos) line.resize(comment);
        std::istringstream row(line);
        row.imbue(std::locale::classic());
        std::string tag;
        if(!(row>>tag)) continue;
        if(tag=="v") {
            Vertex v{};
            auto coord=[&](float& x){
                std::string token;
                if(!(row>>token)) bad("missing coordinate");
                std::istringstream single(token);
                single.imbue(std::locale::classic());
                if(!(single>>x) || !single.eof() || !std::isfinite(x) || std::abs(x)>1e6)
                    bad("coordinate invalid or too large");
            };
            coord(v.x); coord(v.y); coord(v.z);
            if(m.vertices.size()>=2000000) bad("vertex limit");
            m.vertices.push_back(v);
        } else if(tag=="f") {
            Face face{};
            for(auto& idx:face){
                std::string digit; unsigned long long value=0;
                if(!(row>>digit)||digit.empty()) bad("missing index");
                for(char c:digit){
                    if(c<'0'||c>'9') bad("expected plain positive index");
                    value=value*10+(c-'0');
                    if(value>m.vertices.size()) bad("bad vertex reference");
                }
                if(value==0) bad("index starts at 1");
                idx=static_cast<std::uint32_t>(value-1);
            }
            if(face[0]==face[1]||face[1]==face[2]||face[2]==face[0]) bad("repeated index");
            if(m.faces.size()>=2000000) bad("face limit");
            m.faces.push_back(face);
        } else bad("only v and triangular f are supported");
        std::string extra;
        if(row>>extra) bad("unexpected field");
    }
    if(source.bad()) throw std::runtime_error("read error");
    if(m.faces.empty()) throw std::runtime_error("no triangles");
    return m;
}
