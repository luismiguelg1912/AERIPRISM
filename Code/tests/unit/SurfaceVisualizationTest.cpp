#include "SurfaceVisualization.hpp"
#include "internal/VisualizationGeometry.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

namespace aeriprism {
namespace {

// [utest->req~visualization.model-input~1]
// [utest->req~visualization.triangle-mesh~1]
TEST(SurfaceVisualizationTest, PreservesTriangleConnectivityAndRelativePositions) {
    SurfaceModel::Mesh mesh;
    mesh.vertices.positions = {{7000000, 0, 0}, {7000002, 0, 0},
                               {7000002, 1, 0}, {7000000, 1, 0}};
    mesh.triangles = {{0, 1, 2}, {0, 2, 3}};

    const auto geometry = detail::makeDisplayMesh(mesh);
    ASSERT_EQ(geometry->vertices_.size(), 4u);
    EXPECT_EQ(geometry->vertices_[0], Eigen::Vector3d(0, 0, 0));
    EXPECT_EQ(geometry->vertices_[1], Eigen::Vector3d(2, 0, 0));
    EXPECT_EQ(geometry->vertices_[2], Eigen::Vector3d(2, 1, 0));
    EXPECT_EQ(geometry->vertices_[3], Eigen::Vector3d(0, 1, 0));
    ASSERT_EQ(geometry->triangles_.size(), 2u);
    EXPECT_EQ(geometry->triangles_[0], Eigen::Vector3i(0, 1, 2));
    EXPECT_EQ(geometry->triangles_[1], Eigen::Vector3i(0, 2, 3));
    EXPECT_EQ(mesh.vertices.positions.front()[0], 7000000);
}

// [utest->req~visualization.model-input~1]
// [utest->req~visualization.colored-point-cloud~1]
TEST(SurfaceVisualizationTest, PreservesPointOrderAndCorrespondingRgb) {
    SurfaceModel::VertexCloud cloud;
    cloud.positions = {{10, -5, 0}, {11, -5, 1}, {12, -5, 0}};
    cloud.colors = {{255, 0, 0}, {0, 128, 0}, {0, 0, 255}};

    const auto geometry = detail::makeDisplayCloud(cloud);
    ASSERT_EQ(geometry->points_.size(), 3u);
    ASSERT_EQ(geometry->colors_.size(), 3u);
    EXPECT_EQ(geometry->points_[0], Eigen::Vector3d(0, 0, 0));
    EXPECT_EQ(geometry->points_[1], Eigen::Vector3d(1, 0, 1));
    EXPECT_EQ(geometry->points_[2], Eigen::Vector3d(2, 0, 0));
    EXPECT_EQ(geometry->colors_[0], Eigen::Vector3d(1, 0, 0));
    EXPECT_EQ(geometry->colors_[1], Eigen::Vector3d(0, 128.0 / 255, 0));
    EXPECT_EQ(geometry->colors_[2], Eigen::Vector3d(0, 0, 1));

    cloud.colors.clear();
    EXPECT_FALSE(detail::makeDisplayCloud(cloud)->HasColors());
}

TEST(SurfaceVisualizationTest, RejectsInvalidGeometryBeforeOpeningViewer) {
    SurfaceModel::Mesh mesh;
    mesh.vertices.positions = {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}};
    mesh.triangles = {{0, 1, 3}};
    EXPECT_THROW(showMesh(mesh), std::invalid_argument);

    SurfaceModel::VertexCloud cloud;
    cloud.positions = {{0, 0, 0}, {1, 0, 0}};
    cloud.colors = {{255, 0, 0}};
    EXPECT_THROW(showPointCloud(cloud), std::invalid_argument);

    cloud.colors.clear();
    cloud.positions[1][0] = std::numeric_limits<double>::infinity();
    EXPECT_THROW(showPointCloud(cloud), std::invalid_argument);
    EXPECT_THROW(showPointCloud({}), std::invalid_argument);
}

} // namespace
} // namespace aeriprism
