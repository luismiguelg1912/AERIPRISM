# Requisitos del modelo de superficie

Propuesta inicial para revisión. Los criterios de verificación describen qué debe comprobar cada prueba unitaria. La tabla final identifica casos existentes que se pueden enlazar mediante los identificadores de requisito.

### Carga de formatos PLY
`req~surface-model.ply-formats~1`

El modelo deberá cargar mallas trianguladas PLY 1.0 en formato ASCII, binario little-endian y binario big-endian.

Needs: utest

### Datos de la malla
`req~surface-model.mesh-data~1`

El modelo deberá exponer en solo lectura las coordenadas XYZ y las caras en el orden del archivo. Cada cara deberá contener tres índices de vértice desde cero. El modelo deberá conservar el RGB y las normales asociados a cada vértice cuando estén presentes. Un atributo ausente se representará mediante una colección vacía.

Needs: utest

### Nube de vértices
`req~surface-model.vertex-cloud~1`

El modelo deberá exponer en solo lectura los mismos vértices de la malla, en el mismo orden y con los mismos atributos. El número de puntos de la nube deberá coincidir con el número de vértices del PLY.

Needs: utest

### Rechazo de archivos inválidos
`req~surface-model.invalid-ply~1`

El modelo deberá comunicar un error de carga si el archivo no se puede abrir, si faltan datos declarados, si una cara tiene un número de índices distinto de tres o si un índice es negativo o mayor o igual que el número de vértices.

Needs: utest

### Primer impacto de un rayo
`req~surface-model.first-hit~1`

Para cada rayo válido que intersecte la malla en el sentido de su dirección, el modelo deberá devolver el punto de impacto más cercano al origen y el índice desde cero de la cara alcanzada. El punto deberá expresarse en el mismo sistema de coordenadas que la malla cargada. El rayo podrá tener una dirección no unitaria.

Needs: utest

### Correspondencia entre rayos y resultados
`req~surface-model.batch-results~1`

El modelo deberá devolver un resultado por rayo, en el orden de entrada. Si un rayo no intersecta ninguna cara en el sentido de su dirección, su resultado deberá indicar ausencia de impacto. Un lote vacío deberá producir una salida vacía.

Needs: utest

### Rechazo de rayos inválidos
`req~surface-model.invalid-rays~1`

El modelo deberá comunicar un error de entrada si un rayo tiene dirección nula o si alguna coordenada de su origen o de su dirección no es finita.

Needs: utest

## Correspondencia propuesta con pruebas unitarias

Los nombres de la tabla pertenecen a la suite `SurfaceModelTest`. Cada fila indica el criterio que debe comprobarse y, cuando procede, qué aserción falta para cubrirlo.

| Requisito | Caso unitario existente | Criterio de verificación |
|---|---|---|
| `surface-model.ply-formats` | `LoadsMeshAndReusesItsVerticesAsPointCloud`, `LoadsBinaryMeshInBothByteOrders` | Cargar una malla mínima en cada una de las tres codificaciones. |
| `surface-model.mesh-data` | `LoadsMeshAndReusesItsVerticesAsPointCloud`, `LoadsBinaryMeshInBothByteOrders` | Comparar XYZ, caras, RGB y normales con los datos del archivo y comprobar la ausencia de atributos opcionales. Falta comparar las secuencias completas para comprobar el orden de todos los elementos. |
| `surface-model.vertex-cloud` | `LoadsMeshAndReusesItsVerticesAsPointCloud` | Comprobar que la nube es la misma colección de vértices que expone la malla y que su cardinalidad coincide con el PLY. |
| `surface-model.invalid-ply` | `RejectsInvalidMeshFiles` | Comprobar el error con una ruta inexistente, una cara truncada, una cara de cuatro índices y un índice negativo o fuera de rango. |
| `surface-model.first-hit` | `ReturnsClosestForwardHitAndPreservesMissesAndInputOrder` | Lanzar un rayo no unitario contra dos caras y comprobar el índice y el punto del primer impacto en las coordenadas originales. Falta comprobar la componente Y del punto en este caso. |
| `surface-model.batch-results` | `ReturnsClosestForwardHitAndPreservesMissesAndInputOrder` | Comprobar un lote ordenado con impacto, ausencia de impacto e impacto, además del resultado de un lote vacío. |
| `surface-model.invalid-rays` | `ReturnsClosestForwardHitAndPreservesMissesAndInputOrder` | Comprobar el error con dirección nula y componentes no finitas en origen y dirección. El caso actual comprueba la dirección nula y una dirección infinita. |

## Requisitos del componente de visualización 3D

La biblioteca AERIPRISM ofrece visualización independiente de la malla triangulada y de la nube de puntos coloreada del modelo de superficie.

### Entrada de geometría desde el modelo de superficie
`req~visualization.model-input~1`

El componente de visualización de AERIPRISM deberá ofrecer operaciones independientes para mostrar una malla y una nube de puntos. Cada operación deberá aceptar la geometría ya cargada que expone el modelo de superficie. Ambas operaciones deberán poder invocarse a partir de datos en memoria.

Needs: utest

### Visualización de la malla triangulada
`req~visualization.triangle-mesh~1`

El componente deberá mostrar la malla como una superficie 3D triangulada. Cada cara visible deberá corresponder a los tres vértices indicados por su conectividad. La representación deberá conservar la geometría y las proporciones relativas de la malla.

Needs: utest, itest

### Visualización de la nube de puntos coloreada
`req~visualization.colored-point-cloud~1`

El componente deberá mostrar un punto 3D por cada posición de la nube, con el color RGB asociado a ese mismo punto. La correspondencia entre posiciones y colores deberá conservarse durante la preparación de los datos para su visualización.

Needs: utest, itest

### Verificación de la visualización

| Requisito | Prueba unitaria | Prueba de integración |
|---|---|---|
| `visualization.model-input` | Las dos pruebas de preparación construyen la geometría en memoria y la entregan al adaptador usado por cada operación. | — |
| `visualization.triangle-mesh` | `PreservesTriangleConnectivityAndRelativePositions` comprueba las posiciones relativas y los índices de dos caras con borde compartido. | `RendersTwoTriangleInteriors` comprueba píxeles de ambas caras y del fondo en una vista renderizada. |
| `visualization.colored-point-cloud` | `PreservesPointOrderAndCorrespondingRgb` comprueba el número de puntos y la correspondencia XYZ–RGB. | `RendersRgbPointsInOrder` comprueba que los puntos rojo, verde y azul aparecen en orden en la vista. |
