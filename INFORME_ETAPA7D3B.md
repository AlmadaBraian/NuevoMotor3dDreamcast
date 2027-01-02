# Enlace Nocturno · 7D.3b para revisión del autor

26 de diciembre de 2026 · **Implementación del alcance autorizado presentada para revisión. Sin cierre formal.**

## Actualización tras revisión independiente

La [revisión correctiva](INFORME_REVISION_CORRECTIVA_7D3B.md) sustituye las conclusiones iniciales sobre precisión de límites, representabilidad del centro, identidad angular, validación de evidencia y tratamiento de respuestas canceladas. Se reprodujeron siete fallos y se añadió una tercera suite con esos casos. El control estructural de publicación no acredita por sí mismo que se haya evaluado todo el alcance.

Los resultados y mediciones siguientes corresponden a la entrega original. Se mantienen el [parche anterior](cambios_7D3B.diff) y los registros originales. Véanse el [parche correctivo](cambios_revision_correctiva_7D3B.diff) y la [matriz actualizada](MATRIZ_TRAZABILIDAD_7D3B.md). El cierre formal sigue pendiente.

## Autorización y trazabilidad

El autor aprobó las 108 decisiones B01–B10, la auditoría de consistencia arquitectónica, R01–R06, la delimitación y A-145. Se incorporó [A-145](docs/TECHNICAL_DECISIONS.md#a-145--fundamentos-neutrales-de-7d3b), disponible tras A-144. La [matriz](MATRIZ_TRAZABILIDAD_7D3B.md) sigue los rangos y la síntesis operativa facilitados. No se localizaron redacciones individuales originales en el repositorio. No se certifica trazabilidad literal por inciso.

## Estado inicial y reutilización

Rama Interfaz_grafica, HEAD `4f8f43faa009b13eedce9dc003920d32b051b49f`, índice sin cambios preparados. Los seis documentos ya estaban modificados y coincidían con las copias de cierre de 7D.3a. Se preservaron entregas anteriores, copias y experimentos. Véanse [estado inicial](resultados7D3B/inicial.txt) y [228 huellas de base](resultados7D3B/base.csv). Se indicó el directorio seguro solo por invocación de Git debido al propietario del repositorio.

Se procesaron los seis documentos íntegros y se revisaron las secciones normativas, los informes, matrices, inventarios, resultados y bancos de 7D.3a. No se encontró AGENTS.md aplicable. La experiencia de cuantización, componentes y pérdida previa en worldMatrix justifica conservar incertidumbre por propiedad y mantener abierto el backend.

[Project.h](src/store/Project.h) conserva Authority, Project y SceneDocument. [Scene.h](src/scene/Scene.h) aporta UUID, anclajes, Support, Cut, Point y Ring. [Spatial.h](src/scene/Spatial.h) aporta referencias contextualizadas. La geometría de definición se mantiene separada de la mundial. No se cambia la representación float de Transform ni se reutilizan las tolerancias de validación de 7C como reglas tácticas.

## Implementación y contratos

| Área | Entrega |
|---|---|
| [Grid](src/grid/Grid.cpp) | Resolución pura, modos y herencia H01. Contexto canónico con umbral fraccional solo cuando aplica. Proyección en double, piso con signo y centro nominal con controles de representabilidad. |
| [Model](src/grid/Model.h) | Instantáneas por valor, procedencia, dependencias, identidad, referencias independientes, propiedades sin valores de relleno y resultados dispersos. [Comprobaciones](src/grid/Model.cpp) de evidencia sintética y posición apoyada. |
| [Contracts](src/grid/Contracts.h) | Nueve operaciones neutrales, vistas de publicación y lecturas multinivel. [Coordinación mínima](src/grid/Contracts.cpp) para capacidades, tipos, cancelación, errores, impacto de retirar la general y coherencia de resultados. |

El contexto se compara por sus valores y versión semántica. Las claves usan las identidades suministradas y comprueban presencia. La autenticidad del proyecto y la correspondencia de UUID dependen del origen. No se asigna UUID a cada casilla. La instantánea copia los datos para aislarlos durante la evaluación. La vista previa solo conoce las escenas y referencias suministradas por el llamador, incluidas las cerradas. El control de publicación comprueba marcas de índice y registros, orden, estados y evidencia. No existe un índice materializado ni publicación real. Los dobles se restringen a pruebas.

## Verificación y mediciones iniciales

| Grupo | Resultado |
|---|---|
| Fundamentos y contratos sin editor | 2/2 en 0,04 s en compilación final |
| Fundamentos y contratos con editor | 2/2 en 0,05 s |
| Regresiones anteriores | 17/17 en 194,22 s y **17/17 en 158,10 s** en configuración final |
| import_model | 3,22 y 2,08 s en CTest. Límite de 45 s conservado. P-174 abierto. |

Los [procedimientos y registros](PRUEBAS_7D3B.md) distinguen pruebas, regresiones y mediciones. Para 100.000 candidatos sintéticos se observaron medianas de 17,49 ms de construcción y 2,46 ms de lectura, con 49.600.000 bytes de capacidad y 53.002.240 bytes de pico residente del proceso. El costo de estos registros generales aconseja medir cualquier representación futura por destino. No son cifras de generación geométrica.

## Límites, problemas y pendientes

- No se detectó contradicción normativa que exigiera una decisión adicional. CMake indicó que no encontró WrapVulkanHeaders. Las compilaciones y suites terminaron correctamente. Git avisó de conversión futura LF/CRLF. Los archivos editados conservan LF.
- Los cálculos básicos controlan rango y pérdidas identificables. No detectan todo error de redondeo. La comprobación exacta de áreas aportadas al ensayo no define tolerancias productivas. Persisten P-45, P-162, P-164, P-171 y P-173. No se seleccionó backend.
- El modelo expresa entradas y resultados de Q, S, H, P, U y R. No calcula las booleanas, componentes, alturas ni clasificaciones de un escenario. No hay validación general de geometría, consultas funcionales, caché, regeneración, continuidad automática ni historial. P-163 y H13 siguen abiertos.
- No se habilitaron cambios permanentes, esquemas, editor táctico, movimiento, combate ni exportación. Las etapas 7D.3c–f, 7D.4 y 7D.5 permanecen diferidas. Las pruebas de contrato no demuestran compatibilidad completa.

## Integridad y entrega

El [inventario](INVENTARIO_7D3B.md) detalla archivos, copias, tamaños y SHA-256. El [parche exclusivo](cambios_7D3B.diff) parte del estado local inicial. Se comprobaron las 217 reglas en orden y texto, referencias incorporadas, numeración, rama, HEAD, índice y git diff --check. Sin commit ni push. La decisión sobre el cierre de 7D.3b corresponde al autor.
