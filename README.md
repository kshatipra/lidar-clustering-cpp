# LiDAR clustering in C++

A 2D LiDAR returns a list of distances and nothing else. This program finds out which of them belong together and guesses if a group is a leg, an object or a wall.

![A room with two legs, a box and the walls](docs/result.png)

## How it works

1. Each distance is turned into an (x, y) point. The angle comes from its place in the list.
2. Go through the points in order. If the next point is more than 20 cm away, a new cluster starts.
3. Clusters with fewer than 3 points are thrown away as noise.
4. The width decides the label: under 25 cm is a leg, under 1 m an object, everything else a wall.

The points only need to be compared with their neighbour, because a LiDAR measures them in order. So one pass over the list is enough.

## Run it

```
cmake -S . -B build
cmake --build build
ctest --test-dir build
cd build && ./cluster_scan ../data/scan.txt
```

For the picture (needs `matplotlib`), from the main folder: `python3 scripts/plot.py build/clusters.csv`

The scan is simulated. `scripts/make_scan.py` creates it, and you can move the legs and the box there.

## Known mistakes

One short piece of the right wall is labelled as an object. The legs block the view, so the LiDAR only sees 30 cm of wall between their shadows. Width alone can't tell the difference.

The wall behind the LiDAR is split in two, because the scan starts and ends there. Joining the first and last cluster would fix that.
