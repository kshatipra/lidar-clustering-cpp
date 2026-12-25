#include "clustering.hpp"

#include <cmath>
#include <cstddef>

namespace
{

double distance(const Point &a, const Point &b)
{
    return std::hypot(a.x - b.x, a.y - b.y);
}

Cluster make_cluster(const std::vector<Point> &points)
{
    Cluster cluster;
    cluster.points = points;
    for (const Point &point : points) {
        cluster.center.x += point.x / points.size();
        cluster.center.y += point.y / points.size();
    }
    cluster.width = distance(points.front(), points.back());
    return cluster;
}

}  // namespace

std::vector<Point> to_points(const Scan &scan)
{
    std::vector<Point> points;
    for (std::size_t i = 0; i < scan.distances.size(); ++i) {
        const double range = scan.distances[i];
        if (!std::isfinite(range) || range <= 0.0 || range >= scan.max_range) {
            continue;
        }
        const double angle = scan.first_angle + i * scan.angle_step;
        points.push_back({range * std::cos(angle), range * std::sin(angle)});
    }
    return points;
}

std::vector<Cluster> find_clusters(const std::vector<Point> &points, double max_gap, int min_points)
{
    std::vector<Cluster> clusters;
    std::vector<Point> current;

    for (std::size_t i = 0; i < points.size(); ++i) {
        current.push_back(points[i]);

        // The cluster ends at the last point, or when the next point is far away.
        const bool is_last = i + 1 == points.size();
        if (is_last || distance(points[i], points[i + 1]) > max_gap) {
            if (static_cast<int>(current.size()) >= min_points) {
                clusters.push_back(make_cluster(current));
            }
            current.clear();
        }
    }
    return clusters;
}

std::string guess_label(const Cluster &cluster)
{
    if (cluster.width < 0.25) {
        return "leg";
    }
    if (cluster.width < 1.0) {
        return "object";
    }
    return "wall";
}
