"""Creates data/scan.txt: a room with a person (two legs) and a box, seen by a LiDAR at (0, 0)."""

import math
import random

MAX_RANGE = 10.0
LEGS = [(1.9, 0.75), (2.0, 0.45)]             # centres in metres
LEG_RADIUS = 0.07
BOX = (1.6, 2.1, -1.4, -0.9)                  # x from, x to, y from, y to
ROOM = (-3.0, 4.0, -2.5, 2.5)


def hit_circle(dx, dy, cx, cy, radius):
    """Distance along the beam to a circle, or infinity when the beam misses it."""
    along = dx * cx + dy * cy
    miss = cx * cx + cy * cy - along * along
    if along < 0 or miss > radius * radius:
        return math.inf
    return along - math.sqrt(radius * radius - miss)


def hit_rectangle(dx, dy, x1, x2, y1, y2):
    """Distance along the beam to the nearest edge of a rectangle."""
    best = math.inf
    for wall_x in (x1, x2):
        if dx and (t := wall_x / dx) > 0 and y1 <= t * dy <= y2:
            best = min(best, t)
    for wall_y in (y1, y2):
        if dy and (t := wall_y / dy) > 0 and x1 <= t * dx <= x2:
            best = min(best, t)
    return best


random.seed(1)
step = math.radians(1)
with open("data/scan.txt", "w") as file:
    file.write(f"{-math.pi} {step} {MAX_RANGE}\n")
    for beam in range(360):
        angle = -math.pi + beam * step
        dx, dy = math.cos(angle), math.sin(angle)
        distances = [hit_circle(dx, dy, x, y, LEG_RADIUS) for x, y in LEGS]
        distances += [hit_rectangle(dx, dy, *BOX), hit_rectangle(dx, dy, *ROOM)]
        file.write(f"{min(distances) + random.gauss(0, 0.005):.3f}\n")
print("Saved data/scan.txt")
