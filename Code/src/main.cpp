#include "SurfaceModel.hpp"
#include "SurfaceVisualization.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <string_view>

int main(int argc, char* argv[]) {
    const std::string_view view = argc == 3 ? argv[2] : "";
    if ((argc != 2 && argc != 3) || (argc == 3 && view != "--mesh" && view != "--cloud")) {
        std::cerr << "Uso: " << argv[0] << " <modelo.ply> [--mesh | --cloud]\n";
        return EXIT_FAILURE;
    }

    try {
        const auto model = aeriprism::SurfaceModel::loadPly(argv[1]);
        const auto& mesh = model.mesh();
        std::cout << "Modelo 3D cargado y validado\n"
                  << "Archivo: " << argv[1] << '\n'
                  << "Vértices: " << mesh.vertices.positions.size() << '\n'
                  << "Caras triangulares: " << mesh.triangles.size() << '\n'
                  << "Colores RGB por vértice: " << mesh.vertices.colors.size() << '\n'
                  << "Normales por vértice: " << mesh.vertices.normals.size() << '\n';

        if (view == "--mesh") {
            aeriprism::showMesh(mesh);
        } else if (view == "--cloud") {
            aeriprism::showPointCloud(model.vertexCloud());
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
