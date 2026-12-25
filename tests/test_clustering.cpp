#include <gtest/gtest.h>

#include <limits>

#include "clustering.hpp"

TEST(ToPoints, ConvertsAngleAndDistance)
{
    Scan scan;
    scan.angle_step = 3.14159265358979 / 2.0;  // one beam forward, one to the left
    scan.distances = {2.0, 3.0};

    const auto points = to_points(scan);

    ASSERT_EQ(points.size(), 2u);
    EXPECT_NEAR(points[0].x, 2.0, 1e-9);
    EXPECT_NEAR(points[0].y, 0.0, 1e-9);
    EXPECT_NEAR(points[1].x, 0.0, 1e-9);
    EXPECT_NEAR(points[1].y, 3.0, 1e-9);
}

TEST(ToPoints, SkipsBeamsThatHitNothing)
{
    Scan scan;
    scan.max_range = 10.0;
    scan.distances = {0.0, 10.0, std::numeric_limits<double>::infinity(), 5.0};
    EXPECT_EQ(to_points(scan).size(), 1u);
}

TEST(FindClusters, SplitsWhereTheGapIsLarge)
{
    const auto clusters = find_clusters({{0, 0}, {0.1, 0}, {5, 0}, {5.1, 0}, {5.2, 0}}, 0.2, 2);
    ASSERT_EQ(clusters.size(), 2u);
    EXPECT_EQ(clusters[0].points.size(), 2u);
    EXPECT_EQ(clusters[1].points.size(), 3u);
    EXPECT_NEAR(clusters[1].center.x, 5.1, 1e-9);
    EXPECT_NEAR(clusters[1].width, 0.2, 1e-9);
}

TEST(FindClusters, DropsSinglePointsAsNoise)
{
    EXPECT_TRUE(find_clusters({{0, 0}, {5, 0}}, 0.2, 2).empty());
}

TEST(FindClusters, HandlesAnEmptyScan)
{
    EXPECT_TRUE(find_clusters({}, 0.2, 2).empty());
}

TEST(GuessLabel, UsesTheWidth)
{
    Cluster cluster;
    cluster.width = 0.1;
    EXPECT_EQ(guess_label(cluster), "leg");
    cluster.width = 0.5;
    EXPECT_EQ(guess_label(cluster), "object");
    cluster.width = 3.0;
    EXPECT_EQ(guess_label(cluster), "wall");
}
