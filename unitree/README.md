# Catch a pen and spin it for a minute

The hand gets one look at the falling pen and picks a starting point in a loop of eight poses. [The 365-byte policy](365b.py) includes all 176 joint targets. The simulator and scoring code are separate. In the [video](../figures/pen-spin.mp4), it passed **913 of 1,024 drops (89.2%)**.

## Run the evaluation

From the repository root, use Python 3.12 and a fresh virtual environment. Only the scene needs Git LFS. No GPU or demonstration data is required.

~~~sh
git lfs pull -I unitree/scene.npz
python3.12 -m venv .venv
source .venv/bin/activate
python -m pip install numpy==2.2.6 mujoco==3.15.0
python unitree/eval.py
~~~

The CPU evaluator uses a separate set of 128 drops (seeds 845230–845357). It prints each seed, effective turns and pass/fail, then the total. Expect some variation with different drops and small differences in simulated contacts. Watch the first drop or replay a miss (seed 845239). On macOS, use `mjpython` for the viewer.

~~~sh
python unitree/eval.py --view --trials 1
python unitree/eval.py --view --seed 845239 --trials 1
~~~

## Try a 10% thicker pen

The first command below changes only the diameter from 16 to 17.6 mm. The second uses the [adjusted 365-byte program](365b-thick.py) on that same pen. On the 1,024 drops in the video, the original grip passed 869 (84.9%) and the adjusted grip passed 923 (90.1%). The adjustment used eight seconds of simulated motion with the original pen and the new diameter.

~~~sh
python unitree/eval.py --thick
python unitree/eval.py --thick unitree/365b-thick.py
~~~

## Reach for the pen in 1,000 bytes

Most misses come from where the pen lands. With only the landing point moved to the center, the 365-byte policy kept 392 of 400 pens up for two seconds, against 343 as released. It sees the landing point in its one look but doesn't use it.

[1000b.py](1000b.py) does. While the pen falls, it leans the fingers toward the landing point and adjusts the start of the loop, both as one smooth function of landing point and heading. The lean ends as the pen arrives. After that it runs an eight-pose loop like the baseline's, with new angles for the thumb only.

| Pen | 365 bytes | 1,000 bytes |
| --- | ---: | ---: |
| 16 mm | 899 / 1,024 (87.8%) | **963 / 1,024 (94.0%)** |
| 17.6 mm | 923 / 1,024 (90.1%) | **489 / 512 (95.5%)** |

At 16 mm, both policies got the same drops. At 17.6 mm, the baseline is the adjusted program's result above, on different drops. The new policy was fixed before its drops were run. Its numbers were tuned only on the 16 mm pen, and the 17.6 mm pen was also used to choose between candidates.

The same program also ran unchanged on two diameters unseen during tuning and candidate selection, with the same 512 drops for `365b.py` and `1000b.py` at each diameter. These two tests ran in a WebAssembly build of MuJoCo 3.15.0.

| Pen | 365 bytes | 1,000 bytes |
| --- | ---: | ---: |
| 14.4 mm | 377 / 512 (73.6%) | 372 / 512 (72.7%) |
| 19.2 mm | 290 / 512 (56.6%) | **427 / 512 (83.4%)** |

It holds up much better on the thicker pen and performs about the same on the thinner one. [1000b.csv](1000b.csv) lists every drop at all four diameters, with `365b.py` on the same seeds.

The numbers were tuned in simulation with help from a small learned predictor of dropped pens. The predictor is not part of the policy. As in the baseline, about 12.5% of the joint targets lie beyond the joint limits.

~~~sh
python unitree/eval.py unitree/1000b.py --seed 88000000
python unitree/eval.py --thick unitree/1000b.py --seed 88100000
~~~

## Let the pen settle first, in 355 bytes

When the pen lands pointing 139° to 180° from the palm's x axis, give or take half a turn, `365b.py` keeps it only 73% of the time, against 92% everywhere else. Starting the loop earlier or later doesn't fix it.

[355b.py](355b.py) handles that range separately. It holds one of its eight poses still for 31 ticks, lets the pen settle, then starts the loop from there. Everywhere else it starts right away, as before. Each pose now lasts seven ticks instead of six. In that range it keeps 95%, the same as everywhere else.

| Pen | 355 bytes | 365 bytes | 1,000 bytes |
| --- | ---: | ---: | ---: |
| 16 mm, same drops as `1000b.csv` | 982 / 1,024 (95.9%) | 899 / 1,024 (87.8%) | 963 / 1,024 (94.0%) |
| 16 mm, 4,096 more drops | 3,890 / 4,096 (95.0%) | 3,585 / 4,096 (87.5%) | 3,881 / 4,096 (94.8%) |
| 17.6 mm | 486 / 512 (94.9%) | 434 / 512 (84.8%) | 489 / 512 (95.5%) |
| 14.4 mm | 455 / 512 (88.9%) | 381 / 512 (74.4%) | 381 / 512 (74.4%) |
| 19.2 mm | 433 / 512 (84.6%) | 294 / 512 (57.4%) | 424 / 512 (82.8%) |

On each row, all three policies got the same drops, and the 365-byte column is `365b.py` at every diameter. The policy was fixed before these drops were run. Its numbers were tuned only on the 16 mm pen. The 14.4 and 19.2 mm pens change only the radius in `scene.npz`, with the same mass, the way the 17.6 mm pen does.

It spins more slowly, at about 26 effective turns a minute instead of 31. The eight poses started from the ones in `365b.py` and were adjusted by a black-box search. About 14% of the joint targets lie beyond the joint limits, by up to 0.62 rad. [355b.csv](355b.csv) lists every drop for all three policies.

~~~sh
python unitree/eval.py unitree/355b.py --seed 88000000
~~~

## Spin and then hold

[pen_settle.py](pen_settle.py) explores a tradeoff in the pass rule. It uses the initial observation to choose a reach adjustment, follows the eight poses from [1000b.py](1000b.py) for 21 cycles, then holds the third pose until the minute ends. It starts holding after about 21–22 seconds. The timing is fixed by the starting phase. The hand gets no turn counter, diameter or further observations.

On [512 paired drops](pen_settle.csv), the median successful run made 11.1 effective turns with this policy and 30.7 with the 1,000-byte policy. The 1,000-byte policy dropped 28 pens after 23 seconds. The holding policy dropped none that late.

| Pen | 1000b.py | pen_settle.py |
| --- | ---: | ---: |
| 14.4 mm | 92 / 128 | 112 / 128 |
| 16 mm | 123 / 128 | 124 / 128 |
| 17.6 mm | 123 / 128 | 126 / 128 |
| 19.2 mm | 113 / 128 | 121 / 128 |
| All | 451 / 512 (88.1%) | 483 / 512 (94.3%) |

Both policies used seeds 93421128–93421255 at each diameter. These drops were held out during tuning. All four diameters were explored during development. The 16 and 17.6 mm tests use the bundled scenes. For 14.4 and 19.2 mm, [check_settle.py](check_settle.py) resizes the 16 mm cylinder and updates its collision bounds and inertia at the same length and mass. These results used native MuJoCo 3.15.0 on Apple silicon. Contact trajectories may vary across platforms.

~~~sh
python unitree/eval.py unitree/pen_settle.py --seed 93421128 --trials 128
python unitree/check_settle.py --workers 4
~~~

## Try your own policy

Edit `unitree/mine.py` after copying. Use separate seeds while iterating, then compare the two policies on the same 128 drops.

~~~sh
cp unitree/365b.py unitree/mine.py
python unitree/eval.py unitree/mine.py --seed 0 --trials 8
python unitree/eval.py unitree/mine.py
~~~

The evaluator calls `play(eye)` once per drop. Return `(intro, loop)`, two sequences of ticks. The intro can be empty. The loop repeats after the intro. Each tick is a list of 22 joint target angles in radians, in hand joint order, held for 20 ms. The evaluator sends them to the even-numbered position actuators, starting with actuator 0.

- `eye[:3]` is the pen center in the palm frame, in meters, encoded as `0.25 * tanh(4 * position)`. Before encoding, we add two independent uniform offsets per coordinate, one within ±8 mm and one within ±2 mm.
- `eye[3:]` is the pen's unit axis in the same frame, rotated around two random axes by angles sampled uniformly within ±0.05 and ±0.015 radians.
- In the baseline, each group of eight characters encodes one joint across the eight poses. The angle for character `c` is `((ord(c) + 26) % 226 - 127) * 0.014`.

To change one joint in every pose without editing the string, try this in `unitree/mine.py` and rerun the same seeds.

~~~python
from pathlib import Path
from runpy import run_path

baseline = run_path(str(Path(__file__).with_name("365b.py")))["play"]

def play(eye):
    intro, loop = baseline(eye)
    for angles in loop:
        angles[0] += 0.02
    return intro, loop
~~~

## What counts as a pass?

The wrist is fixed. All joints start at zero. A 230 mm × 16 mm cylindrical pen (35 g) drops from rest. Its center starts uniformly within a 3 cm square over the palm, 35–65 cm above the floor. Yaw is uniform over a full turn and pitch over ±10°. Physics runs at 200 Hz and control at 50 Hz.

The hand must touch the pen, keep it off the floor for 60 seconds and accumulate at least 10 effective turns. For successive unit pen axes `u` and `v`, [the evaluator](eval.py) sums `u.x * v.y - u.y * v.x` every 5 ms, then takes the absolute value and divides by 2π. Reversals cancel and near-vertical spins count very little. Solver warnings count as failures.

This is a free-spin task in simulation. It uses the hand and pen from [Unitree's pen-spinning project](https://github.com/unitreerobotics/unitree_dex5s_pen_spin/tree/c94e1e8496f743f469d14475475166b14923747c) with a separate drop and scoring protocol. [scene.npz](scene.npz) contains both compiled scenes and the joint friction parameters. It has no keyframes. See the [project license](licenses/pen-spin.txt) and [robot license](licenses/robot.txt).
