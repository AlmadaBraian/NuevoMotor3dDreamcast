    auto v=viewport_;
    auto menu=findChild<QMenu*>("viewMenu");
    auto bar=findChild<QToolBar*>("spatialTools");
    auto editGroup=findChild<QMenu*>("spatialEdit");
    for(auto title:{"Objeto","Vértices","Bordes","Caras","Anclar por puntos…","Anclar","Ajuste","Mover","Rotar","Escalar","Convertir a geometría editable…"}){
        for(auto a:findChildren<QAction*>())if(a->text()==title){
            editGroup->addAction(a);
            if(!editGroup->defaultAction())editGroup->setDefaultAction(a);
            break;
        }
    }
    menu->addSeparator();
    menu->addAction(bar->toggleViewAction());
    auto position=menu->addMenu("Posición de la barra");
    auto orient=[this,bar](bool vertical){
        if(bar->isFloating()){bar->setOrientation(vertical?Qt::Vertical:Qt::Horizontal);bar->adjustSize();}
        else addToolBar(vertical?Qt::LeftToolBarArea:Qt::TopToolBarArea,bar);
        bar->show();
    };
    position->addAction("Horizontal",this,[orient]{orient(false);})->setObjectName("barHorizontal");
    position->addAction("Vertical",this,[orient]{orient(true);})->setObjectName("barVertical");
    auto resetBar=[this,bar]{
        removeToolBar(bar);addToolBarBreak();addToolBar(Qt::TopToolBarArea,bar);bar->show();
    };
    position->addAction("Restablecer barra",this,resetBar)->setObjectName("barDefault");
    tacticalDock->toggleViewAction()->setText("Panel de cuadrícula táctica");
    for(auto dock:{treeDock,inspectorDock,tacticalDock})menu->addAction(dock->toggleViewAction());
    menu->addAction(findChild<QAction*>("resourcesAction"));
    auto textureDock=findChild<QDockWidget*>("texturePanel");
    menu->addAction(textureDock->toggleViewAction());
    menu->addAction(findChild<QAction*>("resetLibraries"));
    auto windows=menu->addMenu("Distribución");
    for(int n:{1,2,4}){
        auto action=windows->addAction(n==1?"Una vista":n==2?"Dos vistas":"Cuatro vistas",this,[v,n]{v->views(n);});
        action->setObjectName("views"+QString::number(n));
    }
    windows->addAction("Maximizar o restaurar vista",QKeySequence("Ctrl+Space"),this,[v]{v->views(0);});
    auto display=menu->addMenu("Vista activa");
    display->setObjectName("paneControls");v->setProperty("viewControls",true);
    for(auto key:{"framePane","resetPane","grid","axes"})display->addAction(findChild<QAction*>(key));
    display->addSeparator();
    auto styles=new QActionGroup(display);
    for(auto label:{"Texturizado","Sólido","Alámbrico"}){
        auto a=display->addAction(label);a->setCheckable(true);styles->addAction(a);
        connect(a,&QAction::triggered,v,[=]{v->panes_[v->active_].style=styles->actions().indexOf(a);v->update();});
    }
    display->addSeparator();
    QList<QAction*> layers;
    int bit=1;
    for(auto label:{"Geometría visual","Superficies de movimiento","Restricciones","Cuadrícula táctica","Guías de cámaras"}){
        auto a=display->addAction(bit==8?"Capa de cuadrícula táctica":label);a->setCheckable(true);layers<<a;
        if(bit==8)a->setToolTip("Requiere casillas generadas y Mostrar en el panel táctico");
        connect(a,&QAction::triggered,v,[=](bool on){
            auto& mask=v->panes_[v->active_].layers;mask=on?mask|bit:mask&~bit;v->update();
        });
        bit*=2;
    }
    auto sync=[=]{
        auto& p=v->panes_[v->active_];
        styles->actions()[p.style]->setChecked(true);
        auto field=findChild<QDoubleSpinBox*>("interval");
        field->setVisible(v->snap_>0);
        for(int i=0;i<layers.size();i++)layers[i]->setChecked(p.layers&(1<<i));
        for(QString key:{"grid","axes","snap"}){
            auto a=findChild<QAction*>(key);QSignalBlocker block(a);
            a->setChecked(key=="grid"?v->grid_:key=="axes"?v->axes_:v->snap_>0);
        }
        auto box=findChild<QDoubleSpinBox*>("interval");QSignalBlocker block(box);
        box->setValue(v->snap_?v->snap_:p.pitch);
    };
    connect(v,&Viewport::viewChanged,this,sync);
    connect(display,&QMenu::aboutToShow,this,sync);
    display->addAction("Plano y separación…",this,[=]{
        auto& p=v->panes_[v->active_];
        QDialog dialog(this);dialog.setWindowTitle("Cuadrícula de construcción");
        QFormLayout form(&dialog);QDoubleSpinBox height,spacing;
        height.setRange(-9999,9999);height.setDecimals(3);height.setValue(p.level);
        spacing.setRange(.01,100);spacing.setValue(v->snap_?v->snap_:p.pitch);
        auto mode=v->camera_.mode();
        form.addRow(mode==View::Front?"XY · Z fija (m)":mode==View::Side?"YZ · X fija (m)":"XZ · Y fija (m)",&height);
        form.addRow("Separación (m)",&spacing);
        form.addRow(new QLabel("El dibujo por nivel y la colocación en superficie\nusan sus propias referencias."));
        QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
        form.addRow(&buttons);connect(&buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
        connect(&buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        if(dialog.exec()){
            p.level=height.value();p.pitch=spacing.value();
            findChild<QDoubleSpinBox*>("interval")->setValue(p.pitch);v->update();
        }
    });
    auto ruler=display->addAction("Medir en el plano · dos clics");ruler->setCheckable(true);
    connect(ruler,&QAction::toggled,v,[v](bool on){v->measuring_=on;v->ruler_.reset();v->distance_="Elegí dos puntos";v->update();});
    auto spaces=menu->addMenu("Espacios de trabajo");
    auto preset=[=](int index){
        if(v->dragging())return;
        panels::reset(*this);resetBar();
        for(auto d:{treeDock,inspectorDock,tacticalDock}){
            d->setFloating(false);addDockWidget(d==treeDock?Qt::LeftDockWidgetArea:Qt::RightDockWidgetArea,d);
            d->setVisible(d!=tacticalDock);
        }
        resizeDocks({treeDock,inspectorDock},{210,302},Qt::Horizontal);
        v->restoreWorkspace({{"count",index==3?4:index==0?1:2}});
        if(index==1){openLibrary();auto d=findChild<QDockWidget*>("library");d->setFloating(false);tabifyDockWidget(treeDock,d);d->raise();}
        if(index==2){textureDock->show();tabifyDockWidget(inspectorDock,textureDock);textureDock->raise();}
        if(index==3){v->panes_[1].style=2;v->panes_[2].style=1;}
        if(index==4){ensureTactical();tacticalDock->show();tabifyDockWidget(inspectorDock,tacticalDock);tacticalDock->raise();}
    };
    int index=0;
    for(auto name:{"Restablecer disposición predeterminada","Construcción","Decoración","Edición geométrica","Jugabilidad"}){
        auto a=spaces->addAction(name,this,[=]{preset(index);});
        a->setObjectName("preset"+QString::number(index++));
    }
    spaces->addSeparator();
    spaces->addAction("Guardar disposición como…",this,[this,v]{
        auto name=QInputDialog::getText(this,"Guardar disposición","Nombre").trimmed();
        if(name.isEmpty())return;
        auto prefs=panels::preferences();auto items=prefs.value("custom01").toMap();
        items[name]=QVariantMap{{"docks",saveState(33)},{"views",v->workspace()},{"resources",bool(library_)}};
        prefs.setValue("custom01",items);
    })->setObjectName("saveSpace");
    spaces->addAction("Recuperar disposición…",this,[this,v]{
        auto items=panels::preferences().value("custom01").toMap();
        if(items.isEmpty()){statusBar()->showMessage("Todavía no hay disposiciones guardadas",4000);return;}
        auto name=QInputDialog::getItem(this,"Recuperar disposición","Nombre",items.keys(),0,false);
        if(name.isEmpty()||v->dragging())return;
        auto item=items[name].toMap();
        if(item["resources"].toBool()&&!library_){openLibrary();library_->hide();}
        if(!item["resources"].toBool()&&library_)library_->hide();
        panels::restore(*this,item["docks"].toByteArray());v->restoreWorkspace(item["views"].toMap());
    })->setObjectName("loadSpace");
    auto views01=panels::preferences().value("views01").toMap();
    if(!views01.isEmpty())v->restoreWorkspace(views01);
