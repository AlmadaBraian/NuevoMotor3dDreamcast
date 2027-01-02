// One GL surface and one shared scene. Only the editor camera and guides vary.
QRect Viewport::area(int i)const{
    auto r=QOpenGLWidget::rect();
    if(countViews_==1||enlarged_)return r;
    int x=int(r.width()*splitX_),y=int(r.height()*splitY_);
    if(i%2)r.setLeft(x);else r.setRight(x-1);
    if(countViews_==4){if(i>=2)r.setTop(y);else r.setBottom(y-1);}
    return r;
}
void Viewport::storePane(){
    auto& p=panes_[current_];
    p.camera=camera_;p.grid=grid_;p.axes=axes_;p.snap=snap_;
}
void Viewport::loadPane(int n){
    current_=n;auto& p=panes_[n];
    camera_=p.camera;grid_=p.grid;axes_=p.axes;snap_=p.snap;drawingStep_=snap_;
}
void Viewport::views(int count){
    if(dragging()||gesture_!=Gesture::Idle)return;
    storePane();
    if(count==0)enlarged_=!enlarged_;
    else{
        countViews_=count==4?4:count==2?2:1;
        if(active_>=countViews_)active_=0;
        enlarged_=false;
    }
    cursorPoint_.reset();loadPane(active_);emit viewChanged(camera_.mode());update();
}
QVariantMap Viewport::workspace(){
    storePane();QVariantList list;
    for(auto& p:panes_){
        QVariantList pose;for(float n:p.camera.values())pose<<n;
        list<<QVariantMap{{"pose",pose},{"mode",int(p.camera.mode())},{"grid",p.grid},{"axes",p.axes},
            {"snap",p.snap},{"level",p.level},{"pitch",p.pitch},{"layers",p.layers},{"style",p.style}};
    }
    return {{"views",list},{"count",countViews_},{"active",active_},{"x",splitX_},{"y",splitY_}};
}
void Viewport::restoreWorkspace(QVariantMap m){
    if(dragging()||gesture_!=Gesture::Idle)return;
    auto list=m["views"].toList();
    for(int i=0;i<4;i++){
        auto& p=panes_[i];p=Pane{};auto data=list.value(i).toMap();
        p.camera.setMode(View(qBound(0,data.value("mode",i).toInt(),3)));
        QList<float> values;for(auto v:data["pose"].toList())values<<v.toFloat();
        p.camera.restore(values);
        p.grid=data.value("grid",true).toBool();p.axes=data.value("axes",true).toBool();
        p.snap=qBound(0.f,data["snap"].toFloat(),100.f);
        p.level=qBound(-9999.,data["level"].toDouble(),9999.);
        p.pitch=qBound(.001,data.value("pitch",1).toDouble(),100.);
        p.layers=data.value("layers",31).toInt();p.style=qBound(0,data["style"].toInt(),2);
    }
    splitX_=qBound(.2,m.value("x",.5).toDouble(),.8);splitY_=qBound(.2,m.value("y",.5).toDouble(),.8);
    active_=qBound(0,m["active"].toInt(),3);loadPane(active_);views(m.value("count",1).toInt());
}
void Viewport::viewportGL(){
    auto r=area(current_);double d=devicePixelRatioF();
    int x=qRound(r.x()*d),y=qRound((QOpenGLWidget::height()-r.y()-r.height())*d);
    int w=qRound((r.right()+1)*d)-x,h=qRound((QOpenGLWidget::height()-r.y())*d)-y;
    glViewport(x,y,w,h);glEnable(GL_SCISSOR_TEST);glScissor(x,y,w,h);
}
void Viewport::clipPane(QPainter& p){
    p.translate(area(current_).topLeft());p.setClipRect(rect());
}
void Viewport::paintGL(){
    storePane();
    for(int i=0;i<countViews_;i++){
        if(enlarged_&&i!=active_)continue;
        loadPane(i);if(width()<2||height()<2)continue;
        viewportGL();paintPane();glDisable(GL_SCISSOR_TEST);
    }
    loadPane(active_);
    auto currentArea=area(active_);
    if(property("editorArea").toRect()!=currentArea)setProperty("editorArea",currentArea);
    if(countViews_>1||measuring_||property("viewControls").toBool()){
        glDisable(GL_SCISSOR_TEST);
        QPainter painter(this);
        QStringList labels={"Perspectiva","Superior XZ","Frontal XY","Lateral YZ"};
        for(int i=0;i<countViews_;i++){
            if(enlarged_&&i!=active_)continue;
            auto r=area(i);
            painter.setPen(QPen(i==active_?QColor("#59d6ef"):QColor("#53677e"),2));painter.drawRect(r.adjusted(1,1,-2,-2));
            auto title=labels.at(int(panes_[i].camera.mode()));
            if(property("viewControls").toBool()){
                title+=" · "+QStringList{"Texturizado","Sólido","Alámbrico"}.at(panes_[i].style)+" ▾";
            }
            if(i==active_&&measuring_)title+=" · "+distance_;
            auto tag=QRect(r.x()+4,r.y()+4,qMin(r.width()-8,painter.fontMetrics().horizontalAdvance(title)+20),23);
            painter.fillRect(tag,QColor("#101927"));painter.setPen(Qt::white);painter.drawText(tag,Qt::AlignCenter,title);
        }
    }
}
QVector3D Viewport::planePoint(QPointF p)const{
    auto inv=viewProjection().inverted();
    auto a=inv.map(QVector3D(2*p.x()/width()-1,1-2*p.y()/height(),-1));
    auto d=inv.map(QVector3D(2*p.x()/width()-1,1-2*p.y()/height(),1))-a;
    int axis=camera_.mode()==View::Front?2:camera_.mode()==View::Side?0:1;
    return a+d*((panes_[current_].level-a[axis])/d[axis]);
}
bool Viewport::route(QEvent* e){
    if(gameCamera||previewCamera)return false;
    auto type=e->type();
    bool mouse=type==QEvent::MouseMove||type==QEvent::MouseButtonPress||type==QEvent::MouseButtonRelease||type==QEvent::MouseButtonDblClick;
    QPointF pos;
    if(mouse||type==QEvent::Wheel)pos=static_cast<QSinglePointEvent*>(e)->position();
    else if(type==QEvent::DragMove||type==QEvent::Drop||type==QEvent::DragEnter)pos=static_cast<QDropEvent*>(e)->position();
    else return false;
    auto size=QOpenGLWidget::size();
    if(splitter_){
        if(type==QEvent::MouseButtonRelease)splitter_=0;
        else if(type==QEvent::MouseMove){
            if(splitter_&1)splitX_=qBound(.2,pos.x()/size.width(),.8);
            if(splitter_&2)splitY_=qBound(.2,pos.y()/size.height(),.8);
            update();
        }
        return true;
    }
    if(dragging()||gesture_!=Gesture::Idle)return false;
    bool left=mouse&&static_cast<QMouseEvent*>(e)->button()==Qt::LeftButton;
    if(left&&type==QEvent::MouseButtonPress&&!enlarged_&&countViews_>1){
        if(qAbs(pos.x()-splitX_*size.width())<=4)splitter_|=1;
        if(countViews_==4&&qAbs(pos.y()-splitY_*size.height())<=4)splitter_|=2;
        if(splitter_)return true;
    }
    // Crossing a sibling on the way to a menu must never retarget the command.
    if(type==QEvent::MouseMove&&!area(active_).contains(pos.toPoint())){
        if(cursorPoint_||cursor3_){cursorPoint_.reset();cursor3_.reset();update();}
        return true;
    }
    if(!enlarged_&&type!=QEvent::MouseMove&&type!=QEvent::MouseButtonRelease)
        for(int i=0;i<countViews_;i++)if(i!=active_&&area(i).contains(pos.toPoint())){
            storePane();active_=i;loadPane(i);cursorPoint_.reset();highlight(-1);
            emit viewChanged(camera_.mode());update();break;
        }
    auto local=pos-area(active_).topLeft();
    if(property("viewControls").toBool()&&type==QEvent::MouseButtonPress&&mouse&&
       ((static_cast<QMouseEvent*>(e)->button()==Qt::RightButton&&local.y()<28&&local.x()<200)||
        (left&&local.y()<28&&local.x()>=105&&local.x()<200))){
        if(auto m=window()->findChild<QMenu*>("paneControls"))m->popup(mapToGlobal(pos.toPoint()));
        return true;
    }
    if(countViews_>1&&local.y()<28&&local.x()<105&&left){
        if(type==QEvent::MouseButtonDblClick)views(0);
        return true;
    }
    if(measuring_&&left){
        if(type==QEvent::MouseButtonPress){
            auto point=planePoint(local);
            if(!std::isfinite(point.length()))return true;
            distance_=QString("(%1, %2, %3)").arg(point.x(),0,'f',2).arg(point.y(),0,'f',2).arg(point.z(),0,'f',2);
            if(ruler_){distance_+=QString(" · %1 m").arg((*ruler_-point).length(),0,'f',3);ruler_.reset();}
            else ruler_=point;
            update();
        }
        return true;
    }
    return false;
}
