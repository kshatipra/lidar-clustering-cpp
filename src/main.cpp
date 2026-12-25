// Reads one scan, groups its points and prints what was found.
#include <fstream>
#include <iomanip>
#include <iostream>

#include "clustering.hpp"

int main(int argc, char **argv)
{
    if (argc != 2) {
        std::cerr << "Usage: cluster_scan data/scan.txt\n";
        return 1;
    }

    // File format: first angle, angle step and maximum range, then one distance per beam.
    std::ifstream file(argv[1]);
    Scan scan;
    if (!(file >> scan.first_angle >> scan.angle_step >> scan.max_range)) {
        std::cerr << "Cannot read a scan from " << argv[1] << "\n";
        return 1;
    }
    double distance = 0.0;
    while (file >> distance) {
        scan.distances.push_back(distance);
    }

    const auto clusters = find_clusters(to_points(scan), 0.2, 3);

    std::ofstream csv("clusters.csv");
    csv << "x,y,cluster,label\n";
    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < clusters.size(); ++i) {
        const Cluster &cluster = clusters[i];
        const std::string label = guess_label(cluster);
        std::cout << "Cluster " << i << ": " << label << ", " << cluster.points.size()
                  << " points, " << cluster.width << " m wide, center (" << cluster.center.x
                  << ", " << cluster.center.y << ")\n";
        for (const Point &point : cluster.points) {
            csv << point.x << ',' << point.y << ',' << i << ',' << label << '\n';
        }
    }
    std::cout << "Saved all points to clusters.csv\n";
}
