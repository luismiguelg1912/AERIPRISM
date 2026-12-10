#include "SurfaceModel.hpp"
#include "internal/PlyMeshReader.hpp"

#include <open3d/core/Tensor.h>
#include <open3d/t/geometry/RaycastingScene.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <mutex>
#include <stdexcept>
#include <utility>

namespace aeriprism {
namespace {

float backendCoordinate(double coordinate) {
    if (!std::isfinite(coordinate) || std::abs(coordinate) > std::numeric_limits<float>::max()) {
        throw std::invalid_argument("coordinate exceeds the Open3D Float32 range");
    }
    return static_cast<float>(coordinate);
}

SurfaceModel::Point unitDirection(const SurfaceModel::Point& direction) {
    SurfaceModel::Point scaled;
    double largest = 0;
    for (double component : direction) {
        if (!std::isfinite(component)) throw std::invalid_argument("direction must be finite");
        largest = std::max(largest, std::abs(component));
    }
    if (largest == 0) throw std::invalid_argument("direction must be nonzero");
    for (std::size_t axis = 0; axis < scaled.size(); ++axis) {
        scaled[axis] = direction[axis] / largest;
    }
    const double length = std::hypot(scaled[0], scaled[1], scaled[2]);
    for (double& component : scaled) component /= length;
    return scaled;
}

} // namespace

struct SurfaceModel::Data {
    explicit Data(Mesh source) : mesh(std::move(source)), offset(mesh.vertices.positions.front()) {
        using namespace open3d::core;

        // Work in mesh-local coordinates to avoid losing small features when
        // projected world coordinates have a large common offset.
        Tensor positions({static_cast<std::int64_t>(mesh.vertices.positions.size()), 3}, Float32);
        auto* xyz = positions.GetDataPtr<float>();
        for (const auto& point : mesh.vertices.positions) {
            for (std::size_t axis = 0; axis < point.size(); ++axis) {
                *xyz++ = backendCoordinate(point[axis] - offset[axis]);
            }
        }

        Tensor triangles({static_cast<std::int64_t>(mesh.triangles.size()), 3}, UInt32);
        auto* indices = triangles.GetDataPtr<std::uint32_t>();
        for (const auto& triangle : mesh.triangles) {
            for (auto index : triangle) *indices++ = static_cast<std::uint32_t>(index);
        }
        scene.AddTriangles(positions, triangles);
    }

    Mesh mesh;
    Point offset;
    mutable std::mutex sceneMutex;
    mutable open3d::t::geometry::RaycastingScene scene;
};

SurfaceModel::SurfaceModel(std::shared_ptr<const Data> data) : data_(std::move(data)) {}

SurfaceModel SurfaceModel::loadPly(const std::filesystem::path& path) {
    auto mesh = readPlyMesh(path);
    try {
        return SurfaceModel(std::make_shared<Data>(std::move(mesh)));
    } catch (const std::invalid_argument& error) {
        throw std::runtime_error("PLY " + path.string() + ": " + error.what());
    }
}

const SurfaceModel::Mesh& SurfaceModel::mesh() const noexcept {
    return data_->mesh;
}

const SurfaceModel::VertexCloud& SurfaceModel::vertexCloud() const noexcept {
    return mesh().vertices;
}

std::vector<std::optional<SurfaceModel::Hit>>
SurfaceModel::firstHits(const std::vector<Ray>& rays) const {
    using namespace open3d::core;
    std::vector<std::optional<Hit>> results(rays.size());
    if (rays.empty()) return results;

    Tensor rayBatch({static_cast<std::int64_t>(rays.size()), 6}, Float32);
    auto* values = rayBatch.GetDataPtr<float>();
    for (const auto& ray : rays) {
        const auto direction = unitDirection(ray.direction);
        for (std::size_t axis = 0; axis < ray.origin.size(); ++axis) {
            values[axis] = backendCoordinate(ray.origin[axis] - data_->offset[axis]);
            values[axis + 3] = static_cast<float>(direction[axis]);
        }
        values += 6;
    }

    const auto intersections = [&] {
        // Open3D can commit its scene on the first query.
        const std::lock_guard<std::mutex> lock(data_->sceneMutex);
        return data_->scene.CastRays(rayBatch);
    }();
    const auto* distances = intersections.at("t_hit").GetDataPtr<float>();
    const auto* faces = intersections.at("primitive_ids").GetDataPtr<std::uint32_t>();
    const auto* input = rayBatch.GetDataPtr<float>();

    for (std::size_t i = 0; i < rays.size(); ++i, input += 6) {
        if (!std::isfinite(distances[i])) continue;
        Point point;
        for (std::size_t axis = 0; axis < point.size(); ++axis) {
            point[axis] = data_->offset[axis] + static_cast<double>(input[axis]) +
                          static_cast<double>(distances[i]) * input[axis + 3];
        }
        results[i] = Hit{point, faces[i]};
    }
    return results;
}

} // namespace aeriprism
