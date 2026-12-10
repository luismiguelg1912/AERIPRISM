# Cabeceras de AERIPRISM

## SurfaceModel.hpp

Declara `aeriprism::SurfaceModel`, la interfaz pública para cargar una superficie triangulada, consultar su geometría y calcular el primer impacto de cada rayo sobre ella. Se utiliza desde C++17 con `#include "SurfaceModel.hpp"`.

La clase declara los tipos de datos que emplea su interfaz.

| Tipo | Contenido |
|---|---|
| `Point` | Tres componentes de tipo `double`. Se usa para posiciones, normales y direcciones. |
| `Color` | Tres canales de ocho bits en orden RGB. |
| `Triangle` | Tres índices de vértice, numerados desde cero. |
| `VertexCloud` | Posiciones y, si están disponibles, normales y colores por vértice. Cada atributo presente sigue el orden de las posiciones. Si falta un atributo, su vector está vacío. |
| `Mesh` | La nube de vértices y el vector de caras triangulares. |
| `Ray` | Origen y dirección del rayo, ambos en el sistema de coordenadas de la malla. |
| `Hit` | Punto de impacto en el sistema de coordenadas de la malla e índice de la cara alcanzada, numerado desde cero. |

### `static SurfaceModel loadPly(const std::filesystem::path& path)`

- **Entrada**. Ruta al archivo de malla PLY 1.0, en ASCII o en binario little-endian o big-endian.
- **Salida**. Una instancia de `SurfaceModel` que contiene la malla y la escena de intersección asociada.
- **Comportamiento**. Lee y valida las posiciones, las caras y los atributos por vértice. Registra los triángulos en una escena de Open3D que se reutiliza en las consultas de rayos.
- **Errores**. Lanza `std::runtime_error` si la lectura falla, faltan datos necesarios, la malla contiene caras no triangulares o índices inválidos, o sus coordenadas locales quedan fuera del rango que admite Open3D.

### `const Mesh& mesh() const noexcept`

- **Entrada**. Ningún argumento explícito. Se llama sobre un modelo cargado.
- **Salida**. Referencia de solo lectura a la malla del modelo.
- **Comportamiento**. Da acceso a las posiciones y atributos de los vértices y a la conectividad de las caras, en el orden del archivo y sin copiar los datos. La referencia depende de la vida útil de la malla que posee el modelo.

### `const VertexCloud& vertexCloud() const noexcept`

- **Entrada**. Ningún argumento explícito. Se llama sobre un modelo cargado.
- **Salida**. Referencia de solo lectura a `mesh().vertices`.
- **Comportamiento**. Expone la colección original de vértices directamente. Cada vértice de la malla corresponde a un punto de la nube. La referencia depende de la vida útil de la malla que posee el modelo.

### `std::vector<std::optional<Hit>> firstHits(const std::vector<Ray>& rays) const`

- **Entrada**. Lote de rayos con orígenes finitos y direcciones finitas y no nulas. Las direcciones pueden tener cualquier longitud distinta de cero.
- **Salida**. Un resultado por rayo, en el mismo orden del lote. Un `Hit` contiene el punto y el índice de la cara del primer impacto. `std::nullopt` indica que el rayo no alcanza la malla en el sentido de su dirección. Un lote vacío devuelve un vector vacío.
- **Comportamiento**. Normaliza las direcciones y consulta la escena de Open3D en coordenadas locales de precisión simple. Devuelve cada impacto en las coordenadas originales de la malla.
- **Errores**. Lanza `std::invalid_argument` si el origen o la dirección de algún rayo tiene componentes no finitas, la dirección es nula o el origen queda fuera del rango de coordenadas locales que admite Open3D.

### `explicit SurfaceModel(std::shared_ptr<const Data> data)`

Constructor privado que utiliza `loadPly()`.

- **Entrada**. Puntero compartido a los datos del modelo ya preparados. Incluyen la malla y la escena de intersección.
- **Resultado**. Una instancia que conserva la propiedad compartida de esos datos.
- **Comportamiento**. Transfiere el puntero recibido al miembro interno `data_`.

## internal/PlyMeshReader.hpp

Declara el lector PLY interno que usa `SurfaceModel::loadPly()`. Su responsabilidad es convertir el archivo en la estructura `SurfaceModel::Mesh`. La creación de la escena de intersección se realiza después, en `SurfaceModel`.

### `SurfaceModel::Mesh readPlyMesh(const std::filesystem::path& path)`

- **Entrada**. Ruta a un archivo PLY 1.0 en ASCII o binario, con al menos un vértice y una cara triangular.
- **Salida**. Una malla por valor con posiciones XYZ, caras de tres índices desde cero y, cuando estén presentes, RGB y normales por vértice. Si el archivo carece de alguno de esos atributos opcionales, el vector correspondiente queda vacío.
- **Comportamiento**. Lee la cabecera para determinar la codificación y el orden de las propiedades. Valida los datos de vértice y los índices de cada cara, y conserva el orden de vértices y caras del archivo.
- **Errores**. Lanza `std::runtime_error` con la ruta y el motivo cuando el archivo no se puede leer o su formato, sus datos o su conectividad no son válidos.

## SurfaceVisualization.hpp

Declara las operaciones públicas de visualización de la biblioteca AERIPRISM. Reciben datos en memoria del modelo de superficie y abren una ventana interactiva de Open3D. Se invocan desde el hilo principal de una sesión gráfica con OpenGL.

### `void showMesh(const SurfaceModel::Mesh& mesh)`

- **Entrada**. La malla con posiciones XYZ y conectividad triangular.
- **Salida**. Una ventana con la superficie triangulada. La función retorna al cerrar la ventana.
- **Comportamiento**. Prepara la geometría sin modificar la malla de entrada y representa las caras de ambos lados.
- **Errores**. Lanza `std::invalid_argument` si faltan vértices o caras, una cara contiene un índice inválido o las posiciones exceden el rango representable. Lanza `std::runtime_error` si el visor no puede mostrar la malla.

### `void showPointCloud(const SurfaceModel::VertexCloud& cloud)`

- **Entrada**. Posiciones XYZ y, si están disponibles, colores RGB por vértice.
- **Salida**. Una ventana con la nube de puntos. La función retorna al cerrar la ventana.
- **Comportamiento**. Dibuja un punto por posición con su RGB. Si la nube no contiene colores, usa el color predeterminado del visor.
- **Errores**. Lanza `std::invalid_argument` si no hay posiciones, el rango de coordenadas no es representable o la colección de colores presente no coincide en longitud con las posiciones. Lanza `std::runtime_error` si el visor no puede mostrar la nube.

## internal/VisualizationGeometry.hpp

Declara las funciones internas que convierten geometría de AERIPRISM al formato del visor Open3D. Preparan los datos en coordenadas locales respecto al primer vértice para reducir la pérdida de precisión cuando la malla utiliza coordenadas globales de gran magnitud.

### `makeDisplayMesh(const SurfaceModel::Mesh& mesh)`

- **Entrada**. Malla triangulada en memoria.
- **Salida**. Puntero compartido a una `open3d::geometry::TriangleMesh`.
- **Comportamiento**. Convierte las posiciones a coordenadas locales, comprueba los índices, conserva la conectividad y calcula normales para el renderizado.

### `makeDisplayCloud(const SurfaceModel::VertexCloud& cloud)`

- **Entrada**. Nube en memoria con posiciones y RGB opcional.
- **Salida**. Puntero compartido a una `open3d::geometry::PointCloud`.
- **Comportamiento**. Convierte las posiciones a coordenadas locales y los canales RGB de `[0, 255]` a `[0, 1]`, conservando el orden y la correspondencia entre posiciones y colores.
