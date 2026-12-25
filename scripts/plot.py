"""Draws the clusters: python3 scripts/plot.py build/clusters.csv"""

import csv
import sys

import matplotlib.pyplot as plt

COLORS = {"leg": "#d62728", "object": "#ff7f0e", "wall": "#7f7f7f"}

with open(sys.argv[1]) as file:
    rows = list(csv.DictReader(file))

plt.figure(figsize=(8, 6))
for label, color in COLORS.items():
    points = [row for row in rows if row["label"] == label]
    plt.scatter([float(p["x"]) for p in points], [float(p["y"]) for p in points],
                s=14, color=color, label=label)
plt.plot(0, 0, "k^", markersize=11, label="LiDAR")
plt.axis("equal")
plt.xlabel("x in m")
plt.ylabel("y in m")
plt.legend(loc="center left", bbox_to_anchor=(1, 0.5))
plt.title("One LiDAR scan, grouped and labelled")
plt.tight_layout()
plt.savefig("docs/result.png", dpi=110)
print("Saved docs/result.png")
