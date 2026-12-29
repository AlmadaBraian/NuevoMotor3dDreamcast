#include "CameraManager.h"

namespace en {
namespace {
QString plain(QString s){
    return s.toLower().normalized(QString::NormalizationForm_D)
        .remove(QRegularExpression("\\p{Mn}")).simplified();
}
QString explain(QString title,QWidget* w){
    QString key=plain(title), note=w->toolTip();
    static const QList<QPair<QString,QString>> notes={
        {"trayectoria","Une los puntos en orden mediante segmentos o una curva. El cierre agrega el regreso al primero."},
        {"recorrido asignado","Este vínculo pertenece a la cámara. Editar los puntos afecta a todas las cámaras vinculadas."},
        {"inicio simulado","En F5 elegí la señal correspondiente para solicitar esta secuencia."},
        {"avance","Distribuye el tiempo de desplazamiento de cada tramo. Las pausas se suman a la duración."},
        {"interrupcion","Decide cómo responde la presentación cuando pierde la prioridad."},
        {"intensidad","La amplitud efectiva respeta el máximo individual, el global y la reducción de F5."},
        {"envolvente","Forma de entrada y recuperación de la intensidad del efecto."},
        {"frecuencia","Número de ciclos por segundo. El impulso utiliza la envolvente."},
        {"recuperacion s","Tiempo de desaparición gradual al terminar o detener el efecto."},
        {"recentrado","Elegí cuándo vuelve la cámara tras desplazarla. Al mover requiere desplazamiento efectivo y permiso."},
        {"opacidad","0 es transparente y 1 es opaco. Se usa con el tratamiento Transparencia."},
        {"oclusion","Cambia el dibujo de obstáculos frente al objetivo. No modifica el movimiento."},
        {"distancia minima","Acercamiento máximo al foco ante un obstáculo, en metros."},
        {"distancia","Separación respecto del foco en metros. Los límites pueden reducirla."},
        {"inclinacion","Giro vertical en grados. Ajustá el ángulo y observá el encuadre."},
        {"prioridad","Interviene al coincidir solicitudes. En empate se aplica el criterio del proyecto."},
        {"zoom","Factor de acercamiento por entrada. Requiere permiso del modo activo."},
        {"proyeccion","Perspectiva usa el campo vertical. Ortográfica usa el alto del encuadre."},
        {"recorte","Solo se dibuja entre los planos cercano y lejano, en metros."},
        {"radio","Tamaño del volumen que se protege alrededor de la cámara."},
        {"objetivo","Elegí la referencia que sigue la cámara. Una referencia inválida requiere revisión."},
        {"desempate","Decide qué solicitud prevalece con igual prioridad."},
        {"retorno","Velocidad de recuperación de distancia. Cero recupera inmediatamente."},
        {"suavizar","Interpola el giro por pasos en lugar de aplicarlo de una vez."},
        {"espera","Tiempo antes del recentrado por inactividad."},
        {"conservar zoom","Al recentrar, mantiene el acercamiento elegido durante el juego."},
        {"campo vertical","Ángulo visible en perspectiva. Un ángulo mayor incluye más escena."},
        {"alto ortografico","Altura visible en metros. Al aumentarla se ve una zona mayor sin perspectiva."},
        {"altura relativa","Eleva o baja el foco respecto de la referencia de cámara."},
        {"orientacion y","Gira la vista horizontalmente alrededor del eje vertical."},
        {"comportamiento","Fija conserva el foco. Seguimiento y orbital permiten seguir un objetivo."},
        {"paso","Ángulo aplicado por cada pulsación de rotación incremental."},
        {"raton","Giro aplicado por píxel de arrastre durante la órbita."},
        {"velocidad","Determina cuánto cambia el valor por segundo."},
        {"duracion","Tiempo en segundos hasta completar el cambio de cámara."},
        {"proyeccion distinta","Alternativa al interpolar entre perspectivas incompatibles."},
        {"sin solucion","Respuesta cuando ninguna vista probada cumple todas las restricciones."},
        {"estrategia","Elige cómo buscar una vista admisible al detectar un obstáculo."},
        {"favorecer","Referencia visual que se intenta mantener visible ante una oclusión."},
        {"ocultar grupo","Oculta en esta vista los objetos con el identificador elegido."},
        {"visible en zona","Limita la visibilidad de este objeto a la región elegida."},
        {"referencia","Base desde la que se calculan las posiciones relativas."},
        {"personalizar entrada","Usa esta transición al entrar en la cámara salvo que exista una regla por origen."},
        {"activar seguimiento","Habilita ajustes de seguimiento y zonas muertas en seguimiento u órbita."},
        {"aplicar restricciones","Activa los ajustes de colisión, visibilidad y límites para esta cámara."}
    };
    for(auto& pair:notes)if(key.contains(pair.first)){note=pair.second;break;}
    if(auto spin=qobject_cast<QDoubleSpinBox*>(w))
        note+=QString(" Intervalo %1 a %2%3.").arg(spin->minimum()).arg(spin->maximum()).arg(spin->suffix());
    if(auto spin=qobject_cast<QSpinBox*>(w))
        note+=QString(" Intervalo %1 a %2%3.").arg(spin->minimum()).arg(spin->maximum()).arg(spin->suffix());
    if(auto box=qobject_cast<QComboBox*>(w);box&&box->count()<=7){
        QStringList options;
        for(int i=0;i<box->count();++i)options<<box->itemText(i);
        note+=" Opciones · "+options.join(" / ");
    }
    if(note.isEmpty()&&qobject_cast<QCheckBox*>(w))note="Marcá para activar esta opción. Desmarcá para desactivarla en el alcance indicado.";
    return title+" · "+note.trimmed();
}
struct Destination{
    QString title,scope,keys;
    QPointer<QWidget> field;
    QWidget* page;
    int section=-1;
    bool advanced=false;
    int item=-1;
};
}
void cameraManager(QDialog& dialog,QTabWidget* tabs,QVBoxLayout* outer,QDialogButtonBox* buttons,
                   QComboBox* selector,int localCount,bool project){
    dialog.setWindowTitle("Administrador de cámaras");
    auto header=new QHBoxLayout;
    outer->insertLayout(0,header);
    auto search=new QLineEdit;
    search->setObjectName("cameraSearch");search->setClearButtonEnabled(true);
    search->setPlaceholderText("Buscar propiedad o categoría…  Ctrl+F");
    header->addWidget(search,1);
    if(selector){
        selector->setObjectName("managedCamera");header->addWidget(new QLabel("Cámara de escena"));
        selector->setMaximumWidth(350);header->addWidget(selector,1);
    }else header->addWidget(new QLabel("Sin cámara editable · creá o desbloqueá una en la escena"));
    auto more=new QCheckBox("Avanzadas");more->setObjectName("advancedCamera");
    header->addWidget(more);
    auto shortcut=new QShortcut(QKeySequence::Find,&dialog);
    QObject::connect(shortcut,&QShortcut::activated,search,[=]{search->setFocus();search->selectAll();});
    auto row=selector?static_cast<QHBoxLayout*>(outer->itemAt(1)->layout()):new QHBoxLayout;
    if(!selector)outer->addLayout(row,1);
    row->removeWidget(tabs);
    auto nav=new QListWidget;nav->setObjectName("cameraNavigation");
    nav->setWordWrap(true);nav->setMinimumWidth(182);nav->setMaximumWidth(245);
    nav->setStyleSheet("QListWidget::item{padding:6px 4px;} QListWidget::item:selected{background:#365a84;color:white;}");
    row->insertWidget(0,nav);
    auto middle=new QVBoxLayout;row->insertLayout(1,middle,4);
    auto scope=new QLabel;scope->setWordWrap(true);scope->setObjectName("cameraScope");
    scope->setStyleSheet("color:#a6d6ff;font-weight:bold;");middle->addWidget(scope);
    auto area=new QScrollArea;area->setWidgetResizable(true);area->setMinimumWidth(310);
    tabs->tabBar()->hide();area->setWidget(tabs);middle->addWidget(area,1);
    tabs->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Ignored);
    auto panel=dialog.findChild<QWidget*>("managerPreview");
    auto fit=[=](int i){
        const bool local=localCount<0?i>=tabs->count()+localCount:i<localCount;
        if(panel)panel->setVisible(local||tabs->tabText(i)=="Visualización");
        tabs->setMinimumSize(tabs->widget(i)->minimumSizeHint()+QSize(6,6));
        area->horizontalScrollBar()->setValue(0);
        area->verticalScrollBar()->setValue(0);
    };
    QObject::connect(tabs,&QTabWidget::currentChanged,area,fit);
    fit(tabs->currentIndex());
    auto help=new QLabel;help->setObjectName("cameraHelp");help->setWordWrap(true);
    help->setMinimumHeight(42);help->setMaximumHeight(85);outer->addWidget(help);
    auto footer=new QHBoxLayout;outer->addLayout(footer);
    auto hint=new QLabel("Vista de cámara individual · simulación para seguimiento · F5 para entradas, activación y recuperación.");
    hint->setWordWrap(true);footer->addWidget(hint,1);footer->addWidget(buttons);
    auto entries=std::make_shared<QList<Destination>>();
    auto changed=[&dialog](bool local){
        dialog.setProperty("changed",true);
        if(local)dialog.setProperty("localEdit",true);
    };
    for(int i=0;i<tabs->count();++i){
        bool local=localCount<0?i>=tabs->count()+localCount:i<localCount;
        auto page=tabs->widget(i);
        QString name=tabs->tabText(i);
        QString owner=local?"Cámara":project?"Proyecto":"Sesión F5";
        if(name=="Plantillas")owner="Catálogo · instancias de escena";
        if(name=="Persistencia")owner=project?"Proyecto · políticas de F5":"Temporal · sin proyecto";
        if(name=="Recorridos")owner="Escena · vínculo por cámara";
        if(name=="Cámaras contextuales"||name=="Efectos")owner="Escena";
        if(name=="Asignación F5")owner="Escena · por modo";
        if(name=="Permisos"||name=="Restricciones"||name=="Entradas")owner+=" · por modo";
        if(name=="Exploración libre"||name=="Movimiento táctico")
            owner="Óptica temporal F5 sin asignación · controles "+QString(project?"del proyecto":"de sesión");
        auto add=[=](QString title,int section=-1,bool advanced=false,QString extra={}){
            entries->append({title,owner,plain(title+" "+extra),{},page,section,advanced});
        };
        if(name=="Plantillas")add(name,-1,false,"biblioteca recurso herencia versión historial actualizar personalización dependencia instancia vincular");
        else if(name=="Visualización")add(name,-1,false,"pantalla perfil resolución píxel aspecto encuadre recorte bandas CRT plataforma margen zona segura comparar");
        else if(name=="Persistencia")add(name,-1,false,"guardar recuperar estado partida preferencias jugador permisos sesión");
        else if(name=="Recorridos")add(name,-1,false,"ruta trayectoria curva puntos velocidad camino");
        else if(name=="Cámaras contextuales")add(name,-1,false,"secuencia diálogo habilidad interacción planos");
        else if(name=="Efectos")add(name,-1,false,"temblor sacudida impulso pulso balanceo");
        else if(name=="Encuadre")add("Encuadre y proyección",-1,false,"zoom óptica cámara");
        else if(name=="Asignación F5")add("General · asignación F5");
        else if(name=="Permisos")add("Controles y permisos");
        else if(name=="Entradas")add("Controles · entradas",-1,false,"teclas asignaciones");
        else if(name=="Seguimiento"){
            add("Seguimiento",0);add("Zonas muertas",1);add("Objetivos · recuperación",2,true);add("Objetivos · grupo",3);
        }else if(name=="Restricciones"){
            add("Colisiones",0,false,"pared obstáculo choque");add("Oclusión y visibilidad",1,false,"transparencia ocultación");
            add("Límites espaciales",2);add("Objetos y grupos",3,true);
        }else if(name=="Activación"){
            add("Activación y prioridades",-1,false,"desempate");
            if(local)add("Transiciones · cámara",-1,true,"fundido origen");
        }else if(name=="Transición")add("Transiciones",-1,false,"fundido");
        else add("General · "+name,-1,true);
        if(name=="Plantillas")continue;
        for(auto w:page->findChildren<QWidget*>()){
            if(auto spin=qobject_cast<QDoubleSpinBox*>(w))QObject::connect(spin,&QDoubleSpinBox::valueChanged,page,[=]{changed(local);});
            if(auto spin=qobject_cast<QSpinBox*>(w))QObject::connect(spin,&QSpinBox::valueChanged,page,[=]{changed(local);});
            if(auto box=qobject_cast<QComboBox*>(w))QObject::connect(box,&QComboBox::currentIndexChanged,page,[=]{changed(local);});
            if(auto check=qobject_cast<QCheckBox*>(w))QObject::connect(check,&QCheckBox::toggled,page,[=]{changed(local);});
            if(auto b=qobject_cast<QPushButton*>(w))QObject::connect(b,&QPushButton::clicked,page,[=]{changed(local);});
            if(auto tree=qobject_cast<QTreeWidget*>(w))QObject::connect(tree,&QTreeWidget::itemChanged,page,[=]{changed(local);});
        }
    }
    std::stable_sort(entries->begin(),entries->end(),[](auto& a,auto& b){
        return a.scope.startsWith("Cámara")&&!b.scope.startsWith("Cámara");
    });
    const int categories=entries->size();
    auto index=[=]{
        entries->resize(categories);
        for(int i=0;i<categories;i++){
            Destination base=entries->at(i);
            QWidget* root=base.page;
            auto sections=root->findChild<QTabWidget*>();
            QList<QWidget*> roots{root};
            if(base.section>=0){
                roots.clear();
                if(qobject_cast<QTabWidget*>(sections->widget(0))){
                    for(int m=0;m<sections->count();++m)
                        roots<<qobject_cast<QTabWidget*>(sections->widget(m))->widget(base.section);
                }else roots<<sections->widget(base.section);
            }
            for(auto sub:roots){
                auto put=[&](QString label,QWidget* field,int item=-1){
                    if(label.isEmpty()||!field)return;
                    Destination d=base;
                    d.field=field;d.item=item;
                    d.title=label;
                    d.scope=base.title+" · "+base.scope;
                    if(roots.size()==2)d.scope+=sub==roots.first()?" · Exploración":" · Táctica";
                    d.keys=plain(label+" "+d.scope);
                    if(auto card=field->parentWidget();card&&qobject_cast<QStackedWidget*>(card->parentWidget())){
                        auto stack=qobject_cast<QStackedWidget*>(card->parentWidget());
                        if(!qobject_cast<QTabWidget*>(stack->parentWidget()))
                            if(auto objects=stack->parentWidget()->findChild<QComboBox*>(QString(),Qt::FindDirectChildrenOnly)){
                                d.scope+=" · "+objects->itemText(stack->indexOf(card));
                                d.keys+=" "+plain(d.scope);
                            }
                    }
                    if(plain(label)=="oclusion")d.keys+=" transparencia ocultar silueta recorte";
                    if(plain(label)=="recentrado")d.keys+=" volver centrar recuperar retorno";
                    if(plain(label).contains("inclinacion"))d.keys+=" angulo vertical";
                    if(plain(label).contains("distancia"))d.keys+=" zoom cercania";
                    if(item<0&&field->property("managerHelp").isNull()){
                        auto description=explain(label,field);
                        field->setProperty("managerHelp",description);
                        field->setToolTip(description);
                    }
                    entries->append(d);
                };
                for(auto form:sub->findChildren<QFormLayout*>()){
                    for(int n=0;n<form->rowCount();++n){
                        auto l=form->itemAt(n,QFormLayout::LabelRole);
                        auto v=form->itemAt(n,QFormLayout::FieldRole);
                        auto label=l?qobject_cast<QLabel*>(l->widget()):nullptr;
                        if(label&&v)put(label->text(),v->widget());
                    }
                }
                for(auto b:sub->findChildren<QAbstractButton*>())
                    if(qobject_cast<QCheckBox*>(b)||qobject_cast<QPushButton*>(b))put(b->text(),b);
                for(auto tree:sub->findChildren<QTreeWidget*>())
                    for(int n=0;n<tree->topLevelItemCount();n++)put(tree->topLevelItem(n)->text(0),tree,n);
            }
        }
    };
    auto go=[=](QListWidgetItem* rowItem){
        if(!rowItem)return;
        auto d=entries->at(rowItem->data(Qt::UserRole).toInt());
        if(d.advanced){QSignalBlocker block(more);more->setChecked(true);}
        tabs->setCurrentWidget(d.page);

        auto inner=d.page->findChild<QTabWidget*>();
        if(d.section>=0){
            if(qobject_cast<QTabWidget*>(inner->widget(0))){
                if(d.field)inner->setCurrentIndex(inner->widget(1)->isAncestorOf(d.field)?1:0);
                inner=qobject_cast<QTabWidget*>(inner->currentWidget());
            }
            inner->setCurrentIndex(d.section);
        }
        scope->setText(d.scope+"  /  "+d.title);
        QWidget* field=d.field;
        if(!field&&d.title=="Transiciones · cámara")
            for(auto b:d.page->findChildren<QCheckBox*>())if(b->text().startsWith("Personalizar"))field=b;
        if(!field)field=d.page;
        QString note=field->property("managerHelp").toString();
        if(note.isEmpty())note="Seleccioná una propiedad para consultar su ayuda. Ctrl+F también busca en las opciones avanzadas.";
        if(inner&&!inner->isEnabled())note="Activá la casilla superior para editar esta sección. "+note;
        help->setText(note);
        if(d.item>=0){
            auto tree=qobject_cast<QTreeWidget*>(field);
            tree->setCurrentItem(tree->topLevelItem(d.item));
        }
        if(field!=d.page){
            for(auto p=field->parentWidget();p&&p!=d.page;p=p->parentWidget()){
                if(auto stack=qobject_cast<QStackedWidget*>(p->parentWidget());stack&&
                   !qobject_cast<QTabWidget*>(stack->parentWidget())){
                    if(auto combo=stack->parentWidget()->findChild<QComboBox*>(QString(),Qt::FindDirectChildrenOnly))
                        combo->setCurrentIndex(stack->indexOf(p));
                }
            }
            field->setFocus(Qt::OtherFocusReason);
            QTimer::singleShot(0,field,[field]{
                for(auto p=field->parentWidget();p;p=p->parentWidget())
                    if(auto scroll=qobject_cast<QScrollArea*>(p))scroll->ensureWidgetVisible(field,20,22);
            });
        }else area->horizontalScrollBar()->setValue(0);
    };
    auto filter=[=]{
        auto term=plain(search->text());
        if(!term.isEmpty())index();
        nav->clear();
        for(int i=0;i<entries->size();++i){
            auto& d=entries->at(i);
            if(term.isEmpty()?(i>=categories||(d.advanced&&!more->isChecked())):!d.keys.contains(term))continue;
            auto item=new QListWidgetItem(d.title+"\n"+d.scope,nav);
            item->setData(Qt::UserRole,i);
            if(term.isEmpty()&&d.page==tabs->currentWidget()&&!nav->currentItem())nav->setCurrentItem(item);
        }
        if(!nav->count())help->setText("Sin coincidencias. Probá otra palabra o borrá la búsqueda.");
    };
    for(auto w:tabs->findChildren<QCheckBox*>())if(w->objectName()=="useGuard"||w->text().startsWith("Activar seguimiento")){
        w->setToolTip(explain(w->text(),w));
        w->setProperty("managerHelp",w->toolTip());
    }
    for(auto inner:tabs->findChildren<QTabWidget*>()){
        QObject::connect(inner,&QTabWidget::currentChanged,scope,[=](int){
            auto page=tabs->currentWidget();
            if(!page->isAncestorOf(inner))return;
            auto tab=page->findChild<QTabWidget*>();
            auto mode=qobject_cast<QTabWidget*>(tab->currentWidget());
            auto section=mode?mode:tab;
            for(int j=0;j<categories;j++){
                auto& d=entries->at(j);
                if(d.page!=page||d.section!=section->currentIndex())continue;
                scope->setText(d.scope+" / "+d.title+(mode?" · "+tab->tabText(tab->currentIndex()):QString()));
                help->setText("Seleccioná una propiedad para consultar su ayuda.");
                QSignalBlocker block(nav);
                nav->clearSelection();
                for(int k=0;k<nav->count();k++)
                    if(nav->item(k)->data(Qt::UserRole).toInt()==j)nav->setCurrentRow(k);
                break;
            }
        });
    }
    index();filter();go(nav->currentItem());
    QObject::connect(search,&QLineEdit::textChanged,nav,filter);
    QObject::connect(more,&QCheckBox::toggled,nav,filter);
    QObject::connect(nav,&QListWidget::itemClicked,nav,go);
    QObject::connect(nav,&QListWidget::currentItemChanged,nav,[=](QListWidgetItem* i){
        if(nav->hasFocus()&&search->text().isEmpty())go(i);
    });
    QObject::connect(nav,&QListWidget::itemActivated,nav,go);
    QObject::connect(search,&QLineEdit::returnPressed,nav,[=]{if(nav->count())go(nav->item(0));});
    for(auto b:dialog.findChildren<QPushButton*>()){b->setAutoDefault(false);b->setDefault(false);}
    QObject::connect(qApp,&QApplication::focusChanged,help,[=](QWidget*,QWidget* w){
        if(!w||!tabs->isAncestorOf(w))return;
        auto text=w->property("managerHelp").toString();
        if(!text.isEmpty())help->setText(text);
    });
    dialog.resize(QSize(selector?1250:1060,755).boundedTo(dialog.screen()->availableGeometry().size()-QSize(40,70)));
}
}
