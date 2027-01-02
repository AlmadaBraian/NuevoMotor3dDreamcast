# Trabajo compartido de Enlace Nocturno

## Decisiones aprobadas

- **MT-01** — GitHub es la fuente única de verdad técnica y documental. Identificar cada versión por repositorio, ruta y SHA.
- **MT-02** — ChatGPT y Codex consultan directamente los documentos versionados de la referencia pertinente.
- **MT-03** — Se conservan los seis documentos oficiales, [README](../README.md), [ARCHITECTURE](ARCHITECTURE.md), [PROJECT_FORMAT](PROJECT_FORMAT.md), [ROADMAP](ROADMAP.md), [SCENE_MODEL](SCENE_MODEL.md) y [TECHNICAL_DECISIONS](TECHNICAL_DECISIONS.md).
- **MT-04** — [PROJECT_STATUS](../PROJECT_STATUS.md) centraliza el estado actual y enlaza las [tareas](TASKS.md). Los contratos permanecen en sus fuentes oficiales.
- **MT-05** — Registrar decisiones y permisos del autor en [AUTHORISATIONS](AUTHORISATIONS.md), diferenciando cada acto y su alcance.
- **MT-06** — Priorizar lectura selectiva y comparación entre SHA inequívocos mediante `git diff BASE ENTREGA`. Ampliar según dependencias, riesgos y requisitos.
- **MT-07** — Se pueden usar ramas independientes de revisión en el mismo repositorio cuando se autorice publicar.
- **MT-08** — Un commit de revisión identifica contenido. Ni su existencia ni la visibilidad pública de la rama acreditan aceptación técnica o cierre.
- **MT-09** — ChatGPT mantiene una auditoría independiente sobre la versión identificada. Distingue evidencia revisada, comprobaciones propias y límites de acceso.
- **MT-10** — Commit, push e integración definitiva requieren autorización expresa del autor para cada acto.
- **MT-11** — Las conversaciones sirven para deliberar. Conservar decisiones y evidencias en el repositorio y compartir rutas y SHA. Evitar copias completas destinadas exclusivamente a ChatGPT.
- **MT-12** — Mantener trazabilidad, reproducibilidad e integridad. Conservar informes, pruebas, registros, resultados y huellas relevantes. Preparar parches exclusivos cuando permitan separar cambios acumulados o reconstruir la entrega. Preservar los archivos históricos.
- **MT-13** — [AlmadaBraian/NuevoMotor3dDreamcast](https://github.com/AlmadaBraian/NuevoMotor3dDreamcast) es el único repositorio público compartido para coordinación, documentación, investigación y revisión, incluidas entregas preliminares. La rama de desarrollo es `Interfaz_grafica`.

## Responsabilidades y ciclo de entrega

GitHub almacena las versiones compartidas y sus referencias. Los cambios locales sin publicar quedan fuera del alcance de quien consulta GitHub.

1. ChatGPT investiga, analiza y prepara la propuesta de diseño con sus alternativas y riesgos.
2. El autor decide el diseño y delimita expresamente qué ejecución autoriza.
3. Codex comprueba el estado inicial, implementa o documenta exclusivamente lo autorizado y registra el avance según [AGENTS](../AGENTS.md).
4. Codex prueba el alcance, documenta el entorno y los pasos de reproducción y presenta evidencia vinculada a los requisitos. Señala resultados desfavorables y verificaciones pendientes.
5. El autor decide expresamente sobre commit y push. Antes de publicar, Codex revisa todos los cambios y archivos nuevos, incluidos parches, historial a publicar y registros. Si hay credenciales, tokens, datos personales innecesarios, registros sensibles o dependencias sin permiso de redistribución, detiene la publicación y avisa al autor sin exponer el contenido.
6. Con los permisos correspondientes, Codex registra y publica la entrega e identifica rama, SHA completo, base de comparación y rutas de evidencia.
7. ChatGPT revisa directamente esa versión, contrasta contratos y resultados e informa hallazgos y límites.
8. El autor acepta la versión o pide correcciones. Para corregir, confirmar el alcance autorizado, preservar la evidencia previa, repetir las verificaciones pertinentes y someter la nueva versión a revisión con sus propios permisos.
9. El autor decide por separado sobre integración y cierre. Registrar los actos autorizados y actualizar estado y tareas sin habilitar automáticamente el siguiente incremento.

## Niveles de revisión propuestos

Orientación flexible para acordar profundidad. Se pueden combinar o ampliar. Siempre se mantienen las verificaciones ya aprobadas.

| Nivel | Aplicación orientativa |
|---|---|
| R1 selectiva | Revisar diferencias, requisitos afectados, enlaces y evidencia directa de un cambio acotado |
| R2 ampliada | Añadir contratos relacionados, efectos cruzados, regresiones pertinentes y reproducción de casos críticos |
| R3 exhaustiva | Revisar íntegramente el alcance, reconstruir la entrega y contrastar trazabilidad, integridad y resultados reproducibles |
