workspace "AERIPRISM" "Arquitectura del ejecutable de validación y del modelo de superficie 3D, con una propuesta de proyección de anotaciones." {
    model {
        aeriprism = softwareSystem "AERIPRISM" "Proyección y reproyección de imágenes aéreas." {
            cli = container "aeriprism_main" "Recibe la ruta de un PLY y muestra el resumen de la malla validada o un error de carga." "C++17 / CLI" {
                properties {
                    "Punto de entrada" "Code/src/main.cpp"
                    "Ejecutable" "Code/build/aeriprism_main"
                }
            }

            backend = container "Biblioteca AERIPRISM" "Biblioteca que relaciona imágenes aéreas con una superficie 3D." "C++17" {
                surface = component "Modelo de superficie" "Carga una malla PLY triangulada y ofrece acceso a su geometría e intersecciones con rayos." "C++17 / Open3D" {
                    properties {
                        "Interfaz pública" "aeriprism::SurfaceModel (Code/include/SurfaceModel.hpp)"
                        "Implementación" "Code/src/SurfaceModel.cpp"
                        "Lector PLY interno" "Code/src/PlyMeshReader.cpp y Code/include/internal/PlyMeshReader.hpp"
                        "Referencia MATLAB" "Código/modelo.m"
                        "Datos" "Vértices XYZ, caras de tres índices desde cero, RGB por vértice y normales si están presentes."
                        "Carga" "loadPly(path) acepta PLY 1.0 ASCII y binario de ambos órdenes de bytes. Lanza std::runtime_error ante archivos ilegibles, caras no triangulares o índices inválidos."
                        "Acceso" "mesh() expone la malla en solo lectura. vertexCloud() expone los mismos vértices y sus colores, sin muestrear las caras."
                        "Intersección" "firstHits(rays) devuelve un resultado por rayo, en el orden de entrada. Cada resultado contiene el punto 3D y el índice de la cara del primer impacto, o indica que el rayo no corta la superficie."
                        "Rayos inválidos" "firstHits rechaza orígenes o direcciones no finitos y direcciones nulas mediante std::invalid_argument."
                        "Escena de intersección" "Open3D RaycastingScene usa coordenadas locales Float32. La escena se reutiliza entre lotes y los impactos se devuelven en el sistema de coordenadas original."
                        "Requisitos propuestos" "Specs/specs.md (req~surface-model.ply-formats~1, req~surface-model.mesh-data~1, req~surface-model.vertex-cloud~1, req~surface-model.invalid-ply~1, req~surface-model.first-hit~1, req~surface-model.batch-results~1, req~surface-model.invalid-rays~1)"
                        "Visualización" "El consumidor puede dibujar la malla o la nube de vértices a partir de los datos expuestos."
                    }
                }

                projection = component "Proyección de anotaciones" "Construye rayos a partir de píxeles y la geometría de cámara para proyectar las anotaciones sobre la superficie." "C++17" {
                    tags "Propuesto"
                    properties {
                        "Referencia MATLAB" "Código/proyecciones.m (proyectaVertices)"
                    }
                }

                projection -> surface "Consulta el primer impacto de cada rayo sobre la malla."
            }

            cli -> backend "Usa la biblioteca para cargar y validar el PLY." "Enlace estático C++"
            cli -> surface "Carga la malla con loadPly(path) y consulta su geometría con mesh()." "API C++"
        }
    }

    views {
        container aeriprism "AeriprismContainers" "Ejecutable de validación de PLY y biblioteca C++." {
            include cli backend
            autoLayout lr
        }

        component backend "SurfaceModelComponents" "Modelo de superficie y su uso en la proyección de anotaciones." {
            include cli surface projection
            autoLayout lr
        }
    }
}
