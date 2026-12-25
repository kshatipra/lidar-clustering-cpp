#pragma once

#include <string>
#include <vector>

struct Point
{
    double x = 0.0;
    double y = 0.0;
};

struct Cluster
{
    std::vector<Point> points;
    Point center;
    double width = 0.0;  // distance from the first to the last point, in metres
};

// A LiDAR reports only distances. The angle follows from the position in the list.
struct Scan
{
    double first_angle = 0.0;  // radians
    double angle_step = 0.0;   // radians between two beams
    double max_range = 10.0;   // metres; a beam that hits nothing reports this or more
    std::vector<double> distances;
};

// Turns (angle, distance) into (x, y). Beams that hit nothing are left out.
std::vector<Point> to_points(const Scan &scan);

// Starts a new cluster whenever the gap to the previous point is larger than max_gap.
// Clusters with fewer than min_points points are dropped as noise.
std::vector<Cluster> find_clusters(const std::vector<Point> &points, double max_gap, int min_points);

// Guesses what a cluster is from its width alone.
std::string guess_label(const Cluster &cluster);
