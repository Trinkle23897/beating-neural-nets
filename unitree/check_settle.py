"""Replay the paired pass flags and turn counts in pen_settle.csv."""

import argparse
import csv
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import mujoco
import numpy as np

from eval import evaluate

HERE = Path(__file__).resolve().parent
POLICIES = (("1000b", HERE / "1000b.py"), ("settle", HERE / "pen_settle.py"))


def resize_pen(m, diameter_mm):
    """Rebuild pen-specific parameters for the two extra cylinder sizes."""
    pen, = np.flatnonzero(m.geom_bodyid == m.nbody - 1)
    old_radius, half = m.geom_size[pen, :2]
    radius = diameter_mm / 2000
    assert np.isclose(half, .115) and np.isclose(m.body_mass[-1], .035)
    transverse = (.23**2 + 3 * radius * radius) / 12
    m.body_inertia[-1] = np.array([transverse, transverse, radius * radius / 2]) * .035
    m.geom_size[pen, 0] = radius
    m.geom_aabb[pen, 3:5] = radius
    m.geom_rbound[pen] = np.hypot(half, radius)
    assert m.body_bvhnum[-1] == 1
    m.bvh_aabb[m.body_bvhadr[-1], 3:5] += radius - old_radius
    m.dof_M0[-3:] = m.body_inertia[-1, [2, 0, 1]]
    inverse = np.mean(1 / m.body_inertia[-1])
    m.body_invweight0[-1, 1] = inverse
    m.dof_invweight0[-3:] = inverse
    m.dof_length[-3:] = m.geom_rbound[pen]


def initialize():
    global models, friction
    models = {}
    with np.load(HERE / "scene.npz") as scene:
        friction = scene["static"], scene["dynamic"], scene["speed"].item()
        for mm in (14.4, 16, 17.6, 19.2):
            binary = scene["mjb_thick" if mm == 17.6 else "mjb"].tobytes()
            model = mujoco.MjModel.from_binary_path("hand.mjb", {"hand.mjb": binary})
            if mm in (14.4, 19.2):
                resize_pen(model, mm)
            models[mm] = model, mujoco.MjData(model)


def replay(row):
    mm, seed = float(row["pen_mm"]), int(row["seed"])
    results = []
    differences = []
    for name, path in POLICIES:
        passed, turns = evaluate(*models[mm], friction, path, seed, None)
        actual = int(passed), round(float(turns), 6)
        expected = int(row[name + "_pass"]), float(row[name + "_turns"])
        results.append(int(passed))
        if actual != expected:
            differences.append(f"{mm:g} mm {seed} {name}: {actual} vs CSV {expected}")
    return mm, results, differences


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--workers", type=int, default=4)
    parser.add_argument("--limit", type=int, default=128, help="seeds per diameter")
    args = parser.parse_args()
    if not 1 <= args.limit <= 128 or args.workers < 1:
        parser.error("Use 1 to 128 seeds and at least one worker")

    with (HERE / "pen_settle.csv").open(newline="") as f:
        rows = list(csv.DictReader(f))
    first = min(int(r["seed"]) for r in rows)
    jobs = [r for r in rows if int(r["seed"]) < first + args.limit]
    wins = {}
    mismatches = 0
    with ProcessPoolExecutor(args.workers, initializer=initialize) as pool:
        for mm, results, differences in pool.map(replay, jobs):
            wins.setdefault(mm, np.zeros(2, dtype=int))
            wins[mm] += results
            for diff in differences:
                print(diff)
                mismatches += 1
    for mm, (base, new) in wins.items():
        print(f"{mm:g} mm: 1000b {base}/{args.limit}, settle {new}/{args.limit}")
    print(f"{mismatches} policy runs differed from the recorded pass flags or turns.")


if __name__ == "__main__":
    main()
