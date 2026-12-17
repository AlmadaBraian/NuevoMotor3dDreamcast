# Identidad persistente de subrecursos entre Blender y glTF/GLB

**Fecha de investigación:** 2026-12-15  
**Alcance experimental:** Blender 4.3.1 en Windows; inspección adicional de Blender 3.0.0.  
**Estado:** investigación técnica con pruebas locales acotadas. Los resultados describen este entorno y esta versión del exportador; no certifican todas las versiones o herramientas glTF.

## 1. Resumen ejecutivo

Las Custom Properties son un medio práctico para guardar UUID como cadenas en archivos .blend, y el exportador oficial de Blender 4.3.1 transportó ciertos UUID mediante extras de glTF/GLB. En el caso de prueba también se recuperaron los UUID puestos en nodos, malla, material y huesos al reimportar. Esto demuestra viabilidad parcial, no una identidad completa y sin colisiones.

Los límites que impiden usar extras como mecanismo único son concretos:

- Duplicar objetos y datablocks copia sus Custom Properties sin generar UUID nuevos. Las pruebas observaron colisiones tanto al duplicar el objeto como al copiar la malla.
- El exportador no transportó la propiedad de la imagen ni la del nodo de textura en el caso probado. Los recursos image y texture glTF resultantes no tenían extras.
- El exportador sí puso el UUID de Action en animation.extras, pero el importador 4.3.1 no lo restauró en la acción Blender importada.
- La identidad de un hueso se exporta en node.extras, mientras que la relación de rig se describe también por skin.joints. No existe una equivalencia uno a uno de tipos.
- Separar una malla produjo objetos y datablocks nuevos con UUID copiados. Al unir objetos, Blender conservó el objeto activo y su UUID; el objeto restante desapareció.
- session_uid no debe persistirse como identidad del catálogo. Es una propiedad de sesión y no se exporta como metadata. En Blender 3.0 ni siquiera estaba disponible. La API describe su alcance como único dentro de una sesión, no como contrato UUID portable entre aplicaciones o formatos.
- glTF admite extras en muchos elementos del modelo, pero la especificación no asigna semántica ni garantiza que importadores/exportadores de terceros los conserven.

La estrategia con mayor respaldo experimental es Custom Properties en Blender + extras cuando el exportador los emita + tabla auxiliar de correspondencias + detección explícita de colisiones y linaje. Para recursos de terceros sin UUID, asignar IDs locales en la primera importación y guardar sus correspondencias en esa tabla. La identidad debe ser una decisión del catálogo y no inferirse de nombres, índices ni session_uid.

## 2. Entorno y versiones comprobadas

| Herramienta | Versión comprobada | Resultado |
|---|---:|---|
| Blender disponible en Program Files | 4.3.1 | Ejecutable en modo background; exportador/importador glTF disponible. |
| Blender disponible en Program Files | 3.0.0 | Ejecutable; se comprobó versión y que session_uid no existe. No se ejecutó la matriz de exportación con esta versión. |
| Python externo python | 3.13.0 (32 bit) | Disponible en PATH. |
| Python Launcher py | Python 3.11 de 64 bit y Python 2.7 | Detectados. |
| Python embebido en Blender 4.3.1 | 3.11.9 | Comprobado mediante sys.version dentro de Blender. |
| Python embebido en Blender 3.0.0 | 3.9.7 | Comprobado mediante sys.version dentro de Blender. |
| Complemento oficial glTF | Incluido en Blender 4.3.1 | Se cargaron los operadores export_scene.gltf e import_scene.gltf. No se instaló nada. |

El directorio de pruebas fue %TEMP%\blender_subresource_identity_075f3ceb54884baebfb9c4e86ab90d95\. Incluye identity.blend, los .gltf/.glb exportados, copias de prueba y scripts auxiliares. No se modificaron código del proyecto ni los seis documentos principales. Blender emitió un aviso de permiso al intentar escribir su caché global de extensiones durante la importación; la importación se completó.

## 3. Documentación oficial consultada

- [Manual Blender 4.3: propiedades personalizadas](https://docs.blender.org/manual/en/4.3/files/custom_properties.html): metadata de usuario en datos compatibles de Blender.
- [Manual Blender 4.3: importador/exportador glTF 2.0](https://docs.blender.org/manual/en/4.3/addons/import_export/scene_gltf2.html): opción Include → Custom Properties, ubicación en extras, importación y límites de elementos soportados.
- [API Blender 4.3: bpy.types.ID](https://docs.blender.org/api/4.3/bpy.types.ID.html): describe session_uid como identificador único de datablock durante una sesión y de solo lectura.
- [API actual Blender: bpy.types.ID](https://docs.blender.org/api/current/bpy.types.ID.html): documenta el alcance de sesión y comportamiento al recargar en versiones actuales. No lo convierte en identificador de intercambio ni en Custom Property serializada.
- [Especificación glTF 2.0 de Khronos](https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html): extras es metadata específica de aplicación, sin semántica UUID definida por el estándar. glTF no busca retener toda la información de creación.
- [Repositorio oficial Khronos glTF-Blender-IO](https://github.com/KhronosGroup/glTF-Blender-IO): complemento Blender probado.

**Documentación oficial:** Blender describe la exportación de propiedades como aplicable a la mayoría de objetos, no todos. Khronos define extras como metadata de aplicación, no como identidad estándar.  
**Comportamiento observado:** corresponde al ejecutable Blender 4.3.1 instalado.  
**Inferencia:** la tabla auxiliar es necesaria para elementos sin transporte o retorno comprobado y para reconciliar cambios estructurales.  
**Pendiente:** repetir con versiones de Blender admitidas por el producto y con otros importadores/exportadores.

## 4. Objetos, datablocks, instancias y glTF

En Blender, Object es una instancia colocada en la escena y puede apuntar a un datablock de datos. Dos objetos distintos pueden compartir el mismo Mesh. Así se comprobó con ObjA y ObjB. El objeto tiene UUID propio; el datablock compartido tiene otro UUID y una sola identidad, independiente del número de objetos que lo referencien.

En glTF, los nodos nodes instancian mallas mediante un índice mesh. La prueba conservó dos nodos apuntando al mismo elemento de meshes; la relación compartida sobrevivió. Un glTF mesh contiene primitives; las primitivas no son datablocks Blender independientes en esta correspondencia y no recibieron extras separados. Geometría, materiales, índices y atributos también se convierten a la representación glTF.

Un armature Blender produce nodos de huesos y un objeto skin que referencia esos nodos mediante joints. Un Action puede transformarse en una animación glTF con varios canales y samplers; no equivale a un solo nodo. Colecciones Blender son agrupadores de autoría, sin equivalente general obligatorio en el grafo runtime. Texturas Blender suelen ser nodos de un árbol de material que referencian datablocks Image; glTF separa texture, image y sampler.

Por ello, el mapeo debe registrar relaciones entre entidades de origen y destino (posiblemente uno a muchos, muchos a uno o sin contraparte), no igualdades entre tipos.

## 5. Capacidades de Custom Properties

**Comprobado experimentalmente en 4.3.1:** se asignaron UUID en formato de cadena a Object, Mesh, Material, Armature, Bone, Action, Collection, Camera, Light, Image y nodos de textura. Las cadenas se leyeron después. Bone no expuso session_uid, mientras los datablocks basados en ID sí.

**Documentación:** las Custom Properties admiten valores compatibles con ID Properties. Un UUID string es un valor simple. No son atributos libres exportables en todos los elementos: el exportador filtra valores a JSON y puede ignorar valores no representables.

**Guardado y renombrado:** guardar identity.blend, cerrar el proceso y reabrirlo en otro conservó las propiedades UUID de los datablocks con usuarios y huesos. Renombrar ObjA y SharedMesh no cambió los UUID; el GLB reexportado usó nombres nuevos y mantuvo los UUID exportables. No se probaron bibliotecas enlazadas/overrides ni datablocks eliminados sin usuarios.

**Duplicación observada:**

| Acción | Resultado |
|---|---|
| Object.copy() con el mismo datablock | El objeto duplicado recibió el mismo UUID de objeto. |
| Mesh.copy() | El datablock copiado recibió el mismo UUID de malla. |
| Copia independiente | La propiedad de la copia siguió igual; Blender no creó UUID nuevo. |
| Separar malla desconectada | Los dos objetos y datablocks resultantes conservaron los UUID originales. |
| Copia para aplicar modificador | La copia de datablock también heredó el UUID. |

Las colisiones deben detectarse antes de confiar en referencias. La resolución debe ser explícita: proponer qué elemento retiene el UUID original y cuáles reciben UUID nuevos, y registrar linaje.

**Modificador:** aplicar Bevel a la malla compartida falló con “Modifiers cannot be applied to multi-user data”. Tras hacer una copia independiente, el modificador se aplicó y la propiedad UUID copiada permaneció. Esto demuestra persistencia del valor, no que siga representando exactamente la misma geometría según la semántica del catálogo.

**Unión:** al unir objetos, Blender eliminó el objeto fuente y mantuvo el objeto activo ObjA con su UUID. No se creó automáticamente UUID compuesto ni linaje. El resultado depende del objeto activo y no debe tomarse como política de identidad del producto.

**Eliminación y recreación:** no se ejecutó como operación controlada independiente. No hay mecanismo observado que impida reasignar por error el UUID eliminado; requiere política del catálogo.

## 6. Exportación glTF y GLB

Se usó export_extras=True, equivalente a Include → Custom Properties. Se exportaron out.gltf y out.glb; se inspeccionó el JSON de .gltf y el chunk JSON de GLB. Los recursos relevantes y sus extras coincidieron.

| Blender | Resultado glTF observado | Resultado |
|---|---|---|
| Object | nodes[i].extras.catalog_uuid | Sí en objetos de malla, rig, cámara y luz. |
| Mesh | meshes[i].extras.catalog_uuid | Sí. Dos nodos compartieron un único mesh. |
| Material | materials[i].extras.catalog_uuid | Sí. |
| Bone | nodes[i].extras.catalog_uuid del nodo del hueso | Sí. |
| Action | animations[i].extras.catalog_uuid | Sí al exportar; no se restauró al importar. |
| Camera datablock | cameras[i].extras.catalog_uuid | Sí; el nodo de cámara también tuvo extras propios. |
| Light datablock | KHR_lights_punctual.lights[i].extras.catalog_uuid | Sí en la extensión del GLB/glTF de prueba; el nodo Light también tuvo extras propios. |
| Collection | No en la exportación estándar de escena probada. | El manual documenta que el exportador de colección coloca propiedades de colección en extras de escena. |
| Image / Texture / ShaderNodeTexImage | images[], textures[] y samplers[] sin extras pese a asignar UUID y usar la imagen en un material. | Sin transporte observado. |
| Skin | No recibió la propiedad del datablock Armature. | Identidad del rig sí quedó en node, no como ID de skin. |
| Primitive | Sin extras en primitive exportada; no se probó ID independiente desde Blender. | Tabla auxiliar u otro mecanismo. |
| Animation channel/target | Sin ID individual asignado. Canales usan referencias de nodo internas. | No se probó ID propio. |
| Accessor / BufferView / Sampler | Sin datablock Blender correspondiente en esta prueba. | Si fueran subrecursos, usar tabla o metadata específica. |

Fragmento representativo del JSON observado:

~~~json
{
  "nodes": [
    {
      "name": "ObjA",
      "mesh": 0,
      "extras": {"catalog_uuid": "aeee1041-1240-4c26-94f9-277e24749da3"}
    },
    {
      "name": "BoneA",
      "children": [2],
      "extras": {"catalog_uuid": "95da75af-84cf-48f0-8e55-91c4653dba14"}
    }
  ],
  "meshes": [
    {"name": "SharedMesh", "extras": {"catalog_uuid": "c97c48ae-e68b-47d1-a033-aaecdabdc613"}}
  ],
  "materials": [
    {"name": "MatA", "extras": {"catalog_uuid": "4e3cb15b-f395-4a80-b167-76d19de7627d"}}
  ],
  "animations": [
    {"name": "ActionA", "extras": {"catalog_uuid": "8f274fd6-bd61-4cd2-a500-c5a248be28ae"}}
  ]
}
~~~

La estructura se reduce para mostrar solo propiedades relevantes. GLB es un contenedor binario que incluye JSON y buffers; en este caso .gltf y .glb conservaron los mismos extras. Datos binarios e imágenes pueden empaquetarse en GLB.

La documentación oficial dice que la mayoría de propiedades se exportan, lo que coincide con la cobertura parcial observada. No se extrapola a todas las categorías.

## 7. Pruebas experimentales y resultados

| Prueba | Resultado |
|---|---|
| A. Persistencia .blend | UUID en datablocks/huesos se conservaron tras cerrar el proceso y reabrir. |
| B. Renombrado | UUID sobrevivieron al renombrado de objeto y malla; exportación reflejó nombres nuevos y mantuvo UUID. |
| C. Duplicación | UUID se copiaron al duplicar objetos/datablocks y al separar; colisiones confirmadas. |
| D. Datos compartidos | Dos objetos compartieron Mesh; glTF mantuvo dos nodos con un índice mesh y un meshes[]. |
| E. Modificación estructural | Modificador falló sobre datos multiusuario; tras hacer copia se aplicó conservando el UUID heredado. Separar duplicó UUID. Unir conservó objeto activo y eliminó el otro. No se probó editar materiales por separado. |
| F. Retorno .gltf | UUID de nodos/objetos, malla, material y huesos se recuperaron. El UUID Action no regresó como propiedad; acción importada ActionA_ObjA sin UUID. |
| F. Retorno .glb | UUID de nodos, malla y material se recuperaron; acción importada sin UUID. |
| G. Terceros sin UUID | No se importó un archivo independiente de terceros. La estrategia local se evalúa conceptualmente abajo; requiere pruebas con importadores/versiones. |

Los session_uid observados fueron números de sesión. No se guardaron comparaciones completas entre procesos como prueba de persistencia. Lo decisivo para el catálogo es que session_uid es de solo lectura, de alcance de sesión, cambia entre versiones (inexistente en 3.0), no tiene ubicación estándar en glTF y no reemplaza UUID de metadata.

## 8. Tabla de correspondencias Blender/glTF

| Concepto catálogo | Origen Blender | Destino glTF/GLB | Evidencia y política sugerida |
|---|---|---|---|
| Instancia de objeto | Object | node | Directo en caso simple; node también puede representar hueso. Registrar tipo y referencia técnica. |
| Geometría reutilizable | Mesh | mesh | Compartición conservada; duplicar/separar puede generar nuevas mallas. |
| Sección geometría/material | caras/slots de Mesh | mesh.primitives[] | Sin ID probado. Asociar mediante tabla, no índice permanente. |
| Material | Material | material | UUID exportado e importado. Conversión de nodos puede alterar cardinalidad. |
| Rig | Object + Armature | node + skin + nodos-joint | Múltiples elementos sin correspondencia directa Armature → Skin. |
| Hueso | Bone | joint node listado en skin.joints | UUID en extras del nodo probado; distinto del UUID de skin. |
| Acción | Action / NLA | animation | UUID exportado pero no importado como propiedad. Tabla necesaria. |
| Canal/target | curvas/canales derivados | animation.channels[], target node | Sin ID propio probado; muestreo puede expandirlos. |
| Cámara | Camera + Object | camera + node | Dos UUID posibles y separados. |
| Luz | Light + Object | KHR_lights_punctual + node | UUID de datablock comprobado en extras de la luz y UUID de objeto en extras del nodo; guardar ambos por separado. |
| Imagen/textura | Image y shader nodes | image + texture + sampler | Sin extras observados; identidad auxiliar requerida. |
| Colección | Collection | Sin equivalente core | No exportada estándar; caso colección exportada usa extras de scene. |
| Accessor/BufferView | No usualmente objeto de autoría | arrays glTF | Construcciones derivadas sin contraparte directa; identificarlas solo si el catálogo las necesita. |

## 9. Estrategias alternativas

| Alternativa | Ventajas / cobertura | Riesgos, duplicación, fusión/división y retorno | Complejidad |
|---|---|---|---|
| A. UUID solo en Custom Properties Blender | Simple; persistencia y renombrado comprobados; cubre datablocks y Bone probados. | Duplicación copia UUID; no sirve fuera de .blend; no cubre todos los elementos ni retorno desde formatos externos. Cambios estructurales ambiguos. | Baja |
| B. UUID en propiedades + extras glTF | Transporte probado para node, mesh, material, hueso-node, camera y animation. | No hay garantía de otros programas; imagen/texture sin extras; Action no regresó; primitivas/canales sin ID probado. Colisiones continúan. | Media |
| C. UUID + extras + tabla de correspondencias | Cubre pérdidas, cardinalidad variable, fuentes, relaciones, procedencia, conflictos y estado de verificación. | Requiere reconciliación; no emparejar por nombre/índice; conflictos requieren resolución. | Media-alta |
| D. ID local inicial para terceros + tabla | Da identidad de catálogo a recursos sin UUID propio. | Sin UUID de origen no hay certeza universal ante remodelado, reordenamiento o reemplazo. Hash aporta evidencia, no identidad. Ambigüedad necesita intervención. | Media-alta |

### Recomendación técnica

Adoptar C como diseño candidato y aplicar D al importar material sin UUID, sin dar por probada reconciliación automática de versiones. Guardar UUID en Custom Properties donde Blender lo permita; exportar como extras cuando el elemento correcto los reciba; mantener tabla con UUID padre/subrecurso, tipo lógico, fuente, identificador de origen, referencia destino, procedencia, relaciones y verificación. Validar unicidad en cada import/export y declarar identidad faltante o conflicto.

En fusiones, asignar UUID nuevo si el resultado deja de ser semánticamente el mismo elemento, con linaje a entradas. En divisiones, asignar IDs nuevos y registrar predecesor; retener el original solo para una parte mediante regla explícita. No adoptar la regla accidental observada de “objeto activo conserva ID”.

## 10. Problemas detectados y resolución propuesta

- **UUID duplicados:** validar unicidad por ámbito y tipo. Presentar afectados; no reasignar silenciosamente. Elegir explícitamente quién retiene el UUID y registrar los nuevos UUID y linaje.
- **Elemento sin UUID:** asignar uno local al incorporarlo y guardar asociación a identificador de origen y evidencia. Si no se reconcilia con seguridad en otra importación, marcar pendiente o pedir resolución.
- **Elemento eliminado:** conservar diagnóstico/historial y detectar referencias rotas; no reutilizar UUID automáticamente.
- **Elemento recreado:** UUID nuevo por defecto. Continuidad solo con decisión explícita, nunca por nombre coincidente.
- **Fusión/división:** UUID nuevos donde cambia identidad semántica y registro de predecesores/sucesores.
- **Estructura modificada:** registrar cambio de cardinalidad y relación; no inferir identidad de índices. Aceptar estado ambiguo.
- **Nueva versión del modelo:** comparar UUID embebidos, tabla anterior, tipo, relaciones y evidencia. Clasificar coincidencia, ausente, duplicado, añadido, eliminado o ambiguo. Pedir resolución cuando sea ambiguo.
- **Índices técnicos glTF:** útiles solo dentro de una versión identificada del archivo; cambian al reconstruirlo y no son identidad persistente.

## 11. Modelo conceptual de correspondencias

Sin fijar formato físico, cada registro o relación podría guardar:

- UUID del recurso padre y UUID propio del subrecurso.
- Tipo lógico (objeto, geometría, material, hueso, clip, imagen u otro).
- Origen: Blender, GLTF, GLB o tercero; versión/herramienta si se conoce.
- Referencia técnica de origen con alcance explícito; rutas e índices son localizadores, no identidad.
- Identificador externo si existe.
- Relaciones: instancia usa geometría, nodo usa mesh, hueso pertenece a skin, material en primitive, acción anima target.
- Procedencia/estado: asignado localmente, embebido, recuperado, inferido o confirmado; verificado, faltante, duplicado, ambiguo o pendiente.
- Linaje con operación, fecha y recursos de origen/destino.

La tabla puede guardar nombres como observación diagnóstica, pero no los trata como identidad.

## 12. Aspectos pendientes de más pruebas

1. Repetir export/import en Blender 3.0, en la versión elegida para el producto y futuras versiones que se soporten.
2. Probar metadata de colecciones por modo de exportación.
3. Probar acciones/NLA, selección parcial, colección, jerarquía aplanada y modificadores en más recursos.
4. Completar edición de materiales y operaciones de modificadores en activos variados.
5. Probar recursos glTF de terceros sin UUID y round trip desde otras herramientas.
6. Diseñar reconciliación entre modelos remodelados, índices reordenados, materiales fusionados y mallas divididas.
7. Comprobar bibliotecas enlazadas, overrides, append, copy/paste, undo/redo, guardar como y migraciones.
8. Decidir si primitives/canales/accessors son subrecursos visibles o detalles técnicos derivados.

## 13. Impacto potencial en el contrato lógico del catálogo

La identidad compuesta UUID del recurso padre + UUID propio del subrecurso sigue siendo viable como contrato del catálogo, pero no puede equivaler a una ruta interna Blender ni a índice glTF. El contrato debe aceptar correspondencias uno-a-muchos, muchos-a-uno, inexistentes y pendientes; tipo y procedencia son datos esenciales.

Los importadores deben distinguir UUID embebido, local asignado, duplicado y no recuperado. No deben modificar silenciosamente el recurso para ocultar conflicto. Las consultas deben exponer verificación e incertidumbre. El manifiesto de conversión debe conservar asociación entre UUID lógico y cada representación derivada. La estrategia es compatible con las decisiones documentales revisadas sobre UUID propio, resolución explícita de duplicados, IDs locales y linaje; el transporte extras es condicional y la tabla es necesaria para reconstruir referencias de forma confiable.

## 14. Conclusión: comprobado y pendiente

**Comprobado experimentalmente:** Blender 4.3.1 guarda UUID string como Custom Properties en los tipos probados; los conserva al reabrir y renombrar; copia UUID al duplicar y separar; exporta UUID de nodos, malla, material, huesos/nodos, cámara y animación a extras en ambos formatos; conserva instancias de malla compartida; importa varios UUID; no restaura UUID de Action; y no exportó metadata de imagen/textura en el caso probado.

**Confirmado por documentación oficial:** Custom Properties se exportan desde la mayoría de objetos al activar la opción; extras es metadata de aplicación sin semántica estándar; glTF representa nodos, mallas, primitivas, skin, materiales, animaciones, imágenes y texturas por separado; session_uid tiene alcance de sesión, no es UUID del catálogo.

**Inferido técnicamente:** se necesita tabla auxiliar para cobertura y reconciliación; duplicados requieren resolución explícita; fusiones/divisiones deben registrar linaje; IDs locales ayudan con terceros, pero reconciliación necesita evidencia.

**Pendiente:** cobertura por categoría/versiones, luces y colecciones, terceros, operaciones estructurales restantes y subrecursos como primitives/canales.

**Resultado:** el mecanismo conceptual es implementable con límites claros, pero no como garantía universal basada solo en Custom Properties y extras. La decisión de UUID propios puede mantenerse como contrato lógico; interoperabilidad confiable exige tabla de correspondencias, validación de colisiones y resolución explícita de ambigüedades.


