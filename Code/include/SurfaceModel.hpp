#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <vector>

namespace aeriprism {

class SurfaceModel {
public:
    using Point = std::array<double, 3>;
    using Color = std::array<std::uint8_t, 3>;
    using Triangle = std::array<std::size_t, 3>;

    struct VertexCloud {
        std::vector<Point> positions;
        std::vector<Point> normals;
        std::vector<Color> colors;
    };

    struct Mesh {
        VertexCloud vertices;
        std::vector<Triangle> triangles;
    };

    struct Ray {
        Point origin;
        Point direction;
    };

    struct Hit {
        Point point;
        std::size_t faceIndex;
    };

    // Throws std::runtime_error if the file cannot be loaded as a triangle mesh.
    static SurfaceModel loadPly(const std::filesystem::path& path);

    const Mesh& mesh() const noexcept;
    const VertexCloud& vertexCloud() const noexcept;

    // An empty result denotes a miss. Throws std::invalid_argument for a
    // non-finite origin or direction, or a zero direction.
    std::vector<std::optional<Hit>> firstHits(const std::vector<Ray>& rays) const;

private:
    struct Data;
    explicit SurfaceModel(std::shared_ptr<const Data> data);
    std::shared_ptr<const Data> data_;
};

} // namespace aeriprism
