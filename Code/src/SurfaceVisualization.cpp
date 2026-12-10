#include "SurfaceVisualization.hpp"

#include "internal/VisualizationGeometry.hpp"

#include <open3d/visualization/utility/DrawGeometry.h>

#include <cmath>
#include <limits>
#include <stdexcept>

namespace aeriprism {
namespace {

std::vector<Eigen::Vector3d> displayPositions(const std::vector<SurfaceModel::Point>& points) {
    if (points.empty()) {
        throw std::invalid_argument("the geometry has no vertices");
    }

    // The OpenGL shaders use float coordinates. Translate the geometry so a
    // large common world offset does not hide small differences between points.
    const auto& origin = points.front();
    std::vector<Eigen::Vector3d> positions;
    positions.reserve(points.size());
    for (const auto& point : points) {
        Eigen::Vector3d local;
        for (std::size_t axis = 0; axis < point.size(); ++axis) {
            local[axis] = point[axis] - origin[axis];
            if (!std::isfinite(local[axis]) ||
                std::abs(local[axis]) > std::numeric_limits<float>::max()) {
                throw std::invalid_argument("a position is outside the display coordinate range");
            }
        }
        positions.push_back(local);
    }
    return positions;
}

} // namespace

namespace detail {

std::shared_ptr<open3d::geometry::TriangleMesh> makeDisplayMesh(const SurfaceModel::Mesh& mesh) {
    if (mesh.triangles.empty()) {
        throw std::invalid_argument("the mesh has no faces");
    }

    auto geometry = std::make_shared<open3d::geometry::TriangleMesh>();
    geometry->vertices_ = displayPositions(mesh.vertices.positions);
    geometry->triangles_.reserve(mesh.triangles.size());
    for (const auto& triangle : mesh.triangles) {
        Eigen::Vector3i indices;
        for (std::size_t corner = 0; corner < triangle.size(); ++corner) {
            const auto index = triangle[corner];
            if (index >= geometry->vertices_.size() ||
                index > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
                throw std::invalid_argument("the mesh has a face with an invalid vertex index");
            }
            indices[corner] = static_cast<int>(index);
        }
        geometry->triangles_.push_back(indices);
    }
    geometry->ComputeVertexNormals();
    return geometry;
}

std::shared_ptr<open3d::geometry::PointCloud> makeDisplayCloud(const SurfaceModel::VertexCloud& cloud) {
    if (!cloud.colors.empty() && cloud.colors.size() != cloud.positions.size()) {
        throw std::invalid_argument("the point cloud must have one RGB color per position when colors are present");
    }

    auto geometry = std::make_shared<open3d::geometry::PointCloud>();
    geometry->points_ = displayPositions(cloud.positions);
    geometry->colors_.reserve(cloud.colors.size());
    constexpr double maxChannel = std::numeric_limits<std::uint8_t>::max();
    for (const auto& color : cloud.colors) {
        geometry->colors_.emplace_back(color[0] / maxChannel, color[1] / maxChannel, color[2] / maxChannel);
    }
    return geometry;
}

} // namespace detail

void showMesh(const SurfaceModel::Mesh& mesh) {
    const auto geometry = detail::makeDisplayMesh(mesh);
    constexpr bool showPointNormals = false;
    constexpr bool showWireframe = false;
    constexpr bool showBackFaces = true;
    if (!open3d::visualization::DrawGeometries({geometry}, "AERIPRISM - Malla 3D",
                                               1024, 768, 50, 50,
                                               showPointNormals, showWireframe, showBackFaces)) {
        throw std::runtime_error("could not display the 3D mesh; check the graphical session");
    }
}

void showPointCloud(const SurfaceModel::VertexCloud& cloud) {
    const auto geometry = detail::makeDisplayCloud(cloud);
    if (!open3d::visualization::DrawGeometries({geometry}, "AERIPRISM - Nube de puntos", 1024, 768)) {
        throw std::runtime_error("could not display the point cloud; check the graphical session");
    }
}

} // namespace aeriprism
