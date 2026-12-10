#include "SurfaceModel.hpp"

#include <gtest/gtest.h>

#include <cstdlib>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>

namespace aeriprism {
namespace {

class SurfaceModelTest : public testing::Test {
protected:
    void SetUp() override {
        auto pattern = (std::filesystem::temp_directory_path() / "aeriprism-test-XXXXXX").string();
        ASSERT_NE(mkdtemp(pattern.data()), nullptr);
        directory_ = pattern;
        path_ = directory_ / "mesh.ply";
    }

    void TearDown() override {
        if (!directory_.empty()) std::filesystem::remove_all(directory_);
    }

    void writeAscii(const std::string& faces, std::size_t count = 2) {
        std::ofstream out(path_);
        out << "ply\nformat ascii 1.0\n"
            << "element vertex 6\nproperty double x\nproperty double y\nproperty double z\n"
            << "property uchar red\nproperty uchar green\nproperty uchar blue\n"
            << "property float nx\nproperty float ny\nproperty float nz\n"
            << "element face " << count << "\nproperty list uchar int vertex_indices\nend_header\n"
            << "7000000 0 0 255 1 2 0 0 1\n7000001 0 0 0 255 0 0 0 1\n7000000 1 0 0 0 255 0 0 1\n"
            << "7000000 0 1 10 20 30 0 0 1\n7000001 0 1 10 20 30 0 0 1\n7000000 1 1 10 20 30 0 0 1\n"
            << faces;
    }

    std::filesystem::path directory_;
    std::filesystem::path path_;
};

TEST_F(SurfaceModelTest, LoadsMeshAndReusesItsVerticesAsPointCloud) {
    writeAscii("3 0 1 2\n3 3 4 5\n");
    const auto model = SurfaceModel::loadPly(path_);
    const auto& cloud = model.vertexCloud();
    EXPECT_EQ(&cloud, &model.mesh().vertices);
    ASSERT_EQ(cloud.positions.size(), 6u);
    EXPECT_EQ(cloud.positions.front(), (SurfaceModel::Point{7000000, 0, 0}));
    ASSERT_EQ(cloud.colors.size(), 6u);
    EXPECT_EQ(cloud.colors.front(), (SurfaceModel::Color{255, 1, 2}));
    ASSERT_EQ(cloud.normals.size(), 6u);
    EXPECT_EQ(cloud.normals.front(), (SurfaceModel::Point{0, 0, 1}));
    ASSERT_EQ(model.mesh().triangles.size(), 2u);
    EXPECT_EQ(model.mesh().triangles.front(), (SurfaceModel::Triangle{0, 1, 2}));
}

TEST_F(SurfaceModelTest, ReturnsClosestForwardHitAndPreservesMissesAndInputOrder) {
    writeAscii("3 0 1 2\n3 3 4 5\n");
    const auto model = SurfaceModel::loadPly(path_);
    const auto results = model.firstHits({
        {{7000000.25, 0.25, 2}, {0, 0, -4}},
        {{7000000.25, 0.25, 2}, {0, 0, 1}},
        {{7000000.25, 0.25, -1}, {0, 0, 1}},
    });
    ASSERT_EQ(results.size(), 3u);
    ASSERT_TRUE(results[0]);
    EXPECT_EQ(results[0]->faceIndex, 1u);
    EXPECT_NEAR(results[0]->point[0], 7000000.25, 1e-6);
    EXPECT_NEAR(results[0]->point[2], 1, 1e-6);
    EXPECT_FALSE(results[1]);
    ASSERT_TRUE(results[2]);
    EXPECT_EQ(results[2]->faceIndex, 0u);
    EXPECT_NEAR(results[2]->point[2], 0, 1e-6);
    EXPECT_TRUE(model.firstHits({}).empty());
    EXPECT_THROW(model.firstHits({{{0, 0, 0}, {0, 0, 0}}}), std::invalid_argument);
    EXPECT_THROW(model.firstHits({{{0, 0, 0}, {0, 0, std::numeric_limits<double>::infinity()}}}),
                 std::invalid_argument);
}

TEST_F(SurfaceModelTest, RejectsInvalidMeshFiles) {
    EXPECT_THROW(SurfaceModel::loadPly(path_), std::runtime_error);
    for (const auto* face : {"4 0 1 2 3\n", "3 0 1 6\n", "3 0 1 -1\n", "3 0 1"}) {
        writeAscii(face, 1);
        EXPECT_THROW(SurfaceModel::loadPly(path_), std::runtime_error) << face;
    }
}

TEST_F(SurfaceModelTest, LoadsBinaryMeshInBothByteOrders) {
    for (bool bigEndian : {false, true}) {
        {
            std::ofstream out(path_, std::ios::binary);
            out << "ply\nformat binary_" << (bigEndian ? "big" : "little") << "_endian 1.0\n"
                << "element vertex 3\nproperty float x\nproperty float y\nproperty float z\n"
                << "element face 1\nproperty list uchar int vertex_indices\nend_header\n";
            auto writeWord = [&](std::uint32_t word) {
                for (int i = 0; i < 4; ++i) {
                    const int byte = bigEndian ? 3 - i : i;
                    out.put(static_cast<char>((word >> (8 * byte)) & 0xff));
                }
            };
            for (std::uint32_t word : {0u, 0u, 0u, 0x3f800000u, 0u, 0u, 0u, 0x3f800000u, 0u}) {
                writeWord(word);
            }
            out.put(3);
            for (std::uint32_t index : {0u, 1u, 2u}) writeWord(index);
        }
        const auto model = SurfaceModel::loadPly(path_);
        ASSERT_EQ(model.vertexCloud().positions.size(), 3u);
        EXPECT_EQ(model.vertexCloud().positions[1], (SurfaceModel::Point{1, 0, 0}));
        EXPECT_TRUE(model.vertexCloud().colors.empty());
        EXPECT_TRUE(model.vertexCloud().normals.empty());
        const auto results = model.firstHits({{{0.25, 0.25, 1}, {0, 0, -1}}});
        ASSERT_TRUE(results.front());
        EXPECT_NEAR(results.front()->point[2], 0, 1e-6);
    }
}

} // namespace
} // namespace aeriprism
