#include "mesh.hpp"
#include <QApplication>
#include <QWidget>
#include <QMouseEvent>
#include <QPainter>
#include <QFile>
#include <QMatrix4x4>
#include <QVector3D>
#include <QMessageBox>
#include <QLinearGradient>
#include <sstream>
#include <algorithm>
#include <cmath>

// Small teaching preview. Orthographic projection, flat shading and painter's
// algorithm only. Intersecting triangles can be ordered incorrectly.
class Preview final : public QWidget {
    Mesh mesh;
    QPointF last;
    float yaw=0, pitch=19;
    float zoom=1;
public:
    explicit Preview(Mesh m):mesh(std::move(m)){
        resize(880,610); setMinimumSize(540,400);
        setWindowTitle("OrbitLab  /  W01");
    }
    void mousePressEvent(QMouseEvent* ev) override {last=ev->position();}
    void mouseMoveEvent(QMouseEvent* ev) override {
        const auto d=ev->position()-last; last=ev->position();
        if(ev->buttons()&Qt::LeftButton){
            yaw+=float(d.x())*.45f;pitch+=float(d.y())*.45f;update();
        }
    }
    void wheelEvent(QWheelEvent* ev) override {
        zoom=std::clamp(zoom*(ev->angleDelta().y()>0?1.1f:.90909f),.3f,3.f);update();
    }
    void mouseDoubleClickEvent(QMouseEvent*) override {yaw=0;pitch=19;zoom=1;update();}
    void paintEvent(QPaintEvent*) override {
        QPainter g(this);g.setRenderHint(QPainter::Antialiasing);
        QLinearGradient bg(0,0,width(),height());bg.setColorAt(0,QColor("#10283c"));bg.setColorAt(1,QColor("#101626"));
        g.fillRect(rect(),bg);
        const float k=std::min(width()/4.35f,height()/3.4f)*zoom;
        QMatrix4x4 rot;rot.rotate(pitch,1,0,0);rot.rotate(yaw,0,1,0);
        struct Tile {QPolygonF pts; float depth; QColor color;};
        std::vector<Tile> tiles;tiles.reserve(mesh.faces.size());
        for(const auto& f:mesh.faces){
            QVector3D v[3];QPolygonF pts;
            for(int i=0;i<3;++i){
                const auto& a=mesh.vertices[f[i]];
                v[i]=rot.map(QVector3D(a.x,a.y,a.z));
                pts << QPointF(width()*.5+v[i].x()*k,height()*.5-v[i].y()*k);
            }
            const auto n=QVector3D::normal(v[0],v[1],v[2]);
            if(n.z() <= 0.f) continue; // closed sample meshes use outward winding
            const auto cen=(v[0]+v[1]+v[2])/3.f;
            // Demo palette based on unrotated geometry. No material parsing.
            auto a=mesh.vertices[f[0]];
            QColor base("#4fcabd");
            if(std::abs(a.y)>.70f && std::abs(a.x)>1.f)base=QColor("#f48469");
            else if(cen.length()>1.15f)base=QColor("#fbc474");
            const float light=std::max(0.f,QVector3D::dotProduct(n,QVector3D(-.45f,.73f,.52f)));
            QColor c=QColor::fromRgbF(std::min(1.f,base.redF()*(.32f+.79f*light)+.025f),
                std::min(1.f,base.greenF()*(.32f+.75f*light)+.03f),
                std::min(1.f,base.blueF()*(.37f+.7f*light)+.065f));
            tiles.push_back({pts,cen.z(),c});
        }
        std::sort(tiles.begin(),tiles.end(),[](const auto& a,const auto& b){return a.depth<b.depth;});
        for(const auto& t:tiles){g.setPen(QPen(t.color,.86));g.setBrush(t.color);g.drawPolygon(t.pts);}
        g.setPen(QColor("#e5f3f5"));g.setFont(QFont("Consolas",14,QFont::Bold));g.drawText(24,38,"ORBIT  /  01");
        g.setFont(QFont("Consolas",11));g.setPen(QColor("#a6ccdc"));
        g.drawText(24,62,QString("%1 vertices    %2 faces").arg(mesh.vertices.size()).arg(mesh.faces.size()));
        g.setFont(QFont("Microsoft YaHei UI",10));
        g.drawText(24,height()-24,QString::fromUtf8("左键旋转      滚轮缩放      双击复位"));
    }
};
int main(int argc,char** argv){
    QApplication app(argc,argv);
    const auto args=app.arguments();
    const bool snap=args.size()==3 && args[1]=="--snapshot";
    try{
        QFile obj(QApplication::applicationDirPath()+"/Orbit.obj");
        if(!obj.open(QIODevice::ReadOnly))throw std::runtime_error("Orbit.obj not found");
        std::istringstream input(obj.readAll().toStdString());
        Preview view(readObj(input));
        if(snap){
            if(QFile::exists(args[2]))return 3;
            QImage image(view.size(),QImage::Format_RGB32);
            view.render(&image);
            return image.save(args[2]) ? 0 : 2;
        }
        view.show();return app.exec();
    }catch(const std::exception& err){
        if(!snap)QMessageBox::critical(nullptr,"OrbitLab",err.what());
        return 1;
    }
}
