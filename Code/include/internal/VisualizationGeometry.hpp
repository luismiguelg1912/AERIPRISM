#pragma once

#include "SurfaceModel.hpp"

#include <open3d/geometry/PointCloud.h>
#include <open3d/geometry/TriangleMesh.h>

namespace aeriprism::detail {

std::shared_ptr<open3d::geometry::TriangleMesh> makeDisplayMesh(const SurfaceModel::Mesh& mesh);
std::shared_ptr<open3d::geometry::PointCloud> makeDisplayCloud(const SurfaceModel::VertexCloud& cloud);

} // namespace aeriprism::detail
