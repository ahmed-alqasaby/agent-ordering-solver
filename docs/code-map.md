# Code map of `solver.cpp`

Lines refer to `solver.cpp` in this repository. Stages are listed in the order they run.

| Stage | Function | Line | What it does |
| --- | --- | --- | --- |
| Input | `readData` | 54 | Reads the instance, closes precedence transitively, tightens every window |
| Route state | `Route` | 84 | Order, positions, prefix sums of output and price, running totals |
| Move scoring | `delta` | 164 | Exact change of cost, gain and risk for a block exchange, O(1) |
| Move checking | `legal` | 177 | Windows and precedence for a block exchange |
| Greedy build | `construct` | 125 | 15 list-scheduling passes with a deadline guard |
| Budget repair | `descend`, `weave`, `costDP`, `anneal` | 319, 208, 359, 292 | Find any route under budget when the greedy ones are not |
| Exact DP | `frontier` | 1110 | Layered DP on (placed set, last agent); proves optimality on narrow tests |
| Assignment guide | `matchSeed` | 1014 | Hungarian matching; dual prices and three decoded routes |
| Candidate order | `candidates`, `rerank` | 145, 1185 | Rank each agent's best successors and predecessors |
| Engine | `Engine` | 448 | The kick, climb, splice and accept loop |
| Engine round | `Engine::run` | 923 | Temperature, budget price, stall widening, rollback |
| Kick choice | `Engine::kick` | 876 | Chooses chain, rebuild, link, rotation or swap |
| Chain kick | `Engine::chain` | 772 | 2-7 linked block exchanges from a weak link |
| Rebuild kick | `Engine::rebuild` | 658 | Remove 3-11 agents and reinsert them |
| Climb | `Engine::climb`, `Engine::scan` | 608, 587 | Improve only around changed links |
| Splice | `Engine::splice` | 726 | Keep the better pieces of the current and best routes |
| Long moves | `Engine::long3optPass` | 616 | Block moves to distant cuts on wide tests |
| Schedule | `solve` | 1216 | Order of all stages and their deadlines |
| Final polish | `bridges` | 386 | Swaps of two non-adjacent blocks |
| Section DP | `sweep`, `diagrams` | 1318, 1405 | Beam DP over 28-60 consecutive agents |
| Output | `main` | 1421 | Flags, final validity check, output |

## Time schedule (main branch)

![Time spent vs points earned](time_budget.png)

The table gives the deadlines as fractions of the time limit. Stages that finish early hand their time to the next one, so the chart above shows the measured times.

| Fraction of the limit | Stage |
| --- | --- |
| 0 - 0.10 | Build, budget repair, exact DP, assignment guide |
| 0.10 - 0.28 | Engine phase 1: 2 candidates, temperature T to 0.38 T |
| up to 0.395 | Second assignment guide on the improved route |
| 0.395 - 0.58 | Engine phase 2: 5 candidates, 0.49 T to 0.21 T |
| 0.58 - 0.78 | Engine phase 3: 0.42 T to 0.20 T |
| 0.78 - 0.98 | Engine phase 4: 0.36 T to 0.07 T |
| 0.98 - 0.997 | Bridges, descent, merge DP |

T is set from the measured spread of link values. Section DP runs in the last 0.5% on narrow, dense or correlated tests.
