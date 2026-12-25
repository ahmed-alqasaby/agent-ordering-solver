# Agent ordering solver: 910.85 on Codeforces 2291A

My heuristic solver for [Codeforces 2291A, Multi-Agent Collaboration Routing](https://codeforces.com/contest/2291) (ICPC 2026 Online Challenge 2, powered by Huawei). It scored **910.85** on the official 25-test judge, up from 888 in my first serious version.

This repository has the solver, the tools I used to test every idea, and an honest record of what worked, what did not, and why the search stopped improving.

![Official score by version](docs/score_progress.png)

## The problem

![The problem](docs/problem.png)

Up to 500 AI agents run one after another, and each reads everything written before it. The task is to choose the order. Neighbouring agents add **gain** and **risk**, total reading **cost** lowers the score, and every order must respect position windows, precedence rules and a budget. Each test gets about 5 seconds, one thread, and the solution must be one C++ file under 64 KiB.

The solver works on the log of the score, `log(Q + gain) - 0.002 * risk - cost / budget`. Cost depends only on order, so any block move is scored in O(1) with prefix sums.

## How the solver works

![Time spent vs points earned](docs/time_budget.png)

1. **Build.** Greedy orders, a budget repair loop, and an exact DP that finishes narrow tests outright.
2. **Re-guide.** A Hungarian assignment relaxation gives each link a "fair price". Links far below their price are where the search should strike.
3. **Search engine, four phases.** Almost all the time goes here:

![One engine round](docs/engine_loop.png)

4. **Final polish.** Block swaps, a full descent, and DP over short stretches of the route.

The [code map](docs/code-map.md) links each stage to its function and line.

## What moved the score, and what did not

| Version | Main change | Judge score |
| --- | --- | --- |
| v14 | Simulated annealing | 888.18 |
| v15 | Iterated local search + exact DP | 897.41 |
| v16 | Ruin-and-recreate kicks | 902.89 |
| v17 | Tuned local search | about 903.6 |
| [908.4](versions/solver_908.4.cpp) | Chain kick engine | 908.40 |
| **[910.85](solver.cpp)** | **Splice, four phases, faster rollback** | **910.85** |

After 910.85 I tested a dozen more ideas, from a scenario-based kick router to exact pocket DP. None helped clearly:

![Experiments](docs/experiments.png)

Full log with each hypothesis: [docs/experiments.md](docs/experiments.md).

## Why it stopped improving

So I stopped building and measured instead ([docs/diagnosis.md](docs/diagnosis.md)):

![Gain over time](docs/gain_over_time.png)


- **83%** of the improvement comes in the first **0.1 s**; the last 70% of the clock adds about 1%.
- The search is not stuck: almost every route it visits is new, and climb rarely undoes a kick.
- Better routes exist but share only 30-83% of their links with the solver's result, in large locked groups. **No single group** could be copied over to improve any of 40 routes.
- Best of 14 runs and four times the runtime both gain only about **1 point**.

The remaining improvements sit in other basins, far from where a single search ends.

![Official judge results](docs/judge_results.png)

## Try it

```
g++ -O2 -std=c++17 -o solver solver.cpp
./solver < examples/sample.txt > out.txt
g++ -O2 -o score tools/score.cpp
./score examples/sample.txt out.txt        # prints score and cost / budget
```

The 40-agent sample scores about 35.4 with `--ms 1000`. Local flags: `--stats` prints search counters, `--seed N` changes the random seed, `--ms N` sets the time limit.

Benchmark a change against the baseline:

```
cd tools
g++ -O2 -o score score.cpp && g++ -O2 -std=c++17 -o base0 ../solver.cpp
python3 gen.py suite 1                 # 25 judge-calibrated instances
./cmp.sh suite "base0 0 1" "base0 0 2" # two seeds, two runs at a time
python3 tab.py suite base0_0_1 base0_0_2
```

The generator approximates the judge's instances from public statistics and score calibration; it does not reproduce them.

## Repository

| Path | Contents |
| --- | --- |
| `solver.cpp` | The 910.85 solver |
| `versions/solver_908.4.cpp` | The previous version, for comparison |
| `examples/` | A small instance and its output |
| `tools/` | Generator, scorer, paired runner, comparison table |
| `docs/` | Experiment log, diagnosis, code map, figures |

## What I would try next

Measure whether the judge's gain and risk values follow a hidden order, such as agents close in cost order or window order pairing better. If they do, building the starting route along that order could open basins this search never reaches. If not, this design is near its ceiling.
