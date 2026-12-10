#pragma once

#include "SurfaceModel.hpp"

namespace aeriprism {

// Call on the main thread of a graphical session. Each function returns when
// the viewer closes. Throws std::invalid_argument for unusable geometry and
// std::runtime_error if the viewer cannot display it.
void showMesh(const SurfaceModel::Mesh& mesh);
void showPointCloud(const SurfaceModel::VertexCloud& cloud);

} // namespace aeriprism
