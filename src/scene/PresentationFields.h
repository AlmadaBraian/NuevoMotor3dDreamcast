#pragma once
#include "Presentation.h"
namespace en::show {
template<class F> void fields(Waypoint& v,F f){
    f("x",v.x,"X · m");f("y",v.y,"Y · m");f("z",v.z,"Z · m");
    f("yaw",v.yaw,"Giro °",-360,360);f("pitch",v.pitch,"Inclinación °",-90,90);
    f("lens",v.lens,"Campo ° o alto m",.1,2000);f("pause",v.pause,"Pausa s",0,3600);
    f("marker",v.marker,"Marca de evento");
}
template<class F> void fields(Path3D& v,F f){
    f("curve",v.curve,"Trayectoria","Segmentos rectos|Curva suave");
    f("closed",v.closed,"Forma","Abierta|Cerrada");
    f("repeat",v.repeat,"Repetición","Una vez|Repetir|Ida y vuelta");
    f("reverse",v.reverse,"Sentido","Normal|Inverso");
    f("ease",v.ease,"Avance","Uniforme|Acelerar y frenar|Acelerar|Frenar");
    f("duration",v.duration,"Duración s",.05,3600);
    f("speed",v.speed,"Velocidad m/s · 0 usa duración",0,500);
}
template<class F> void fields(PathBinding& v,F f){
    f("path",v.path,"Recorrido asignado","path");
    f("automatic",v.automatic,"Inicio","Desde F5|Automático|Según distancia al origen");
    f("manual",v.manual,"Control manual","Bloqueado|Permitido");
    f("aim",v.aim,"Orientación","De la cámara|Personaje|Entidad|Punto|Tangente|Por punto de control");
    f("entity",v.entity,"Entidad","entity");
    f("x",v.x,"Foco X m");f("y",v.y,"Foco Y m");f("z",v.z,"Foco Z m");
    f("optics",v.optics,"Óptica","De la cámara|Por punto de control");
    f("blocked",v.blocked,"Obstáculo","Continuar con límites|Pausar|Cancelar");
    f("interrupted",v.interrupted,"Al cambiar de cámara","Cancelar|Reanudar al volver");
}
template<class F> void fields(Shot& v,F f){
    f("camera",v.camera,"Cámara del plano","camera");f("path",v.path,"Recorrido del plano","path");
    f("seconds",v.seconds,"Duración del plano s",.05,3600);
    f("aim",v.aim,"Mirar hacia","Según cámara|Personaje|Entidad|Punto|Participante A|Participante B");
    f("entity",v.entity,"Objetivo","entity");f("x",v.x,"Punto X m");f("y",v.y,"Punto Y m");f("z",v.z,"Punto Z m");
}
template<class F> void fields(ContextSequence& v,F f){
    f("start",v.start,"Inicio simulado","Explícito|Diálogo|Habilidad|Interacción|Movimiento|Evento");
    f("end",v.end,"Final","Tiempo|Señal explícita tras último plano");
    f("priority",v.priority,"Prioridad",-10000,10000);
    f("controls",v.controls,"Controles","Conservar|Bloquear cámara|Bloquear ambos");
    f("skip",v.skip,"Omisión","Prohibida|Permitida");
    f("loss",v.loss,"Sin objetivo","Cancelar|Conservar orientación|Siguiente plano");
    f("interrupt",v.interrupt,"Interrupción","Esperar|Cancelar|Continuar con el tiempo");
    f("restore",v.restore,"Recuperación","Reevaluar|Anterior|Alternativa|Mantener última");
    f("recovery",v.recovery,"Alternativa","camera");
}
template<class F> void fields(ViewEffect& v,F f){
    f("type",v.type,"Tipo","Sacudida|Balanceo|Impulso|Pulso óptico");
    f("strength",v.strength,"Intensidad",0,100);f("limit",v.limit,"Máximo individual",0,100);
    f("hz",v.hz,"Frecuencia Hz",0,100);f("seconds",v.seconds,"Duración s",.05,3600);
    f("continuous",v.continuous,"Activación","Temporal|Continua");
    f("curve",v.curve,"Envolvente","Lineal|Suave|Cuadrática");
    f("attack",v.attack,"Entrada s",0,3600);f("release",v.release,"Recuperación s",0,3600);
    f("x",v.x,"Impulso X m",-100,100);f("y",v.y,"Impulso Y m",-100,100);f("z",v.z,"Impulso Z m",-100,100);
    f("yaw",v.yaw,"Giro °",-180,180);f("pitch",v.pitch,"Inclinación °",-180,180);f("roll",v.roll,"Balanceo °",-180,180);
    f("lens",v.lens,"Pulso óptico ° o m",-100,100);
    f("priority",v.priority,"Prioridad",-10000,10000);
    f("change",v.change,"Cambio de cámara","Transferir|Cancelar|Conservar en origen");
}
template<class F> void fields(Presentations& v,F f){
    f("maximum",v.maximum,"Máximo global de intensidad",0,100);
    f("mix",v.mix,"Combinación","Acumular|Máxima intensidad|Prioridad|Sustituir|Exclusivo|Cola");
}
}
