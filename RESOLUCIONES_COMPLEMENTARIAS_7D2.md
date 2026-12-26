# Enlace Nocturno — Resoluciones complementarias de 7D.2

Estado: aprobadas explícitamente por el usuario; incorporación documental pendiente. A-143 es el identificador candidato, sujeto a comprobación en el repositorio.

Este documento reproduce las 81 reglas de los cuatro contratos complementarios aprobados en la conversación. Debe utilizarse junto con DECISIONES_TECNICAS_7D2.md y AUDITORIA_CONSISTENCIA_7D2.md. Las resoluciones refinan los contratos originales únicamente en los aspectos expresamente afectados. No autorizan implementación ni cierre de pendientes técnicos.

## H01 — Ausencia de configuración general y comportamiento de la herencia

Alternativa B — Tres modos explícitos. Aprobación: «Apruebo H01, alternativa B.» Complementa 7D-01 y 7D-10.

1. La configuración táctica general del proyecto será opcional.
2. Los proyectos nuevos tendrán inicialmente la configuración predeterminada aprobada en 7D-02 y 7D-03.
3. El formato proyecto v2 admitirá la ausencia explícita de configuración general.
4. Las escenas v3 podrán declarar tres modos: sin configuración, heredada o propia.
5. La configuración propia deberá contener todos los parámetros necesarios.
6. Una escena heredada sin configuración general permanecerá en estado de herencia sin resolver y no generará casillas.
7. Una escena explícitamente sin configuración no generará casillas aunque el proyecto disponga de configuración general.
8. Las escenas antiguas v1 y v2 se interpretarán como implícitamente heredadas, sin necesidad de modificar sus documentos.
9. Una escena v3 con configuración propia podrá coexistir con un proyecto v1.
10. Las escenas nuevas utilizarán inicialmente el modo heredado.
11. Cuando no exista una configuración general que copiar, el usuario podrá introducir manualmente una configuración propia completa.
12. Restablecer la herencia no creará automáticamente una configuración general.
13. Eliminar la configuración general requerirá analizar previamente el impacto sobre las escenas dependientes y sus referencias.
14. Una escena v3 sin declaración de modo se considerará incompleta, no una escena deliberadamente desactivada.
15. Los datos inválidos o incompletos no serán reemplazados silenciosamente por los valores predeterminados.
16. La ausencia de configuración táctica no eliminará superficies, huecos, exclusiones ni otras definiciones espaciales.
17. La visualización de la cuadrícula seguirá siendo independiente de su configuración.
18. Los cambios de modo deberán ser explícitos, reversibles, diagnosticables y persistidos mediante los mecanismos recuperables aprobados.
19. No se introducirán configuraciones, migraciones ni escrituras automáticas al abrir proyectos anteriores.

## H02 — Continuidad de identidad de casillas que desaparecen y reaparecen

Alternativa C — Recuperación condicionada por continuidad verificable. Aprobación: «Apruebo H02, alternativa C.» Complementa 7D-08 y 7D-09.

1. La desaparición de una casilla derivada no eliminará automáticamente sus referencias persistentes.
2. Se conservará la identidad contextual original de cada referencia.
3. La regeneración no constituirá por sí misma una pérdida de continuidad.
4. Las previsualizaciones y los resultados provisionales no modificarán las referencias autoritativas.
5. Una desaparición confirmada deberá distinguirse de una regeneración pendiente, fallida o indeterminada.
6. La coincidencia de identidad contextual será necesaria, pero no siempre suficiente, para recuperar automáticamente una referencia.
7. La recuperación automática requerirá evidencia verificable de continuidad.
8. Deshacer, rehacer y restaurar estados verificables podrán restablecer esa continuidad.
9. Una edición ordinaria también podrá recuperar referencias automáticamente cuando la continuidad pueda demostrarse.
10. Cuando la evidencia sea insuficiente, la referencia permanecerá pendiente de revisión.
11. El usuario podrá confirmar explícitamente la recuperación de una referencia a la misma identidad contextual.
12. La recuperación de identidad será independiente de la evaluación de compatibilidad funcional.
13. Una referencia recuperada podrá permanecer funcionalmente incompatible.
14. Una superficie nueva no heredará las referencias de otra superficie por coincidencia geométrica.
15. Los cambios de contexto no provocarán reasignaciones silenciosas.
16. Se conservará la evidencia necesaria para verificar la continuidad después de guardar, cerrar y reabrir el proyecto.
17. No será obligatorio convertir cada casilla derivada en un recurso persistente ni asignarle un UUID individual.
18. No será obligatorio mantener un historial permanente de todas las casillas generadas; deberá conservarse la información necesaria para las referencias autoritativas afectadas.
19. Las confirmaciones explícitas serán reversibles y estarán sujetas a los mecanismos de persistencia y recuperación correspondientes.
20. Los mecanismos concretos de representación de evidencia y verificación de continuidad deberán diseñarse y probarse durante las subetapas posteriores.

## H03 — Componentes conectados mediante contactos lineales

Alternativa B — Continuidad de área. Aprobación: «Apruebo H03, alternativa B.» Complementa 7D-04, 7D-05 y 7D-07.

1. Los componentes de apoyo se determinarán a partir de la geometría resultante de la intersección entre la casilla y una superficie, descontando sus huecos.
2. La continuidad de componentes se basará en la continuidad bidimensional del área de apoyo.
3. Los contactos exclusivamente puntuales no fusionarán componentes.
4. Las conexiones exclusivamente lineales y sin anchura tampoco fusionarán componentes.
5. Los bordes compartidos entre regiones cuya unión forme un área continua no constituirán necesariamente una discontinuidad.
6. Las divisiones artificiales introducidas por triangulación, recorte u otros algoritmos no generarán fragmentos ficticios.
7. Las conexiones con anchura positiva verificable podrán establecer continuidad geométrica.
8. No se establecerá durante 7D una anchura mínima funcional para considerar conectados dos fragmentos.
9. Las tolerancias numéricas no sustituirán los futuros requisitos de dimensiones, ocupación o movimiento de personajes.
10. Cuando no pueda determinarse la continuidad de manera fiable, se conservará y diagnosticará la incertidumbre.
11. No se modificarán automáticamente los contornos para resolver discontinuidades o problemas numéricos.
12. La cobertura total seguirá calculándose mediante la suma de las áreas de apoyo de los componentes de una misma superficie, sin duplicaciones.
13. La clasificación del centro seguirá siendo independiente de la cantidad de componentes.
14. Las exclusiones no modificarán la fragmentación del apoyo geométrico, aunque puedan dividir posteriormente las regiones utilizables por un personaje.
15. La coincidencia de regiones pertenecientes a superficies diferentes no fusionará sus componentes ni sus casillas.
16. La continuidad geométrica dentro de una casilla no implicará automáticamente transitabilidad ni conectividad funcional.
17. El inspector permitirá identificar la cantidad de componentes y los resultados indeterminados.
18. Las pruebas automatizadas deberán incluir contactos puntuales, conexiones lineales, bordes compartidos, costuras artificiales, corredores estrechos y casos numéricamente indeterminados.

## H04 — Autoría de exclusiones superpuestas

Alternativa B — Exclusiones independientes superpuestas. Aprobación: «Apruebo H04, alternativa B.» Complementa 7D-06 y 7D-07.

1. El editor permitirá crear exclusiones geométricamente superpuestas.
2. Se admitirán contactos puntuales y lineales entre exclusiones.
3. Se admitirán exclusiones parcialmente superpuestas, anidadas y completamente coincidentes.
4. Cada exclusión conservará su UUID e identidad independiente.
5. Cada exclusión conservará su geometría autoritativa.
6. Se conservarán sus asociaciones individuales con entidades y superficies.
7. La coincidencia geométrica no implicará equivalencia de identidad.
8. No se fusionarán automáticamente las definiciones autoritativas.
9. Las exclusiones podrán modificarse, eliminarse, duplicarse y seleccionarse individualmente.
10. El generador calculará la unión geométrica de las exclusiones aplicables.
11. Las áreas superpuestas no se contabilizarán varias veces.
12. La unión geométrica será una representación derivada y regenerable.
13. Las exclusiones no reducirán la cobertura de apoyo utilizada para generar casillas.
14. Se permitirá la coincidencia parcial o completa entre exclusiones y huecos.
15. El área restringida se calculará únicamente sobre el apoyo geométrico existente.
16. La clasificación de huecos y exclusiones conservará las reglas de bordes aprobadas.
17. Las restricciones actuales de validez individual de los contornos permanecerán vigentes.
18. No se ampliarán automáticamente las reglas de autoría de huecos superpuestos ni de regiones exteriores a la superficie.
19. Las modificaciones confirmadas invalidarán los resultados derivados correspondientes.
20. Se conservará la información sobre las exclusiones responsables de cada restricción.
21. Las herramientas visuales permitirán distinguir y seleccionar exclusiones coincidentes.
22. Las modificaciones estarán integradas con deshacer, rehacer y persistencia recuperable.
23. Las pruebas verificarán superposiciones dobles y múltiples, contactos, anidamientos, coincidencias completas e interacciones con huecos.
24. La ampliación del validador deberá preservar la lectura de escenas anteriores y evitar que lectores antiguos puedan escribir configuraciones nuevas de manera insegura.

## Control documental

Conteo: H01 19 + H02 20 + H03 18 + H04 24 = 81 reglas. Junto con las 136 reglas originales informadas por la auditoría: 217 entradas de trazabilidad esperadas, sujetas a comprobación contra los documentos originales del workspace.

H01–H04 quedan resueltos contractualmente, no implementados ni verificados experimentalmente. Permanecen abiertos H13 (historial conjunto), coordinación recuperable entre documentos, ampliación de lectores y validadores, representación de evidencia de continuidad, algoritmos, tolerancias, rendimiento y compatibilidad efectiva. No se autoriza cerrar pendientes P ni comenzar 7D.3.
