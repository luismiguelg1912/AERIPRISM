#pragma once

#include "SurfaceModel.hpp"

namespace aeriprism {

SurfaceModel::Mesh readPlyMesh(const std::filesystem::path& path);

} // namespace aeriprism
