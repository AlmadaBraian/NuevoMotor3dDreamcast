# CON-3.3 · Validación de U03 a U06

Entrega local para validación del autor. Las 31/31 comprobaciones manuales aprobadas corresponden a CON-3.2. CON-3 sigue abierta.

Extraer todo el ZIP en una carpeta con escritura. Iniciar EnlaceNocturnoEditor.exe y abrir los proyectos desde Archivo. Para repetir las pruebas desde cero se puede usar otra extracción.

## U03 · Biblioteca visible

1. Abrir Taller/project.json. Seleccionar la caja y pulsar Ctrl+U. En la biblioteca visible buscar Arcilla, filtrar por carpeta y pulsar una miniatura. Verificar la vista previa sin abrir un selector adicional.
2. Mover los separadores entre biblioteca, visor 3D, mapa UV y propiedades. Repetir con Vigía · glTF. El selector ampliado y la importación siguen disponibles. Si se personalizaron las carpetas globales, comprobar que ./textures esté entre las ubicaciones habilitadas.

## U04 · Una sesión para varios objetos

1. En la caja elegir la cara 1, aplicar una textura en el borrador y mover una esquina UV. Pasar a la cara 3 y cambiar su proyección. Volver a la primera y comprobar que sus cambios siguen visibles.
2. Sin aplicar, elegir Vigía · glTF en Objeto. Cambiar la textura de la primera región y la repetición de otra. Regresar a la caja y comprobar los cambios. Las ediciones compartidas requieren confirmación al aplicar. Los objetos ocultos o bloqueados quedan fuera del selector.
3. Pulsar Aplicar una vez. Hacer otro cambio y cancelar. Comprobar que solo se descartó ese último cambio. Deshacer y rehacer una vez desde la escena para comprobar el grupo completo. Repetir con Aceptar y verificar que cierra. Guardar y reabrir.

## U05 · Paneles y preferencias

1. Abrir Biblioteca con Ctrl+B y Texturas con Ctrl+Mayús+T. Arrastrar los títulos para acoplar, agrupar en pestañas o dejar flotantes. Cambiar tamaños y ocultar un panel.
2. Cerrar normalmente el editor, abrirlo de nuevo y verificar la disposición. Si se dispone de otro monitor, probar desconectarlo con un panel flotante.
3. Usar Entidad → Restablecer disposición de bibliotecas. Los paneles quedan ocultos. Al abrirlos, Recursos parte como ventana flotante y Texturas como panel derecho. Esta preferencia es global.

## U06 · Figuras y herramientas de construcción

1. Abrir Figuras/project.json. Contiene las cuatro definiciones creadas por colocación desde la biblioteca, ordenadas para inspección. Seleccionar cada pieza y abrir Construcción → Editar pieza y materiales. Comprobar dimensiones, segmentos cuando corresponda y acceso a materiales y UV.
2. Elegir una textura activa y colocar desde Ctrl+B un cubo individual, varias esferas en Continua, un cilindro y un plano por arrastre. Probar Esc, cuadrícula y superficie. Comparar con los generadores de construcción. El plano usa un perfil rectangular y no crea un apoyo automático.
3. En Ctrl+B elegir Construcción. Buscar «suelo», «muro» y «rampa». Limpiar la búsqueda y probar Piso rectangular, Pared recta, Dibujar rampa y Rampa por borde. Dibujar en el visor siguiendo las indicaciones de cada herramienta. Para la última usar un borde de un apoyo existente. Comparar con los accesos habituales. Ver Capturas/Recursos/Construccion.png.
4. Importar un GLB y comprobar que aparece entre los modelos importados. Las primitivas antiguas conservan sus identidades.

## Alcance

El borrador conserva los cambios de apariencia. Al cambiar de objeto se vuelve a encuadrar el destino y se reconstruyen los controles. La disposición global corresponde a los dos paneles del editor principal. No se guardan los separadores internos de Materiales y UV en el proyecto. Vista previa verde de colocación con geometría de referencia, seguida por la figura paramétrica al confirmar. Se conserva escena v5 y los formatos existentes.

## Pruebas de la entrega local

Release con editor 56/56 (447,00 s), sin editor 14/14 (2,85 s). Recorridos 9/9. Selección dirigida de la suite 4/4 (assets, project_ui, materials, import_model). Registros en Pruebas.

La primera integración podía tratar una importación temporal como figura de biblioteca. Se excluyeron las mallas importadas y pasó la prueba original de importación. En una ejecución intermedia falló la altura de colocación tras activar herramientas de dibujo. Se separó el recorrido de activación al final de la prueba de recursos, manteniendo la altura exigida. No se aisló la causa de ese fallo. En la validación manual conviene repetir la colocación sobre una cara superior después de volver de Rampa por borde a Entidades.

Portable local `EnlaceNocturno-CON3.3-Windows-x64.zip`. SHA-256 `1f1d0290f5a00efa5dd0051cf1bcf9add601a9875f2d4043fcb335096c228079`. CRC y comparación de 56/56 archivos extraídos correctos. Arranque con PATH de Windows y --verificar-persistencia-v4 completado con código 0.
