# Enlace Nocturno — Contratos técnicos de 7D.2

Estado: doce decisiones aprobadas por el usuario; consolidación para auditoría, no incorporación oficial ni autorización de implementación. A-143 es un identificador candidato. Las decisiones 01–06 se reconstruyen a partir del registro contextual de las aprobaciones; 07–12 se consolidan a partir de los contratos visibles. No se presenta como transcripción literal. Cualquier discrepancia debe elevarse al usuario, no resolverse unilateralmente.

## 7D-01 — Configuración y herencia (A)
- Configuración táctica general por proyecto; cada escena hereda el conjunto completo o posee una configuración propia completa. No hay herencia por campo.
- Las escenas nuevas heredan si existe configuración general. Al personalizar, copiar la configuración general como punto de partida; permitir restablecer la herencia.
- Mostrar origen y valores efectivos, previsualizar impacto antes de confirmar. Independencia respecto de la guía de colocación.
- No imponer valores nuevos a proyectos anteriores automáticamente.

## 7D-02 — Coordenadas e índices (A)
- Cuadrícula cuadrada común a todas las superficies de una escena, en plano horizontal X/Z; lado en metros, origen X/Z y rotación en grados; sin parámetro Y.
- Origen en esquina, índices enteros con signo mediante piso matemático; índices negativos válidos. Ángulo positivo de +X hacia +Z; normalizar ángulos equivalentes.
- Base u=(cos θ,sin θ), v=(-sin θ,cos θ); centro O+s[(i+0.5)u+(j+0.5)v]. Altura derivada de la superficie. La fórmula explicita la convención aprobada.
- Proyectos nuevos: lado 1 m, origen (0,0), rotación 0°. Modificables; no aplicar automáticamente a anteriores. Tamaño de casilla independiente del tamaño del personaje.
- Verificar finitud, rango, representabilidad y recursos; no fijar extensión arbitraria. Cambios de origen, tamaño o rotación obligan a reevaluar referencias, sin remapeo silencioso.

## 7D-03 — Cobertura (A)
- Tres políticas: cobertura completa, centro incluido, porcentaje mínimo. Predeterminada para proyectos nuevos: mínimo 75%, configurable.
- Cobertura horizontal proyectada X/Z: intersección de casilla con superficie menos huecos, dividida por área horizontal de casilla. Exclusiones no restan apoyo.
- Umbral inclusivo; exigir área positiva incluso con mínimo 0%; contacto de área cero no genera casilla.
- Separar existencia, validez del centro y compatibilidad de utilización. Centro horizontal obligatorio, sin puntos alternativos; altura evaluada sobre la superficie.
- Inspeccionar candidatos descartados y sus causas. Tolerancias según 7D-07.

## 7D-04 — Bordes (B)
- Borde exterior y vértices pertenecen al apoyo; borde y vértices de hueco pertenecen al hueco, sin apoyo; borde y vértices de exclusión pertenecen a región restringida.
- Clasificación geométrica no equivale a compatibilidad de personaje. Ante incertidumbre intentar cálculo más robusto; si persiste, resultado indeterminado no utilizable tácticamente.
- No corregir geometría ni fusionar o conectar superficies por coincidencia de bordes. Cada superficie se evalúa independientemente: dos apoyos de 50% no suman 100%; bajo política de centro pueden existir ambos si cumplen los requisitos.

## 7D-05 — Fragmentos (A)
- Sumar áreas de todos los fragmentos de una misma superficie; conservar información de componentes y área del componente central cuando sea inequívoca.
- Contacto exclusivamente puntual no constituye continuidad de área; costuras artificiales de triangulación no crean fragmentos.
- Una casilla por superficie, índices y contexto; no crear casillas adicionales ni centros alternativos; no sumar superficies diferentes.
- Inspeccionar y diagnosticar fragmentación sin tratarla necesariamente como error. Una casilla puede existir por porcentaje y carecer de apoyo central. Compatibilidad de personaje posterior.

## 7D-06 — Exclusiones (C)
- Exclusiones no reducen cobertura de apoyo ni eliminan identidad de casilla. Calcular área de apoyo afectada por la unión de exclusiones, sin doble conteo.
- Clasificar centro dentro o sobre borde de exclusión; una exclusión parcial que no alcanza el centro no bloquea automáticamente toda la casilla. Una exclusión aplicable que alcanza el centro restringe su uso.
- Compatibilidad efectiva futura según dimensiones, patrón de ocupación, capacidades y restricciones del personaje; evaluar posición final y trayectoria.
- Conservar referencias a exclusiones responsables; distinguir visualmente apoyo, huecos y restricciones parciales/completas. No desplazar centro.
- En 7D calcular áreas, clasificación central, indicadores parciales y referencias; sin personajes, colisiones dinámicas, físicas ni movimiento. Sin perfil, indicar compatibilidad no evaluada, no transitabilidad universal.

## 7D-07 — Precisión y algoritmos (D)
1. Intersecciones poligonales capaces de identificar componentes, huecos y áreas.
2. Métodos especializados sencillos permitidos si equivalentes.
3. Triangulación y recorte como posibles comprobaciones independientes.
4. Muestreo aproximado no autoritativo.
5. Nuevos cálculos en doble precisión o método robusto equivalente.
6. Tolerancias diferenciadas posicionales, angulares, área, cobertura, intersección y altura.
7. Valores justificados con pruebas reproducibles.
8. Coordenadas locales de trabajo para reducir errores sin alterar geometría autoritativa.
9. No corregir automáticamente vértices, contornos o centros.
10. Diagnosticar indeterminación e impedir utilización táctica.
11. Altura central mediante plano mundial evaluado.
12. Reproducibilidad con entradas/configuraciones equivalentes.
13. Independencia de Qt y OpenGL.
14. Evaluar dependencias externas antes de solicitar autorización para incorporarlas.
15. Verificar con casos analíticos, límite y comparaciones independientes.

No reutilizar automáticamente tolerancias de 7C; distinguir error absoluto/relativo y redondeo de presentación. La precisión perdida en transformaciones existentes no se recupera convirtiendo a double; demostrar necesidad antes de proponer reescritura. No fijar aún biblioteca, memoria, precisión de exportación ni rendimiento Dreamcast.

## 7D-08 — Identidad y referencias (A)
1. Identidad contextual derivada: proyecto, escena, superficie, índices horizontales y contexto de cuadrícula.
2. Sin UUID individual obligatorio.
3. Configuración canónica verificable: lado, origen, rotación normalizada, política, umbral cuando aplica, versión semántica; huella opcional como acelerador, no autoridad.
4. Separar versión semántica de versión interna del generador.
5. Separar identidad, existencia, compatibilidad y vigencia.
6. Conservar identidad cuando continuidad geométrica verificable.
7. Reevaluar referencias ante cambios de geometría, altura, cobertura, restricciones o configuración.
8. Independencia de superficies incluso coincidentes espacialmente.
9. Conservar referencias originales no resueltas/incompatibles y diagnósticos.
10. Sin reasignación por proximidad, altura, nombre u orden.
11. Remapeo en duplicación solo con correspondencia verificable y autorizada.
12. Deshacer/rehacer puede recuperar compatibilidad al restaurar condiciones.
13. Diferir incompatibilidades funcionales durante edición si integridad conservada.
14. Impedir operaciones que exijan referencias válidas no verificadas.
15. Futuras identidades compactas Dreamcast con correspondencia verificable, sin sustituir autoridad.

Estados: resuelta compatible, resuelta incompatible, casilla inexistente, superficie inexistente, contexto incompatible, pendiente de regeneración, indeterminada. Contexto de proyecto implícito solo si inequívoco y verificado. Altura no forma parte de identidad; cambiarla exige reevaluar dependencias. No seleccionar formato binario, huella ni serialización concreta todavía.

## 7D-09 — Estructuras y regeneración (D)
1. Representación dispersa.
2. Vectores ordenados por superficie inicialmente.
3. Índice inverso horizontal para consultas multinivel, incorporación según necesidad.
4. Sin cantidad fija de apoyos por posición.
5. Evitar almacenar regiones vacías innecesariamente.
6. Orden reproducible de generación y consulta.
7. Regeneración completa inicial como referencia.
8. Localizada posterior previa verificación de equivalencia.
9. Invalidación inmediata ante cambios confirmados.
10. Distinguir vigente, pendiente, fallido y desactualizado.
11. Separar previsualización y estado confirmado.
12. Descartar resultados correspondientes a entradas antiguas.
13. Publicar registros e índices conjuntamente, sin incoherencia.
14. Reconstruir al deshacer, rehacer, reabrir o recuperar.
15. Conservar definiciones y referencias autorales independientemente.
16. No guardar inicialmente casillas derivadas en documentos autoritativos.
17. Permitir representaciones optimizadas Dreamcast sin alterar contrato.
18. Justificar optimizaciones con mediciones reproducibles.

Invalidar por cambios de contorno, hueco, exclusión, altura, transformación asociada o ancestros, configuración efectiva, creación/eliminación; nombre, cámara, guía y filtros no requieren regeneración geométrica si entradas no cambian. Previsualización cancelable, no autoritativa. Sin elección de multihilo, ancho de índices ni presupuesto definitivo. Cachés persistentes futuras solo regenerables y verificables.

## 7D-10 — Persistencia (B)
1. Evolución independiente de proyecto y escena.
2. Proyecto v2 y escena v3 para datos autoritativos nuevos.
3. Catálogo v1 sin cambios.
4. Lectura de proyecto v1 y escenas v1/v2.
5. Coexistencia de versiones de escena.
6. Ausencia de configuración reconocible explícitamente.
7. Valores predeterminados solo para proyectos nuevos, no impuestos a existentes.
8. Configuración general persistente en proyecto.
9. Configuración propia completa persistente en escena.
10. No duplicar configuración heredada.
11. No actualizar documentos solo por generar datos derivados.
12. Autorización previa a actualizar documentos existentes.
13. Conservar versión anterior si escritura verificablemente compatible.
14. Invalidar derivados de escenas afectadas.
15. Conservar referencias incompatibles y diagnósticos sin reasignación.
16. Reutilizar persistencia recuperable.
17. Coordinar modificaciones relacionadas entre documentos.
18. Conservar datos desconocidos o bloquear escrituras con riesgo de pérdida.
19. Sin conversiones descendentes ni eliminación automática de respaldos.
20. Verificar lectores anteriores, recuperación ante interrupciones y reconstrucción equivalente.

Escenas heredadas antiguas pueden evaluar configuración del proyecto sin reescritura solo por generación; escena v1 sin superficies no genera casillas por configuración sola. Una personalización de escena no obliga por sí sola a actualizar proyecto. Cambios generales afectan escenas heredadas incluso cerradas, sin reescribirlas automáticamente. Cancelación conserva originales. Si coordinación recuperable existente es insuficiente, informar antes de implementar. Nombres JSON de ejemplos no aprobados como esquema definitivo. Auditar semántica de ausencia frente a herencia explícita y compatibilidad real de combinaciones de versiones.

## 7D-11 — Herramientas visuales (C)
1. Visualización táctica en viewport principal.
2. Independencia de guía de colocación.
3. Activar/ocultar ambas independientemente.
4. Modo selección e inspección.
5. Selección entre apoyos superpuestos.
6. Conservar vistas perspectiva y ortográficas.
7. Filtros por superficie, nivel y estado geométrico.
8. Mostrar/ocultar/aislar niveles sin consecuencias funcionales.
9. Visualizar centros obligatorios.
10. Distinguir aceptadas, descartadas, fragmentadas, restringidas, indeterminadas y pendientes.
11. Símbolos y patrones además de colores.
12. Propiedades calculadas de solo lectura.
13. Navegación hacia definiciones responsables.
14. Ventana especializada de configuración.
15. Identificar herencia o configuración propia.
16. Previsualizar antes de confirmar.
17. Informar impacto sobre escenas y referencias.
18. Deshacer/rehacer de modificaciones autoritativas según ámbito.
19. Separar resultados provisionales y confirmados.
20. Conservar composición y dibujo existentes.
21. Contraste adecuado, evitar conflictos de herramientas y atajos.
22. Sin movimiento, ocupación ni combate.

Selección directa más lista de candidatos ambiguos; incluir superficies sin nivel. Inspector: identidad, índices, centro XYZ, origen configuración, cobertura total/central, fragmentos, apoyo central, restricciones y causas, compatibilidad sin evaluar. Verde no equivale a transitabilidad universal. Mostrar descartadas bajo demanda cuando proceda. Maquetas y atajos no son especificación gráfica definitiva. P-172 fuera del alcance.

## 7D-12 — Alcance y aceptación (C)
1. Limitar a generación, representación, consulta, inspección y persistencia de cuadrícula multinivel.
2. Mantener 7D.3 modelo neutral/generación, 7D.4 editor visual/persistencia, 7D.5 integración/validación.
3. Verificar cada subetapa.
4. Geometría independiente de Qt/OpenGL.
5. Implementar once decisiones anteriores sin alteración unilateral.
6. Persistencia antes de habilitar modificaciones autoritativas permanentes.
7. Reutilizar recuperación existente.
8. Pruebas analíticas y automatizadas.
9. Regresiones de etapas anteriores.
10. Medir generación, regeneración, consulta y visualización.
11. Medir memoria permanente y picos temporales.
12. Escenarios de distintas cantidades y complejidades.
13. Detectar configuraciones inválidas o inseguras.
14. Cancelar operaciones costosas; no publicar resultados parciales como válidos.
15. Sin límites definitivos de casillas, memoria o FPS sin evidencia.
16. Mantener posibilidad de representación optimizada Dreamcast.
17. Proyecto de ejemplo y portable.
18. Verificación manual antes de cierre.
19. Documentar resultados, limitaciones, pendientes y trazabilidad.
20. Sin movimiento, conexiones funcionales, ocupación dinámica, combate ni exportación definitiva Dreamcast.

Objetivos de ensayo (no garantías): 100, 1.000, 10.000 y 100.000 casillas, geometrías simples/complejas, dispersión y alturas. Registrar hardware, compilación, metodología, apertura/guardado además de métricas anteriores. Estimar candidatos y recursos antes de asignaciones, comprobar desbordamientos, no modificar configuración para reducir consumo. Memorias físicas Dreamcast 16 MiB principal, 8 video, 2 audio, no presupuesto intercambiable. Mantener persistencia desde introducción de estructuras autoritativas utilizables; auditar frontera 7D.3/7D.4 antes de programar.

### Matriz mínima de verificación futura
Coordenadas y límites; rectángulos, convexos/cóncavos; tres políticas; bordes/vértices; fragmentos y contactos puntuales; huecos; exclusiones parciales/centrales/completas/superpuestas; alturas/rampas/transformaciones; apoyos coincidentes; identidad y duplicación; invalidación y resultados obsoletos; historial; versiones; recuperación; lectores anteriores; regresiones; robustez; rendimiento. Ejemplo analítico: hueco central 0,2×0,2 m en casilla 1 m²: 96% cobertura, generada al 75%, centro sin apoyo.

Verificación manual preliminar: proyecto nuevo y anterior; configuración propia; tamaño/origen/rotación; rectángulo y cóncavo; tres políticas; hueco central; exclusión parcial; fragmentación; rampa; apoyos superpuestos; filtros; guía independiente; edición y regeneración; entidad asociada; historial; cancelación; guardado/reapertura; herramientas anteriores. Cierre exige documentación, trazabilidad, corrección, recuperación, regresiones, mediciones, usabilidad, portable y aceptación del usuario. No cerrar pendientes arquitectónicos automáticamente.

## Límites de esta consolidación
No se han ejecutado pruebas ni inspeccionado el repositorio local. Las cifras son objetivos de ensayo. Los detalles de 01–06 reconstruidos requieren contraste con el registro original si está disponible. No se autorizan dependencias, cambios de código, migraciones, commits ni cierre de pendientes mediante este documento.
