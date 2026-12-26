# Enlace Nocturno · Incorporación documental de A-143

21 de diciembre de 2026 · Preparación del cierre de 7D.2

## 1. Resumen ejecutivo

Se incorporó **A-143 — Cuadrícula táctica multinivel** en los seis documentos oficiales. Se cotejaron 136 reglas originales y 81 complementarias en [217 entradas individuales](TRAZABILIDAD_A143.md). H01–H04 tienen resolución aprobada. H13 continúa abierto. Se recomienda someter el cierre documental al autor. El cierre formal y la autorización para iniciar 7D.3 son decisiones separadas y pendientes.

## 2. Estado inicial del repositorio

Directorio efectivo `C:\DreamSDK2025\DreamSDK\home\54117\Interfaz_grafica_windows`. Rama `Interfaz_grafica`. HEAD 4f8f43faa009b13eedce9dc003920d32b051b49f, idéntico al de la auditoría. Sin diferencias preparadas, sin modificaciones rastreadas y con las únicas dos entradas siguientes en git status --short -uall.

    ?? AUDITORIA_CONSISTENCIA_7D2.md
    ?? DECISIONES_TECNICAS_7D2.md

Los tres entregables no existían. SHA-256 del índice 4570e5292831838d09fd829beff3466389ba91181cc25895525ced3244ca4851. Se desactivaron bloqueos opcionales y se acotó safe.directory al comando y ruta actuales, sin configurar Git globalmente. Se copiaron los seis documentos fuera del workspace y se comprobaron sus huellas antes de editar.

## 3. Inventario de lectura

Lectura completa de las fuentes UTF-8 con comprobación de longitud entre texto leído y salida recibida. La siguiente tabla identifica el estado de entrada. Los seis originales se midieron antes de su actualización. Las referencias de 7B y 7C se contrastaron con A-138 a A-142, PE-01 a PE-10 y las decisiones 7C-01 a 06. El informe de 7D.1 aporta alternativas históricas, sin prevalecer sobre aprobaciones posteriores.

|Archivo de entrada|Bytes|SHA-256|
|---|---:|---|
|DECISIONES_TECNICAS_7D2.md|16336|4100e8959b7de7a411c5a0d69c5473197d13e86b8e1809a9d88e68d404a34de8|
|AUDITORIA_CONSISTENCIA_7D2.md|58614|769295de1863bbcbe546f944468d2c45f4efdb333cb4c28007d9aeb0fd4ba21f|
|C:/Users/54117/Downloads/RESOLUCIONES_COMPLEMENTARIAS_7D2.md|10504|77bc03fe360f149483ebde7e4de99b5c8d73289768dd6d5f42b7d76d5177f3ec|
|README.md|17511|12a46bf7018bd0e835266b57c5344989a79869b941ceb7c475a58901b527a40c|
|docs/ARCHITECTURE.md|117743|fd3d40e898adcfaf3c67351a4dd866bb99d116d3dc954f0aeae58a303c926c0f|
|docs/PROJECT_FORMAT.md|222320|6721dbfdff04dde3153d7656b89591936eb08cfa6edefcf6de2263c26dacf2f3|
|docs/ROADMAP.md|54679|8f66fd3483a68cffbfb75fc53ca2a4599e95e2ddd7a946c2e4ac77bdc12e86a9|
|docs/SCENE_MODEL.md|58150|a8e0f93d8c7a617b6093c1d7bc626947bef0cf96a9788f63a25962927a85e6ab|
|docs/TECHNICAL_DECISIONS.md|131051|283dc3b8d0d8321b2a39a94a5595128156b9ef1236ca147f9d05c19f5b69469b|
|PROTOTIPO.md|32259|45df9e555cb5853e2788af0c0fa1ad6ae95c19a913e64f8a0788910e55ea6c61|
|INFORME_ETAPA7D1.md|48466|5b4a4f9860ba63042adf5db4fad64ca60d0d0cd580c973ee0e6ad6b41c120710|
|INFORME_CIERRE_ETAPA7C.md|5393|152b795b24a6f91aa35c1e3e4c0c8b2ee63665fa4f497c9e293c47b149e71ae4|
|INFORME_ETAPA7C1.md|10201|df2376476d4753cadc1ebcd08e5968bcbcf6bbf47ca36b06daf354d45bb948f6|
|INFORME_CIERRE_ETAPA7B.md|4697|c8af7b766db51b576fc8b69dc3ba23c54b1f8da66e943ebd6a33bc87be1e8dae|

## 4. Integridad del complemento

RESOLUCIONES_COMPLEMENTARIAS_7D2.md se leyó desde Descargas. Los 10.504 bytes y SHA-256 77bc03fe360f149483ebde7e4de99b5c8d73289768dd6d5f42b7d76d5177f3ec coinciden exactamente con la referencia del autor. No se requirió normalizar finales de línea ni codificación para validar el archivo. Se comprobaron alternativa, ordinales consecutivos y distribución de los cuatro apartados frente a la autorización.

## 5. Registro de A-143

Se comprobó la disponibilidad del identificador antes de editar. [A-143](docs/TECHNICAL_DECISIONS.md#a-143--cuadrícula-táctica-multinivel) figura una vez en el registro y tiene una sección normativa con 16 apartados. Las cuatro resoluciones conservan sus identificadores H y solo prevalecen en los aspectos que precisan. Se conserva la regla original junto con el refinamiento. En particular la formulación inicial de herencia o configuración propia se amplía a tres modos. Las alternativas aprobadas no convierten muestras de ensayo, algoritmos posibles o referencias de hardware en garantías.

## 6. Distribución del contenido

|Documento|Cambio y enlace de revisión|
|---|---|
|[README](README.md)|Estado ejecutivo, superficie compartida, configuración, derivación y alcance. Sin instrucciones de herramientas futuras.|
|[ARCHITECTURE](docs/ARCHITECTURE.md#generación-táctica-de-a-143)|Límites del núcleo neutral, identidad y continuidad, ciclo de invalidación, consulta dispersa y publicación conjunta.|
|[PROJECT_FORMAT](docs/PROJECT_FORMAT.md#persistencia-táctica-de-a-143)|Matriz de modos y versiones, persistencia de evidencia, restricciones, compatibilidad y recuperación. Se distingue el contrato lógico del formato todavía efectivo.|
|[SCENE_MODEL](docs/SCENE_MODEL.md#geometría-táctica-de-a-143)|Marco X/Z, giro, centro y altura, área proyectada, componentes, exclusiones e identidad.|
|[TECHNICAL_DECISIONS](docs/TECHNICAL_DECISIONS.md#a-143--cuadrícula-táctica-multinivel)|Registro, reglas completas, notas de aceptación, precedencia y pendientes.|
|[ROADMAP](docs/ROADMAP.md#7d--cuadrícula-táctica-multinivel)|Estado de 7D.2, secuencia 7D.3–5, pruebas y frontera de persistencia. Se distingue del itinerario arquitectónico.|

## 7. Cobertura de las decisiones originales

La matriz numera las viñetas de 01–06 por orden de aparición y preserva los ordinales explícitos de 07–12. Se cotejaron además las ocho aclaraciones y criterios no enumerados. No se contaron encabezados ni advertencias de procedencia como reglas.

|Contrato y alternativa|Reglas|Líneas de origen|Resultado|
|---|---:|---|---|
|[7D-01 · Configuración y herencia (A)](docs/TECHNICAL_DECISIONS.md#7d-01)|4|6–9|4/4|
|[7D-02 · Coordenadas e índices (A)](docs/TECHNICAL_DECISIONS.md#7d-02)|5|12–16|5/5|
|[7D-03 · Cobertura (A)](docs/TECHNICAL_DECISIONS.md#7d-03)|5|19–23|5/5|
|[7D-04 · Bordes (B)](docs/TECHNICAL_DECISIONS.md#7d-04)|3|26–28|3/3|
|[7D-05 · Fragmentos (A)](docs/TECHNICAL_DECISIONS.md#7d-05)|4|31–34|4/4|
|[7D-06 · Exclusiones (C)](docs/TECHNICAL_DECISIONS.md#7d-06)|5|37–41|5/5|
|[7D-07 · Precisión y algoritmos (D)](docs/TECHNICAL_DECISIONS.md#7d-07)|15|44–58|15/15|
|[7D-08 · Identidad y referencias (A)](docs/TECHNICAL_DECISIONS.md#7d-08)|15|63–77|15/15|
|[7D-09 · Estructuras y regeneración (D)](docs/TECHNICAL_DECISIONS.md#7d-09)|18|82–99|18/18|
|[7D-10 · Persistencia (B)](docs/TECHNICAL_DECISIONS.md#7d-10)|20|104–123|20/20|
|[7D-11 · Herramientas visuales (C)](docs/TECHNICAL_DECISIONS.md#7d-11)|22|128–149|22/22|
|[7D-12 · Alcance y aceptación (C)](docs/TECHNICAL_DECISIONS.md#7d-12)|20|154–173|20/20|

Total original de 136 reglas. Cada una tiene destino, relación, refinamiento cuando corresponde y estados documental, funcional y de verificación.

## 8. Cobertura complementaria

|Resolución y alternativa|Reglas|Líneas de origen|Resultado|
|---|---:|---|---|
|[H01 · Ausencia de configuración general y comportamiento de la herencia (B)](docs/TECHNICAL_DECISIONS.md#h01)|19|11–29|19/19|
|[H02 · Continuidad de identidad de casillas que desaparecen y reaparecen (C)](docs/TECHNICAL_DECISIONS.md#h02)|20|35–54|20/20|
|[H03 · Componentes conectados mediante contactos lineales (B)](docs/TECHNICAL_DECISIONS.md#h03)|18|60–77|18/18|
|[H04 · Autoría de exclusiones superpuestas (B)](docs/TECHNICAL_DECISIONS.md#h04)|24|83–106|24/24|

Total complementario de 81 reglas. El cotejo individual se hizo contra el texto completo de las reglas, incluidas las verificaciones futuras. Se comprobaron los siguientes puntos de intersección.

- H01 B precisa 7D-01/10. Base opcional, modo heredado sin resolver frente a desactivación explícita, coexistencia de versiones y ausencia de escritura automática. La base ausente no convierte al proyecto anterior en uno recién creado.
- H02 C precisa 7D-08/09. La misma clave es necesaria pero no suficiente. Preservar evidencia tras reapertura y revisar sin reasignación cuando no se demuestre continuidad. Distinguir recuperación de compatibilidad.
- H03 B precisa 7D-04/05/07. Continuidad bidimensional sin unir por puntos ni puentes de anchura nula. Los bordes compartidos dentro de área continua y las costuras artificiales no dividen el apoyo. La cantidad de componentes no decide la validez del centro.
- H04 B precisa 7D-06/07. Se amplía la autoría real, pendiente de implementación, con identidades independientes. P es el apoyo recortado sin huecos. R es la intersección de P con la unión de exclusiones. Solo P decide cobertura. Los solapes, incluso con huecos, no autorizan solapar huecos entre sí ni extender regiones al exterior.

## 9. Revisión de los quince hallazgos

Se conserva la clasificación de la sección 15 de AUDITORIA_CONSISTENCIA_7D2.md. D designa DECISIONES_TECNICAS_7D2.md. C1–C9 y las referencias de sección en la evidencia remiten a la auditoría estática original. Las etapas de la última columna son propuestas de tratamiento, sin autorización de ejecución.

|ID|Clasificación original|Estado contractual actualizado|Implementación|Evidencia disponible|Pendiente vinculado|Tratamiento|
|---|---|---|---|---|---|---|
|H01|Ambigüedad contractual|Resuelto B, base opcional y tres modos|Falta resolver modos y versiones|D 6–9,109–113,125 y H01 de A-143|P-163/164|7D.3–4|
|H02|Ambigüedad contractual|Resuelto C, continuidad comprobable|Falta representar y probar evidencia|D 68–76,79 y PF 1345–1351 y H02 de A-143|P-161/164|7D.3–4|
|H03|Ambigüedad contractual|Resuelto B, continuidad de área|Falta clasificar componentes|D 20–22,31–34 y H03 de A-143|P-164|7D.3|
|H04|Ambigüedad contractual|Resuelto B, autoría superpuesta incluida|Validador y herramientas por ampliar|D 37–41,178, PF 1683 ss. y C2 y H04 de A-143|P-163/164|7D.3–4|
|H05|Decisión de implementación pendiente|Igualdad canónica exigida, representación abierta|Faltan normalización y pruebas de retorno|D 13–16,65–67,79|P-164|7D.3–4|
|H06|Decisión de implementación pendiente|Robustez exigida, método y tolerancias abiertos|Faltan predicados y oráculos|D 43–60 y C2|P-162/164|7D.3|
|H07|Limitación del código actual|H04 precisa alcance, limitación vigente|7C rechaza cruces y anidación, falta ampliación selectiva|Spatial.cpp 57–76 y SceneCodec.cpp 89|P-163/164|7D.3–4|
|H08|Riesgo técnico|Separar error heredado de recorte|Matrices float existentes, medición pendiente|C1–2, D 60|P-162|7D.3|
|H09|Riesgo técnico|Prever desbordamiento, coste y cancelación|Falta medir candidatas, temporales y picos|D 81–101,166–175 y §10|P-164/171|7D.3 y 5|
|H10|Riesgo técnico|Publicación conjunta y vigencia exigidas|Falta invalidación y rechazo de salidas tardías|D 90–101 y C5|P-164|7D.3–4|
|H11|Limitación del código actual|Versiones y modos definidos por 7D-10/H01|Lectores y escritores antiguos, evolución y compatibilidad por probar|C5–8, D 103–125|P-163|7D.4–5|
|H12|Limitación del código actual|Coordinación exigida, protocolo abierto|Diario de una carpeta sin garantía de lote|Store.cpp 192–219,328–406 y SceneCodec.cpp 245–287|P-163/160|7D.4–5|
|H13|Requisito omitido|Abierto, unidad de reversión entre ámbitos por decidir|Pila de escena insuficiente para historial conjunto|D 141–149 y C5|P-163/160|Antes de edición en 7D.4|
|H14|Observación no bloqueante|Propuesta de alcance alineada en ROADMAP|Ajuste documental realizado, ocupación excluida|ROADMAP 59,78–83 frente a D 153–180|P-165|7D.2 documental|
|H15|Observación no bloqueante|Procedencia y limitación conservadas|Sin cambio funcional aplicable|D 3,183 y §4|Sin alta nueva|7D.2 documental|

## 10. Pendientes

Se conservaron todos los identificadores anteriores. Se ampliaron P-161 para evidencia de continuidad, P-162 para precisión, P-163 para versiones, lectores, recuperación y H13, P-164 para generación, algoritmos, tolerancias y validador, y P-171 para mediciones y equivalencia futura. Se mantuvieron P-165 a P-170 y P-172. No se creó ni cerró ningún P. Las ampliaciones se ajustan al alcance existente y evitan duplicar problemas. El registro conserva las 168 filas P identificadas y añade una sola fila A a las 137 previas, sin rellenar saltos históricos.

## 11. Verificación documental

Se revisaron las bajas y altas del diff. Los cambios de texto anterior actualizan estado, precisiones, alcance tentativo y pendientes. Se preservan A-138–142 y las 40 decisiones de A-139. El movimiento, las esquinas y la ocupación dejan de figurar como entregables de 7D sin perder vigencia funcional futura. H04 delimita la evolución de la validación anterior. El contrato de proyecto v2 y escena v3 no sustituye los archivos efectivos del prototipo.

Se cotejaron por identificador y texto 217 reglas únicas y las ocho notas adicionales contra las fuentes releídas. Se verificaron ordinales, alternativas, destinos y referencias entre reglas. Se comprobaron rutas relativas y anclas de encabezados Markdown en 530 enlaces internos de los seis documentos y 218 de la matriz, sin destinos faltantes. La revisión no certifica enlaces externos ni comportamiento de un visor específico.

El comando git diff --check terminó con código 0. Git advirtió de una posible conversión futura de LF a CRLF. Se mantuvieron los finales LF actuales y se verificó el contenido por bytes sin normalización.

## 12. Integridad y diff incremental

Se generó [cambios_incorporacion_A143.diff](cambios_incorporacion_A143.diff) por archivo con git diff --no-index entre las copias de entrada y las finales, con rutas a/ y b/ relativas. El parche incluye únicamente los seis documentos. No depende de HEAD. Se comprobó que las copias finales coinciden con los documentos activos. Se ejecutó git apply --check y aplicación efectiva, y el mismo control con --reverse en otro directorio temporal independiente, con conversión automática desactivada y errores de espacios rechazados. La comparación binaria dio 6/6 en cada sentido. No se aplicó el parche al workspace.

|Archivo|Bytes finales|SHA-256 final|
|---|---:|---|
|README.md|18602|fe957a8c7d16f4a2dcec3aef88877427bc34b04908212cb068abbc917fae4d93|
|docs/ARCHITECTURE.md|121675|6083ad4187e5b11e170335169f6879c55ed2cdd27d97d1a8fb6e73f21235f539|
|docs/PROJECT_FORMAT.md|227767|11333b87a2895315fad0f9591ac252a4d2ed2914ea9fbdd42c1197d5a430788d|
|docs/ROADMAP.md|57262|6e5dc519289107e794d37642ff8a2d95a34db45a30f7270a9c31c4d949baf7ed|
|docs/SCENE_MODEL.md|63611|1ea00423bdb0264101243a4870e6f64d10e010b21b666b0073c231cc0d74321b|
|docs/TECHNICAL_DECISIONS.md|161007|17c5d0fe91ce52a1a21b340cb8b46dd7591984400db596f184173bfed2f75c5a|
|TRAZABILIDAD_A143.md|55007|6983b368819f362b834aa30f8d056953f0ecc671a6b482cc459e0f7b0c1c3bfb|
|cambios_incorporacion_A143.diff|78240|dca4d89ede66ead39a17935c0f563c739f86a09628579b12d608bd5f1a15f89a|

La sección 3 contiene tamaños y huellas iniciales. El informe se identifica externamente para evitar incluir su propia huella. El árbol protegido se ordenó por ruta con pathlib en Windows. Para cada archivo se unieron SHA-256 hexadecimal minúsculo, espacio y ruta relativa con separador /, y luego se unieron las filas por LF sin terminador en UTF-8. Se excluyeron .git, los seis documentos autorizados y las tres entregas. El índice se comparó por separado.

Las lecturas inicial y posterior a la actualización coincidieron en 1.816 archivos, incluidos 330 con «portable» en la ruta, y SHA-256 agregado 8d7ae9666d981b4fa15694261a0587faff283e8c8f0c60b84e7e2d4fc04f4156. Permanecen intactos código, pruebas, proyectos, catálogos, escenas, distribuciones, PROTOTIPO.md y las referencias, incluida la copia externa de Descargas cotejada individualmente. Rama, HEAD e índice coinciden con la sección 2. Se mantienen los dos documentos locales sin seguimiento. Los únicos cambios propios son los seis documentos y las tres entregas autorizadas. Sin commits, push ni cambios de rama.

## 13. Limitaciones de evidencia

No se certifica literalidad de 7D-01 a 06, reconstruidas a partir del contexto conservado. 07–12 proceden de contratos visibles consolidados. Se mantiene la limitación H15 de la auditoría, que no localizó el original de 7A en los lugares revisados. No se infiere su ausencia en todo el equipo. La auditoría previa fue estática. Esta verificación es documental y no incluyó compilación, pruebas del motor, migraciones ni evaluación de rendimiento.

## 14. Contradicciones y cuestiones residuales

No se identificaron contradicciones nuevas ni reglas omitidas. Los cuatro bloqueantes contractuales originales quedaron resueltos. H13 continúa como requisito de diseño pendiente antes de 7D.4. El autor deberá determinar cómo revertir efectos inseparables de proyecto y escena, por ejemplo mediante una operación coordinada o restringiendo operaciones conjuntas hasta poder garantizarlas. No se selecciona una solución ni se admite publicar estados parciales inconsistentes. La evidencia de continuidad, los algoritmos y la coordinación física también requieren diseño y pruebas.

## 15. Posibilidad de cierre

La incorporación documental está completa y se recomienda al autor revisar y aprobar formalmente el cierre de 7D.2. Esta entrega no declara la etapa cerrada, no da por implementados los contratos y no cierra pendientes técnicos.

## 16. Antes de 7D.3

Obtener autorización expresa del autor. Delimitar el primer incremento neutral y sus criterios de prueba, sin elegir por anticipado biblioteca ni tolerancias. Se admiten entradas transitorias en memoria. Asegurar que ninguna estructura de autoría para uso persistente se habilite sin lector, escritor y recuperación adecuados. Si el alcance exige persistencia antes de 7D.4, revisar la secuencia antes de exponer cambios permanentes. Informar la insuficiencia del mecanismo de lote antes de implementarlo. Mantener H13 abierto hasta decisión expresa.
