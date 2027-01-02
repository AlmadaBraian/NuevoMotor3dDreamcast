# CON-1 Fix6 · Propuesta histórica de colocación exacta

Alternativa A aprobada en A-149. Rige el [contrato de escena v4](PROJECT_FORMAT.md). El texto siguiente conserva la propuesta previa.

Estado propuesto para aprobación. El autor validó las 17 comprobaciones de Fix5 dentro de su alcance. Estado posterior en el [cierre formal](CIERRE_CON1.md). Este documento no cambia los contratos aprobados ni autoriza una migración.

## Decisión solicitada

Aprobar una escena v4 de uso opcional con un campo local de posición construida, propio de cada figura. Representar los nuevos pivotes de edición como datos internos de esa figura, sin crear padres reales automáticos. Mantener v1–v3 y las jerarquías existentes. No guardar referencias a vecinos ni resultados de conectividad.

## Evidencia acotada

**Geometría.** Para un tramo de longitud 4 a 30°, la proyección horizontal exacta es 2√3. Una coordenada binaria finita independiente no puede guardar ese valor. En la reproducción Plataforma de Fix5, tras compensar la unión superior, la inferior tenía una separación en X de aproximadamente 2,073 × 10⁻⁷ m según las cotas y la superior un solapamiento de aproximadamente 3,109 × 10⁻⁸ m. Ambos excluyen cero. El redondeo explica cómo se llegó a esas posiciones. La geometría guardada efectivamente no coincide.

**La jerarquía sí puede representar algunos casos.** Sean T una traslación y R una rotación simple. En orden de aplicación de derecha a izquierda, T(P) R T(v) R⁻¹ transforma un punto x en P + Rv + x. La plataforma queda horizontal y el extremo coincide por construcción. Para situar su propio borde a, aplicar primero T(−a). Los parámetros P, v y a deben ser representables. Copiar cada composición sin enlazar a la vecina preservaría la independencia. Una cadena permite repetir la construcción. Esta identidad es analítica. El evaluador de Fix5 no reduce esa composición de manera general. En particular, Arithmetic::apply en src/grid/Preparation.cpp marca la rotación no cardinal con componentes no nulas como incierta. La multiplicación visual de matrices float tampoco constituye un certificado.

**El obstáculo decisivo de v3 es la procedencia.** En EjemploRampas de Fix5, revisión 34f3df28-8314-4517-8e2e-3a04a1b378db, scene.json tiene SHA-256 be94ec62c39e2ad5739c31b60bc58b2df825bf33db72af715ce9a3feddb03410. En la copia ajustada del caso de −29,48158°, la entidad 59085de6-5bd3-42f9-a66c-f378722dca45 tiene componentes vacíos, padre nulo, editor con hidden y locked falsos, escala unitaria, giro Z de −29,48158073425293° e hijo desplazado −5 en X. No hay campo de procedencia ni de propiedad exclusiva. Un padre manual puede producir la misma información persistida. Dos historias indistinguibles exigen decisiones opuestas al ocultar, reutilizar o borrar el padre. El nombre, la forma de la rama, un prefijo del UUID y un registro de sesión no demuestran propiedad. Reservar UUID o un archivo auxiliar con esa semántica también cambiaría el contrato persistente.

Lo anterior impide satisfacer conjuntamente la transparencia después de reabrir y la protección de jerarquías manuales mediante auxiliares v3. No demuestra que toda composición geométrica sea imposible en v3. Se recomienda evitar la necesidad de identificar auxiliares nuevos almacenando la construcción en su dueño.

## Esquema propuesto, sin implementar

En una escena v4, local conserva rotation y scale. Para la traslación admite exactamente una alternativa entre position convencional y constructedPosition. No hay doble fuente de autoridad. Ejemplo ilustrativo para una figura cuyo origen coincide con el punto solicitado y cuyo eje longitudinal es X.

~~~json
{
  "constructedPosition": {
    "format": 1,
    "base": ["0", "0", "0"],
    "terms": [
      {
        "turns": [{"axis": "Z", "degrees": "30"}],
        "vector": ["4", "0", "0"]
      }
    ],
    "pivotLocal": ["0", "0", "0"]
  },
  "rotation": [0, 0, 0],
  "scale": [1, 1, 1]
}
~~~

- base y terms expresan la posición P del pivote en el marco del padre. P = base + suma de Rᵢ vᵢ. Cada secuencia de giros se aplica en el orden listado. Los escalares nuevos son cadenas decimales canónicas que denotan racionales exactos. Al copiar un float existente se conserva su valor binario exacto, sin truncarlo al texto del inspector.
- El punto local q se evalúa como P + L(q − pivotLocal), con L la rotación y escala propias existentes. Así se deduce también la traslación del origen. El pivote puede ser un punto de borde. Al colocar el extremo opuesto se incluye el vector local escalado desde el extremo fijo. Una plataforma cuyo centro no coincide con el borde usa su propio pivotLocal. La malla, la cara y los recortes usan la misma transformación. La aproximación gráfica se obtiene al final.
- Se copian constantes al confirmar. Se prohíben referencias a otras figuras, variables, fórmulas libres, recursión y ciclos. No se serializan auxiliares virtuales ni conexiones. La propiedad exclusiva nace del campo del dueño. Suprimir o reemplazar el campo descarta solo esos datos. Si se optara por padres reales harían falta rol explícito, UUID del dueño y validación de exclusividad. Esa alternativa no forma parte de la recomendación.
- Límites iniciales propuestos por posición, sujetos a validación antes de aprobar su implementación definitiva. Hasta 64 términos reducidos, ocho giros por término, 256 caracteres por escalar y 4096 bits por numerador o denominador intermedio. Validar también finitud, tamaño de entrada, escala y rango del editor. Superar el presupuesto devuelve un diagnóstico, sin redondear para aceptar ni modificar la escena.

## Certificación y edición

1. Normalizar giros del mismo eje consecutivos, inversos adyacentes, vueltas completas y cardinales exactos. Absorber escala local en el vector cuando proceda. Agrupar vectores con la misma secuencia de giros y eliminar sumas nulas. No conmutar giros distintos ni cruzar una escala no uniforme sin prueba. Limitar la reducción a esas reglas.
2. Comparar en el marco común. Una diferencia que se reduce a cero prueba igualdad. Una cota que excluye cero demuestra separación, superposición o desnivel según el eje. Si la cota contiene cero sin identidad demostrada, el resultado sigue indeterminado. La igualdad de puntos por sí sola no prueba un tramo transitable. Conservar longitud útil, interiores opuestos, altura, barrido de huella, obstáculos, exclusiones, perfil y comprobación de casillas. Reutilizar la evidencia separada de 7D.3 y Fix5.
3. Si A y B son dos destinos fijos para puntos locales a y b de una figura con transformación lineal L fija, una única traslación requiere B − A = L(b − a). Para contactos parciales evaluar los desplazamientos admisibles a lo largo del tramo común antes de declarar incompatibilidad. Si no hay solución, ofrecer mover explícitamente la pieza libre. No cambiar largo, escala o ángulo ni desplazar vecinos en segundo plano. En una cadena abierta colocar sucesivamente la figura libre. En un ciclo verificar el cierre antes de aplicar.
4. Anclar presenta posición, contactos conservados y afectados. Probar la alternativa sin alineación lateral de Fix5-D. Cancelar deja el estado previo. Confirmar aplica una sola operación reversible. Al reanclar se sustituye y normaliza la construcción propia. No se añade un pivote por operación. Si las restricciones son incompatibles, una eventual pérdida exige la revisión explícita de Fix5-D.
5. Selección, inspector y manipuladores operan sobre la figura visible. La vista avanzada muestra pivote, expresión y diagnóstico. Trasladar modifica la base. Girar y escalar conservan el pivote elegido y recalculan extremos. Al editar una rampa se respeta el extremo fijo. Una posición manual que sustituya la construcción requiere advertir pérdidas. Duplicar copia valores por cuenta propia y remapea los UUID internos habituales. Borrar respeta el tratamiento de dependencias de 7C-04. Nunca se elimina un padre v3 por inferencia.
6. En módulos, mantener la expresión en coordenadas del padre y aplicar la transformación compartida después. Recalcular contactos externos y verificar de nuevo dimensiones físicas y perfil. Al cambiar de padre, si no puede mantenerse la colocación deseada dentro del repertorio, cancelar con diagnóstico. Reabrir, deshacer, rehacer y cambiar transformaciones invalidan los resultados derivados.

## Compatibilidad, alternativas y destino

Conservar lectura y escritura de versiones previas sin cambios involuntarios. Al primer uso de esta característica, ofrecer guardar una copia v4 reversible mediante respaldo, con verificación de reapertura antes de sustituir nada. Los lectores actuales aceptan v1–v3 en src/store/SceneCodec.cpp. Una versión nueva permite que rechacen v4 en lugar de ignorar la posición. Revisar también validaciones de componentes, copias, plantillas y revisiones. No degradar a v3 salvo equivalencia demostrada. Los pivotes de Fix5 siguen visibles y protegidos. Una futura adopción manual exigiría selección explícita, comprobación de dependencias y previsualización reversible.

Alternativa mínima de alcance reducido. Mantener v3, padres visibles administrados por el usuario y rampas de vértices exactos cuando corresponda. Alternativa con marca de propiedad. Versionar solo la administración de marcos reales y certificar sus composiciones. Evita expresiones nuevas pero aumenta las ramas auxiliares, la complejidad del clonado y el riesgo de exponer cambios de jerarquía. Aumentar la precisión numérica sin representar las equivalencias no resuelve el caso general.

Para Dreamcast, evaluar y certificar en Windows los tramos estáticos, convertir en conjunto los extremos comunes y comprobar la equivalencia de las consultas y recorridos después de convertir. Mantener las identidades de las superficies. Si la cuantización altera el paso, diagnosticar la conversión y no publicar un resultado inseguro. Los cambios dinámicos necesitan una estrategia de actualización validada aparte. No se presupone álgebra exacta en la consola ni se decide formato de exportación.

## Condición de aprobación

Aprobar o rechazar la posición construida opcional en escena v4, integrada en la figura, sin nuevos padres automáticos y con protección de las jerarquías anteriores. Tras aprobar, exigir los 18 casos de Fix6-C en ambos órdenes, copias del proyecto del autor y suites Release con y sin editor antes de ofrecer un portable. No se realizaron esas pruebas en esta entrega de decisión.
