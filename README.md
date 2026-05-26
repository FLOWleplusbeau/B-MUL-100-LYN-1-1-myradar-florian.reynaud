<div align="center">

# MyRadar
### Epitech - Multimedia | Year 1

![Language](https://img.shields.io/badge/language-C-blue?style=for-the-badge)
![Year](https://img.shields.io/badge/year-2023-lightgrey?style=for-the-badge)
![Grade](https://img.shields.io/badge/grade-2%2F2_tests-brightgreen?style=for-the-badge)

</div>

An air traffic control simulation built with CSFML. Planes fly from a departure point to a destination at a set speed. Control towers define safe zones where collision detection is suspended. Planes that collide outside a safe zone are destroyed.

## How it works

```
src/
  simulation/         top-level loop, file parsing, entity spawning
  plane/              plane update, movement, arrival check, collision
  tower/              tower rendering
  blueprint_plane/    deferred plane spawning by timestamp
```

The simulation reads a script file that defines planes (`A x y x2 y2 speed delay`) and towers (`T x y radius`). Planes with a non-zero delay are stored as "blueprints" and converted into active planes once the simulation clock passes their start time — so traffic builds up progressively rather than spawning all at once.

Each frame, every active plane moves by `direction * speed` pixels. Direction is a normalized vector from start to end computed at spawn time. When a plane reaches its destination, it's removed from the list.

Collision detection runs AABB between every pair of active planes. If two rectangles overlap and neither plane is inside a tower's radius (Euclidean distance check), both are flagged dead and removed at end of frame.

## Controls

```
L    toggle hitboxes
S    toggle sprites
Esc  quit
```

## Building

```bash
make
./my_radar scenario.txt
```

Requires CSFML (`libcsfml-graphics`, `libcsfml-audio`).

## A few things worth noting

Safe zone detection uses `sqrt(pow(dx,2) + pow(dy,2)) <= radius` — a plane is considered protected if its hitbox center falls within a tower's circle. This means a plane can be partially inside a tower's area and still be treated as protected.

Blueprint planes let the scenario simulate time-scheduled flights. The clock is polled each frame, and any blueprint whose `start_time` has been reached is promoted to a full plane with texture, sprite, hitbox, and direction vector.

The `show_hitboxes` and `show_sprites` toggles are independent — you can run the sim with hitboxes only to debug collision geometry without the sprites, or hide both for a clean map view.

---

Built as part of my Epitech curriculum (Promo 2028).
Check the rest of my projects at [github.com/FLOWleplusbeau](https://github.com/FLOWleplusbeau).
