# Agent ordering solver (Codeforces 2291A)

A heuristic solver for [Codeforces 2291A, Multi-Agent Collaboration Routing](https://codeforces.com/contest/2291) (ICPC 2026 Online Challenge 2, powered by Huawei). It scored **910.85** on the official 25-test judge.

![Official score by solver version](docs/score_progress.png)

## The problem

Up to 500 AI agents run one after another. Each agent reads everything written before it and pays for every token it reads. The task is to choose the running order.

- **Score:** pairs of neighbouring agents add gain and risk. Total cost lowers the score.
- **Hard rules:** each agent must sit inside its own position window, some agents must come before others, and total cost must stay under a budget.
- **Limits:** about 5 seconds per test, one thread, and one source file under 64 KiB.

The solver maximises the log of the score:

```
log(Q + sum of gain) - 0.002 * sum of risk - cost / budget
```

Cost depends only on the order, so every block move can be scored in O(1) with prefix sums.

## How it works

![Solver pipeline](docs/pipeline.png)

1. **Read and tighten.** Windows are narrowed using the precedence graph.
2. **Build.** Fifteen greedy orders, a budget repair loop if none fits, and an exact layered DP that finishes small or narrow tests outright.
3. **Assignment guide.** A Hungarian matching relaxes the problem. Its dual prices show which links in the current route are weaker than they should be, and they rank each agent's candidate neighbours.
4. **Kick engine, four phases.** Each round:
   - **Chain kick:** break the weakest of a few sampled links, then apply 2-7 linked block exchanges, each one breaking the weakest link the previous step created.
   - **Climb:** repair only the links that changed, with candidate-guided block moves and swaps.
   - **Splice:** where the current route and the best route place the same set of agents in a prefix, a small DP keeps the better piece from each. Good pieces survive even when the round is rejected.
   - **Accept or roll back:** simulated annealing between local optima, with rollback that copies only the changed range.
5. **Final polish.** Non-adjacent block swaps, a full descent, merge DP over two interleaved chains, and a beam DP over 28-60 consecutive agents.

## What moved the score

| Version | Main change | Judge score |
| --- | --- | --- |
| v14 | Simulated annealing with assignment-guided moves | 888.18 |
| v15 | Iterated local search, block exchange, exact DP for narrow tests | 897.41 |
| v16 | Ruin and recreate kicks for tight windows | 901.41 |
| v16 | Same code, 200 ms more time | 902.89 |
| v17 | Tuned iterated local search | about 903.6 |
| - | Chain kick engine | 908.40 |
| **solver.cpp** | **Splice, four phases, cheaper rollback and move screening** | **910.85** |

### What did not help

Measured on a local suite of 25 instances calibrated to the judge scores, two seeds:

- A scenario router that classified each weak spot and picked a kick family for it: **-1.38** points, no better than a router with shuffled labels.
- Pocket DP (exact reordering of a small window) as a kick or a polish step: almost no gains.
- Branching chains, protected repair, tabu on links, replica annealing, and recombining separate runs: tied or lost.
- Four times the running time: only about **+1** point over 25 tests.

The best route found across 14 runs beat a single run by under 1 point in total. The search is close to its ceiling on these instances, and the remaining better routes sit in different basins, not one move away.

## Repository

| Path | Contents |
| --- | --- |
| `solver.cpp` | The 910.85 solver, single file |
| `tools/gen.py`, `tools/prof.json` | Instance generator with profiles calibrated to the judge scores |
| `tools/score.cpp` | Independent scorer and validity checker |
| `tools/cmp.sh`, `tools/tab.py` | Paired runner and comparison table |
| `docs/` | Figures |

## Build and run

```
g++ -O2 -std=c++17 -o solver solver.cpp
./solver < input.txt > output.txt
./solver --stats --seed 7 --ms 2000 < input.txt   # local flags: statistics, seed, time limit
```

Testing:

```
cd tools
g++ -O2 -o score score.cpp
cp ../solver base0
python3 gen.py suite 1            # writes suite/t01.txt ... t25.txt
./cmp.sh suite "base0 0 1"        # runs and scores all 25 tests
```

The generator approximates the judge's instances; it does not reproduce them.
