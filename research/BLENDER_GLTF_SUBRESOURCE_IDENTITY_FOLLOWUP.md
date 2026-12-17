# Segunda investigación experimental: identidad de Actions, imágenes, texturas y reconciliación

**Fecha:** 2026-12-16  
**Entorno:** Windows; Blender 3.0.0 y 4.3.1, ambos disponibles localmente.  
**Propósito:** continuar [la investigación inicial](BLENDER_GLTF_SUBRESOURCE_IDENTITY.md). No se modificó el catálogo, el formato DMS ni código del producto.

## 1. Resumen ejecutivo

La identidad lógica compuesta `(parentResourceUuid, subresourceUuid)` sigue siendo viable como contrato del catálogo si la autoridad permanece en el catálogo y cada representación técnica se asocia mediante correspondencias verificables. Las pruebas no respaldan el uso de extras o Custom Properties como autoridad única.

Hallazgos centrales:

- **Comprobado experimentalmente, 3.0.0 y 4.3.1:** UUID string en Custom Properties de Actions e Images sobrevivieron guardar, cerrar y reabrir `.blend`; renombrar Action no cambió la propiedad. `Action.copy()` copió la propiedad y generó una colisión. Compartir una Action entre dos objetos fue posible.
- **Comprobado experimentalmente, ambas versiones:** cambiar la Action activa de un objeto cambió qué acción estaba asignada, pero no cambió sus Custom Properties. El exportador produjo entradas de animación para la Action activa y para la NLA Track probada; ambas llevaron el mismo UUID de Action. Una animación glTF, por tanto, no equivale necesariamente a una Action.
- **Comprobado experimentalmente, ambas versiones:** NlaTrack y NlaStrip expusieron `keys`, pero asignarles Custom Properties devolvió `TypeError: id properties not supported for this type`. El strip referencia un Action y hereda indirectamente sus datos; la track no tuvo UUID propio en esta prueba.
- **Comprobado experimentalmente, ambas versiones:** `animations[].extras.catalog_uuid` se escribió al exportar. Al reimportar, las Actions nuevas generadas por el importador no recibieron esa propiedad. Las Actions originales de la escena seguían presentes sin usuarios o con sus propios usuarios, así que el retorno se distingue por las nuevas Actions sin UUID, no por el nombre.
- **Comprobado experimentalmente, ambas versiones:** una misma Image usada por varios nodos/materiales se exportó una vez en `images[]`; las referencias glTF separaron `images[]`, cuatro `textures[]` y un `samplers[]` compartido. Dos archivos fuente con el mismo basename se emitieron como `same.png` y `same-1.png` en la muestra. Ninguna Image/Texture recibió `extras.catalog_uuid`; las imágenes reimportadas no tuvieron el UUID original. El material sí mantuvo extras.
- **Comprobado experimentalmente, ambas versiones:** Image externa y empaquetada pudieron coexistir en el `.blend`; al reabrir, el UUID se conservó y la primera permaneció empaquetada. El exportador transformó los datos a archivos de imagen referenciados por glTF; la ruta o URI exportada no transportó el UUID de Blender.
- **Comprobado experimentalmente con un fixture GLTF mínimo escrito fuera del exportador Blender:** el importador conservó `extras` desconocidos en nodos, incluso un objeto JSON anidado. Los nombres repetidos se convirtieron en `Repeated` y `Repeated.001`, pero el contenido de `extras` permitió distinguirlos. Un nodo sin extras no tuvo identidad recuperable. Al invertir el arreglo `nodes[]`, esos extras siguieron con sus elementos. Esto prueba una ruta posible cuando un identificador reconocible viene embebido, no una garantía para archivos de terceros sin identificadores.
- La investigación anterior aporta las observaciones de duplicar objetos/datablocks, separar, unir y aplicar modificadores. Esta continuación no ejecutó copy/paste, append, undo/redo, asignación de imágenes reemplazadas ni todos los demás casos; se mantienen pendientes.

**Conclusión:** la tabla de correspondencias debe ser parte del mecanismo normal de identidad. Debe permitir varias representaciones técnicas por UUID lógico, cardinalidades distintas, asociación recuperada desde extras conocidos, identidad local asignada, conflictos y ambigüedad. No se propone formato físico ni política automática de reconciliación.

## 2. Entorno, versiones y metodología

| Blender | Python embebido | Pruebas realizadas |
|---|---:|---|
| 3.0.0 (build 2021-12-03) | 3.9.7 | Actions, NLA, Custom Properties, persistencia `.blend`, exportación/importación GLB y glTF, imágenes, texturas, materiales, extras de tercero. |
| 4.3.1 (build 2024-12-10) | 3.11.9 | La misma matriz acotada. |

No se instalaron versiones ni dependencias. El complemento glTF incluido con ambos Blender respondió a las operaciones de importación y exportación. Ambos exponen `bpy.data.textures`; se creó un datablock legacy `Texture` de tipo IMAGE, se asignó una Image y una Custom Property. El exportador glTF produjo recursos a partir de nodos de material; no apareció una representación separada del datablock legacy Texture en el JSON inspeccionado.

### Metodología y archivos

Se ejecutó un script de sonda temporal dentro de cada Blender. Creó Actions, objetos, NLA, nodos de imagen, materiales, dos PNG RGBA 1×1 válidos con el mismo basename en carpetas diferentes, un archivo `.blend`, GLB y glTF separados. Se reabrió el `.blend` en un proceso Blender distinto. Se inspeccionó el JSON de glTF y el chunk JSON de GLB, y se importaron ambos. También se creó un glTF mínimo independiente con nombres repetidos, extras conocidos/desconocidos, un nodo sin extras y un segundo archivo con `nodes[]` reordenado.

Los archivos de prueba quedaron en `%TEMP%\blender_identity_followup_300\` y `%TEMP%\blender_identity_followup_431\`. Contienen los `.blend`, exportaciones, JSON de resultado y fixtures de tercero; no forman parte del producto. El PNG inicial de desarrollo tenía CRC inválido, se descartó y se repitió la matriz con PNG válido antes de aceptar resultados de imagen.

La secuencia fue deliberadamente pequeña y no es una validación del exportador para todos los shaders, modos de animación, activos ni versiones.

## 3. Resultados de Actions y NLA

### 3.1 Propiedades, copias, acciones compartidas y cambio de Action

En ambas versiones se puso un UUID string en `Action['catalog_uuid']`. Guardar y reabrir recuperó la propiedad. Renombrar `Walk` a `RenamedWalk` no la alteró. Se asignó la misma Action a dos objetos (`AnimA`, `AnimB`), lo cual funcionó. `Action.copy()` produjo una Action independiente con el mismo `catalog_uuid`, sin crear un UUID nuevo.

Luego se asignó la Action copiada al segundo objeto. La referencia activa cambió de `RenamedWalk` a `DuplicatedWalk`; ambas Actions retuvieron el mismo UUID. El resultado distingue asignación activa de identidad lógica: el cambio de consumidor no genera identidad ni desambiguación automática.

**Comprobado experimentalmente:** Action es un datablock que admite Custom Properties y puede compartirse; su copia hereda la propiedad; cambiar Action activa no resuelve una colisión heredada. La continuidad semántica de la copia no puede inferirse solo de la propiedad copiada.

### 3.2 NLA Track y Strip

Se creó `TrackA` con un strip que referencia la Action de `RenamedWalk`. En ambas versiones `track['catalog_uuid']=...` y `strip['catalog_uuid']=...` fallaron con `TypeError: bpy_struct[key] = val: id properties not supported for this type`. El strip sí permitió leer `strip.action['catalog_uuid']`, porque la propiedad pertenece al Action referenciado.

**Comprobado experimentalmente:** con este API y estas versiones no se pudo asignar UUID como Custom Property directamente al Track o Strip. El exportador en modo NLA generó una animación llamada `TrackA` y colocó en sus extras el UUID de la Action referenciada. En el mismo archivo había otra entrada generada desde la Action activa, también con ese UUID. No es una identidad independiente demostrada de la Track o Strip.

**Pendiente de verificación:** identidad y serialización de strip/track en otras versiones, compatibilidad con metadatos propios del usuario en campos RNA y modos adicionales (Scene, Actions, NLA Tracks, selección parcial y modifiers).

### 3.3 Exportación e importación de animación

Fragmento representativo del GLB producido en las dos versiones (UUID abreviado solo en esta presentación):

```json
{
  "animations": [
    {
      "name": "TrackA",
      "extras": {"catalog_uuid": "<uuid-de-RenamedWalk>"},
      "channels": [{"sampler": 0, "target": {"node": 0, "path": "translation"} }]
    },
    {
      "name": "DuplicatedWalk",
      "extras": {"catalog_uuid": "<el-mismo-uuid-de-RenamedWalk>"},
      "channels": [{"sampler": 0, "target": {"node": 1, "path": "translation"} }]
    }
  ]
}
```

La Action copiada (`DuplicatedWalk`) heredó el UUID de la fuente, y la NLA Track referenciaba esa fuente. Por eso dos animaciones glTF con targets distintos tenían un `catalog_uuid` idéntico. El target/canal ayuda a describir el comportamiento técnico exportado, pero no desambigua por sí solo qué identidad lógica corresponde si hubo duplicación, baking, mezcla o expansión de acciones.

Al importar, las nuevas Actions (`TrackA_AnimA` y `DuplicatedWalk_AnimB`, nombres generados por el importador) aparecieron sin `catalog_uuid`. Las Actions originales guardadas en el `.blend` persistían en el proceso, así que la prueba distinguió las nuevas por la ausencia del UUID, no por su nombre. La situación equivalente se observó en 3.0.0 y 4.3.1.

**Comprobado experimentalmente:** el importador probado no recuperó `animations[].extras.catalog_uuid` en las Actions reconstruidas.  
**Inferencia técnica:** no se encontró asociación fiable basada solo en Action, nombre u orden. Una tabla puede asociar el hash/huella de la representación importada con el subrecurso lógico original cuando el catálogo conoce la procedencia del archivo. Sin esa procedencia o extras interpretables, los casos con canales repartidos, acciones compartidas, NLA/baking o duplicación requieren estado ambiguo y eventualmente decisión del usuario.

La tabla debería distinguir como entidades técnicas posibles: Action de Blender; animation glTF; Track y Strip como contexto de origen si el API lo permite; canales/samplers/targets como estructura de una animación; y objetos que consumen o activan la Action. No se concluye que cada uno deba ser subrecurso visible.

## 4. Resultados de imágenes, texturas, materiales y relaciones

### 4.1 Grafo Blender de la prueba

Se crearon dos datablocks Image a partir de archivos distintos, ambos llamados en disco `same.png`, con UUID diferentes. Una imagen se empaquetó dentro del `.blend`; la otra permaneció externa. Ambas tuvieron Custom Properties. Se crearon nodos de imagen y dos materiales: cada material referenció las mismas dos Images en nodos; la primera imagen se conectó a Base Color y la segunda a Roughness, rutas PBR que el exportador pudo convertir.

Se creó también un datablock legacy `Texture` tipo IMAGE que referenció la primera Image, con su propia Custom Property. El API de ambas versiones permitió crear esa estructura; no se observó que el exportador glTF generara para ella un recurso independiente. La superficie glTF salió de los nodos conectados al material.

### 4.2 JSON de glTF/GLB observado

En ambas versiones se observó esta forma, con nombres/valores concretos de prueba resumidos:

```json
{
  "images": [
    {"name": "same", "uri": "same.png", "mimeType": "image/png"},
    {"name": "same", "uri": "same-1.png", "mimeType": "image/png"}
  ],
  "textures": [
    {"sampler": 0, "source": 0}, {"sampler": 0, "source": 1},
    {"sampler": 0, "source": 0}, {"sampler": 0, "source": 1}
  ],
  "samplers": [{"magFilter": 9729, "minFilter": 9987}],
  "materials": [
    {"name": "Mat1", "extras": {"catalog_uuid": "<uuid-material-1>"},
     "pbrMetallicRoughness": {"baseColorTexture": {"index": 0},
                              "metallicRoughnessTexture": {"index": 1}}},
    {"name": "Mat2", "extras": {"catalog_uuid": "<uuid-material-2>"},
     "pbrMetallicRoughness": {"baseColorTexture": {"index": 2},
                              "metallicRoughnessTexture": {"index": 3}}}
  ]
}
```

Los cuatro texturas referenciaron dos imágenes; todas compartieron un sampler técnico. Se conservó el recurso Image compartido por nodos/materiales en una sola entrada `images[]`; `textures[]` representó usos con sus propiedades de muestreo y fuente. Los dos archivos fuente con basename igual recibieron URI diferentes en el exporte. En este fixture los bytes eran iguales, pero las rutas/Images de origen eran distintas; una igualdad de contenido no equivale a una misma identidad lógica.

El exportador no puso `catalog_uuid` en `images[]`, `textures[]` ni `samplers[]`, pese a las propiedades Blender en Image y Texture. Los materiales sí llevaron extras. Los nodos ShaderNodeTexImage no tuvieron contraparte individual `extras` en la salida.

### 4.3 Retorno al importar

El `.blend` reabierto en un proceso distinto conservó UUID de ambas Images y la primera seguía empaquetada. Al importar el glTF exportado en la escena que aún contenía datablocks fuente, el importador conservó aquellos datablocks originales, pero creó también Image(s) desde las URIs con `catalog_uuid` ausente. Los materiales reconstruidos sí recibieron `catalog_uuid` desde `materials[].extras`, en ambas versiones; al coexistir con los materiales fuente dentro de la misma escena, quedaron dos representaciones con el mismo UUID. El archivo glTF no contenía UUID para imágenes/texturas.

**Comprobado experimentalmente:** el Image creado al importar carecía de la propiedad original; el Material sí recuperó el UUID embebido, generando una copia con la misma propiedad junto al material de origen aún existente.  
**Inferencia técnica:** la correspondencia debe representar relaciones muchos-a-muchos entre Image/Texture Blender y los destinos glTF según uso, sampler, empaquetado y material, sin imponer igualdad de tipos.

### 4.4 Cambios de ruta, reemplazo y límites

Se probó una Image empaquetada y otra externa, ambas con basename igual, y se verificó persistencia al reabrir. No se hizo una operación controlada de cambiar la ruta de un mismo datablock después de guardarlo, ni de reemplazar la Image de un material conservando el material. Tampoco se hizo prueba con imágenes de contenido diferente que compartieran basename. La desambiguación de URI por el exportador se comprobó, pero no es identidad persistente.

## 5. Modificaciones estructurales y reconciliación

La evidencia de las operaciones generales observadas en el informe inicial sigue aplicando a su fixture Blender 4.3.1: duplicar Object/ Mesh copia UUID; separar conserva/copía UUID hacia nuevos objetos y datos; unir elimina el objeto fuente y deja el ID del objeto activo; aplicar modificador sobre copia conserva el UUID heredado. Eso demuestra persistencia del valor, no continuidad semántica.

Esta continuación añadió copia de Action, cambio de Action activa y referencias compartidas a Images y Actions. No se implementó ni se recomienda una reconciliación automática.

| Operación | Evidencia disponible | Conclusión de identidad |
|---|---|---|
| Duplicar Object / Mesh | Informe inicial, 4.3.1 | UUID copiado y colisión; decidir continuidad y linaje explícitamente. |
| Separar malla | Informe inicial, 4.3.1 | UUID duplicado; los descendientes necesitan identidades/relaciones explícitas. |
| Unir objetos | Informe inicial, 4.3.1 | Conserva accidentalmente el ID del activo; no sirve como regla de catálogo. |
| Modificador aplicado en copia | Informe inicial, 4.3.1 | UUID persiste aunque cambia el contenido; la semántica no se prueba por la propiedad. |
| Compartir Mesh entre objetos | Informe inicial y fixture de Actions | Una representación puede tener varios consumidores. |
| Compartir Action y cambiar Action activa | 3.0.0 y 4.3.1 | El enlace entre consumidor y Action cambia; UUID copiado no distingue una copia. |
| Duplicar Action | 3.0.0 y 4.3.1 | `Action.copy()` copia Custom Properties; colisión observada. |
| Varios nodos/materiales usan Image común | 3.0.0 y 4.3.1 | Una Image destino glTF puede sostener varias texturas/usos. |
| Dos Images con mismo basename | 3.0.0 y 4.3.1 | UUID y rutas de origen diferentes; exportador desambiguó URI, no generó identidad lógica. |
| Copy/paste | No ejecutado | Pendiente; no asumir si conserva o renueva UUID. |
| Append desde otro `.blend` | No ejecutado | Pendiente; verificar duplicación, bibliotecas y conflictos. |
| Save As a ruta/archivo nuevo | Guardado del fixture; no comparación como operación independiente | La persistencia en nuevo archivo no implica identidad nueva; política pendiente. |
| Undo/redo | No ejecutado | Pendiente; revisar restauración de propiedades y datos eliminados. |
| Modificar geometría | No repetido en esta continuación | Informe inicial limita resultado al modificador/copia; identidad semántica pendiente. |
| Cambiar material o reasignar/reemplazar Image | No ejecutado como operación controlada | Pendiente; el material puede permanecer mientras cambia su subgrafo de recursos. |
| Cambiar ruta de Image | No ejecutado como mutación del mismo datablock | Pendiente; ruta no debe ser identidad. |

**Inferencia técnica:** una operación de cambio estructural puede mantener un ID, copiarlo, dividirlo o fusionarlo. La propiedad persistida no prueba equivalencia semántica. Registrar predecesores/sucesores y la operación es necesario para evaluar continuidad; la elección de IDs nuevos y la retención de un ID requieren una política del catálogo aún no aprobada en esta investigación.

## 6. Compatibilidad entre versiones

| Comportamiento medido | 3.0.0 | 4.3.1 |
|---|---|---|
| Guardar/reabrir UUID de Action e Image | Sí | Sí |
| Copiar Action copia Custom Property | Sí | Sí |
| NlaTrack/NlaStrip aceptan asignación de ID Property | No | No |
| Exportar `animations[].extras.catalog_uuid` | Sí | Sí |
| Reimportar ese UUID a Action generada | No observado | No observado |
| Exportar Image/Texture `extras.catalog_uuid` | No | No |
| Importar extras de material probado | Sí, material fuente sigue en proceso; no se asignó a Image | Igual |
| Importar extras desconocidos de nodo de fixture externo | Sí | Sí |
| Image empaquetada y externa / URI disambiguada | Sí | Sí |
| `bpy.data.textures` con legacy Image Texture | Disponible y se pudo crear | Disponible y se pudo crear |

Los dos ejecutables presentan el mismo resultado en esta matriz. Esto no certifica otras versiones menores, builds, extensiones, modos de animación ni importadores. Blender 3.0.0 se probó aquí con export/import, ampliando el alcance del informe inicial, que solo había comprobado versión y disponibilidad de `session_uid`.

Durante Blender 3.0.0 apareció un aviso de escritura de miniatura en `\.thumbnails`; el guardado y las operaciones de exportación/importación concluyeron. No se instalaron herramientas.

## 7. GLTF/GLB de terceros

Se importó en ambos Blender un archivo `.gltf` mínimo escrito directamente para esta prueba, no generado por el exportador Blender. Incluía nodos con nombres repetidos, extras en formatos distintos y un nodo sin extras:

```json
{
  "asset": {"version": "2.0", "generator": "independent minimal fixture"},
  "scene": 0,
  "scenes": [{"nodes": [0, 1, 2]}],
  "nodes": [
    {"name": "Repeated", "extras": {"vendor_key": "A-17"}},
    {"name": "Repeated", "extras": {"alien_identity": {"key": "B-22"}}},
    {"name": "NoExtras"}
  ]
}
```

En ambos Blender, los dos formatos de `extras` pasaron a Custom Properties de los Objects importados. Blender llamó a los objetos `Repeated` y `Repeated.001`, pero los campos embebidos continuaron asociados a su nodo. El tercer nodo no tuvo extras ni UUID recuperable. Se importó después otro fixture con `nodes[]` invertido y se observaron los mismos extras correspondientes a cada registro, aunque cambió el sufijo de nombre generado.

**Comprobado experimentalmente:** extras de aplicación desconocidos sobreviven este camino de importación en nodos en 3.0.0 y 4.3.1; no se necesita nombre ni orden para recuperar un campo embebido que la aplicación reconozca como identificador.  
**Limitación:** el fixture solo incluyó escena/nodos, no imágenes, materiales, animaciones, índices de malla ni GLB. No comprobó editores que eliminen extras, nombres no únicos en otras estructuras, ni reordenamiento con referencias `mesh`, `source`, `sampler`, `channels` o `accessors`.  
**Inferencia técnica:** un `extras` arbitrario no se convierte automáticamente en identidad del catálogo. La aplicación debe reconocer namespace/clave, validar tipo y unicidad bajo `(parentResourceUuid, subresourceUuid)` y guardar la evidencia. Sin campo reconocido o tabla asociada, marcar faltante/ambiguo.

## 8. Tabla conceptual de correspondencias

La evidencia respalda analizar una relación entre identidad lógica y una o más representaciones técnicas. No fija almacenamiento ni un esquema definitivo.

| Dato candidato | Por qué lo respalda la evidencia |
|---|---|
| `parentResourceUuid` + `subresourceUuid` | Contrato arquitectónico provisto por el proyecto; permite ámbito local sin unicidad global no aprobada. |
| Tipo lógico | Action, animation, Image, Texture, material y nodo no son tipos equivalentes. |
| Tipo/versión de representación | 3.0.0 y 4.3.1 coincidieron en estas pruebas, pero el comportamiento depende del exportador/importador y versión. |
| Identificador técnico con alcance | Un `catalog_uuid` en extras puede recuperarse si se reconoce; glTF índices sirven como localizadores solo para una huella/versión del documento. |
| Relaciones de origen/destino | Action produce una o más animations; Image se relaciona con textures/usos; textura referencia Image y sampler; varias texturas comparten sampler. |
| Herramienta y versión | Permite interpretar cómo se produjo una representación y sus límites comprobados. |
| Huella/hash de archivo o representación | Distingue el documento exacto al que pertenecían localizadores técnicos; no debe convertirse por sí solo en identidad semántica. |
| Estado de verificación | Distingue extras comprobados, asociación por tabla, asignación local, confirmación y conflicto. |
| Evidencia | UUID embebido recuperado, correspondencia previa, versión/herramienta, propiedades de referencia y huella. |
| Conflictos/ambigüedad | Necesarios para UUID duplicados, ausencia de extras y cambios cardinales sin continuidad única. |
| Linaje | Hace visibles copias, divisiones, fusiones, reemplazos y cambios donde el ID persistió accidentalmente. |

Estados que están respaldados como distinciones útiles, no como enum final: **embebida y verificada**, **recuperada por correspondencia**, **asignada localmente**, **confirmada**, **duplicada**, **ambigua**, y **perdida/no verificable**. Para cada representación se debe poder declarar que una identidad no está disponible sin convertir esa ausencia en una identidad falsa.

## 9. Reglas que permite sostener la evidencia

1. Mantener la autoridad en la identidad lógica del catálogo, con ámbito compuesto `(parentResourceUuid, subresourceUuid)`; no imponer unicidad global adicional.
2. Tratar Custom Properties y extras como transportes condicionales. En Actions hay exporte pero retorno no observado; en Image/Texture no se exportó UUID en la matriz probada.
3. No usar nombres, índices ni posiciones jerárquicas como identidad. Pueden quedar como localizadores/diagnóstico asociados a una huella concreta.
4. Validar colisiones tras duplicar Actions, Objects o datablocks. Blender no renovó por sí solo la propiedad copiada.
5. Modelar relaciones uno-a-muchos, muchos-a-uno y contextos sin contraparte directa: Action → animaciones; Image → usos/textures; texture → image + sampler; nodos/materiales → representaciones derivadas.
6. No tratar la identidad del sampler, canal o primitive como un subrecurso visible automáticamente. Decidir su visibilidad en el catálogo por separado.
7. Mantener estados explícitos ante extras ausentes, desconocidos o duplicados. No inferir continuidad desde mismo nombre, URI, índice o contenido visual.
8. Registrar linaje/evidencia al reconciliar cambios estructurales; conservar el mismo UUID no prueba misma semántica.
9. Permitir múltiples representaciones técnicas para una identidad lógica y asociarlas al recurso/versión exactos que se inspeccionaron.

## 10. Decisiones que aún requieren aprobación

- Qué elementos lógicos se exponen como subrecursos del catálogo: clip/animación, Action, imagen, uso de textura, material, canal u otros.
- Qué namespace y regla de reconocimiento se utilizaría para leer UUID del catálogo en extras de terceros.
- Qué definición de continuidad semántica aplica a reemplazar una Image, dividir/unir geometría o copiar una Action.
- Cuándo una asociación automática es suficientemente verificable y en qué casos se exige resolución del usuario.
- Qué contenido técnico se incluye en una huella de representación y cuánto historial/linaje se conserva.
- Qué versiones y herramientas de Blender se consideran soportadas para el producto.

No se elige backend ni se modifica el formato DMS.

## 11. Limitaciones y matriz de pruebas pendientes

| Prueba pendiente | Motivo/alcance |
|---|---|
| Copy/paste de objetos/datablocks | No probada; determinar si UI/operador retiene o copia IDs. |
| Append, bibliotecas enlazadas y overrides | No probados; posibles conflictos de namespace y datablocks compartidos. |
| Undo/redo y eliminación/recreación | No probados como ciclo; afecta historial y colisiones. |
| Save As comparativo | Se guardó y reabrió el fixture, pero no se comparó explícitamente la política de identidad al crear proyecto/archivo nuevo. |
| Modificar geometría, cambiar material, reemplazar Image y cambiar ruta | No se hizo mutación controlada para comparar identidad antes/después. |
| Más modos de exportación Action/NLA/Scene | Se probó el modo NLA de la muestra y cambio de Action activa; no todos los modos/opciones. |
| Acciones con NLA blending, strip modifiers, drivers y canales diversos | Fixture limitado a traslación lineal; baking puede cambiar cardinalidad y targets. |
| GLTF externo con imágenes/texturas/materiales o GLB externo | No incluido; el fixture externo solo fue grafo de nodos. |
| Reordenar índices de `images`, `textures`, `samplers`, `animations` con referencias remapeadas | Solo se invirtió `nodes[]` sin referencias entrantes en el fixture mínimo. |
| Extras eliminados o alterados por un segundo editor | No se probó con herramienta de terceros. |
| Otros importadores/exportadores, versiones Blender intermedias/posteriores | Fuera del entorno disponible y sin instalar software. |

## 12. Fuentes oficiales consultadas

- [Manual Blender 4.3: importación/exportación glTF 2.0](https://docs.blender.org/manual/en/4.3/addons/import_export/scene_gltf2.html): modos de exportación de animación (Actions, NLA Tracks y Scene), generación desde Actions/NLA y uso de Custom Properties en extras.
- [API Blender 4.3: NlaStrip](https://docs.blender.org/api/4.3/bpy.types.NlaStrip.html): NlaStrip referencia un Action; no establece que Action, strip y animation glTF sean la misma entidad lógica.
- [Especificación Khronos glTF 2.0](https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html): `extras` es información específica de aplicación; glTF separa imágenes, texturas y samplers y mantiene referencias técnicas entre ellas.

**Respaldado por documentación oficial:** la distinción conceptual entre Action/NLA/exportación y la separación glTF de Image/Texture/Sampler.  
**Comprobado experimentalmente:** el comportamiento puntual de 3.0.0 y 4.3.1 descrito en este informe.  
**Inferencia técnica:** la tabla auxiliar y los estados de verificación necesarios para cubrir pérdida de extras, duplicados y cambios de cardinalidad.  
**Pendiente de verificación:** las operaciones y herramientas enumeradas en la matriz.

## 13. Conclusión

En ambas versiones probadas, Blender persiste Custom Properties, pero copia propiedades al duplicar Actions y no admite ponerlas directamente en NLA Track/Strip en el API probado. El exportador convierte esas estructuras en animaciones glTF con cardinalidad/contexto distinto; el importador no repuso el UUID de animation en las Actions nuevas. Para imágenes, el grafo glTF separó recursos y usos, no transportó UUID de Image/Texture/Sampler y no restituyó el UUID de Image creada desde la URI. Los extras externos desconocidos sí viajaron a Objects en el glTF mínimo, pero los recursos sin extras quedaron sin identidad.

Por tanto, una reconciliación confiable debe apoyarse en la tabla auxiliar como estrategia central, registrar representaciones múltiples y evidencia, validar colisiones y exponer incertidumbre. Esta conclusión no decide una política para operaciones de usuario ni implementa reconciliación.
