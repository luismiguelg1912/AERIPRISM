#include "SurfaceModel.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Uso: " << argv[0] << " <modelo.ply>\n";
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
    } catch (const std::exception& error) {
        std::cerr << "Error al cargar el modelo 3D: " << error.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
