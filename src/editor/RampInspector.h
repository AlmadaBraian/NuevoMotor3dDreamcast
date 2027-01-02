#pragma once
#include "scene/Scene.h"
#include <QScrollArea>
class QComboBox;
class QLineEdit;
class QPushButton;
class QLabel;
namespace en {
class Viewport;
class RampInspector final : public QScrollArea {
    Viewport& v;
    enum Field { AX, AZ, BX, BZ, StartY, Width, Bearing, CX, CZ, EndY, Length, Direction, Count };
    QLineEdit* fields[Count]{};
    QComboBox *startEdge,*endEdge,*height;
    QLabel *hint,*report;
    QPushButton* accept;
    struct Edge { Point a,b; };
    std::vector<Edge> edges;
    int highlighted=-1;
    std::optional<Edge> exactEnd;
    double finalHeight=2;
    bool ownHeight=false;
    void showValues(const Ring&);
    void edit(Field);
    void choose(int,int);
    void build(Point);
    void fail(QString);
    void sync();
public:
    explicit RampInspector(Viewport&);
    static void editExisting(Viewport&);
    static Ring ramp(Point,Point,double,bool* constructed=nullptr);
    std::optional<double> overrideHeight()const{return ownHeight?std::optional<double>(finalHeight):std::nullopt;}
    void begin();
    void highlight(QPainter&)const;
    void clear();
    void planeChanged(bool);
    void preview(Point);
    void click(Point);
    void back();
    void commit();
};
}
