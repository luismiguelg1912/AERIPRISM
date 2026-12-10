#include "internal/VisualizationGeometry.hpp"

#include <gtest/gtest.h>
#include <open3d/geometry/Image.h>
#include <open3d/visualization/visualizer/RenderOption.h>
#include <open3d/visualization/visualizer/Visualizer.h>

#include <array>
#include <stdexcept>

namespace aeriprism {
namespace {

std::shared_ptr<open3d::geometry::Image> render(
        const std::shared_ptr<const open3d::geometry::Geometry>& geometry) {
    open3d::visualization::Visualizer viewer;
    if (!viewer.CreateVisualizerWindow("AERIPRISM visualization test", 320, 240, 0, 0, false)) {
        throw std::runtime_error("graphical session or OpenGL unavailable");
    }
    auto& options = viewer.GetRenderOption();
    options.background_color_ = Eigen::Vector3d::Zero();
    options.light_on_ = false;
    options.mesh_show_back_face_ = true;
    if (!viewer.AddGeometry(geometry)) {
        throw std::runtime_error("could not add geometry to the test scene");
    }
    viewer.PollEvents();
    return viewer.CaptureScreenFloatBuffer(true);
}

// [itest->req~visualization.triangle-mesh~1]
TEST(SurfaceVisualizationIntegrationTest, RendersTwoTriangleInteriors) {
    SurfaceModel::Mesh mesh;
    mesh.vertices.positions = {{0, 0, 0}, {2, 0, 0}, {2, 1, 0}, {0, 1, 0}};
    mesh.triangles = {{0, 1, 2}, {0, 2, 3}};
    const auto image = render(detail::makeDisplayMesh(mesh));
    ASSERT_TRUE(image && image->HasData());

    // Foreground on both halves of the rectangle and background in the corner.
    EXPECT_GT(*image->PointerAt<float>(image->width_ * 3 / 8, image->height_ / 2, 0), 0.1f);
    EXPECT_GT(*image->PointerAt<float>(image->width_ * 5 / 8, image->height_ / 2, 0), 0.1f);
    EXPECT_LT(*image->PointerAt<float>(0, 0, 0), 0.1f);
}

// [itest->req~visualization.colored-point-cloud~1]
TEST(SurfaceVisualizationIntegrationTest, RendersRgbPointsInOrder) {
    SurfaceModel::VertexCloud cloud;
    cloud.positions = {{0, 0, 0}, {1, 0, 0}, {2, 0, 0}};
    cloud.colors = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}};
    const auto image = render(detail::makeDisplayCloud(cloud));
    ASSERT_TRUE(image && image->HasData());

    std::array<int, 3> count{};
    std::array<int, 3> sumX{};
    for (int y = 0; y < image->height_; ++y) {
        for (int x = 0; x < image->width_; ++x) {
            for (int channel = 0; channel < 3; ++channel) {
                if (*image->PointerAt<float>(x, y, channel) > 0.9f &&
                    *image->PointerAt<float>(x, y, (channel + 1) % 3) < 0.1f &&
                    *image->PointerAt<float>(x, y, (channel + 2) % 3) < 0.1f) {
                    ++count[channel];
                    sumX[channel] += x;
                }
            }
        }
    }
    ASSERT_GT(count[0], 0);
    ASSERT_GT(count[1], 0);
    ASSERT_GT(count[2], 0);
    EXPECT_LT(sumX[0] / count[0], sumX[1] / count[1]);
    EXPECT_LT(sumX[1] / count[1], sumX[2] / count[2]);
}

} // namespace
} // namespace aeriprism
