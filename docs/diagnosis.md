# Why the search stops improving

After many ideas tied or lost, I stopped building and measured the solver instead. The search itself was not changed. The figures below come from instrumented runs on the 25 local instances.

## Where the gain comes from

![Gain over time](gain_over_time.png)

- **83%** of the total improvement is found in the first **0.1 s**, and **99%** by 1.37 s.
- Engine phases 2-4 use 70% of the clock for about 1% of the gain. That 1% is still worth about **4 points**, so the late search is not useless.
- Running the quick descent again on the finished route finds nothing. The early gains are simply easy, not a better kind of move.

## What happens to each kick

| Phase | Kicks undone by climb | Kicks reaching a better local optimum | Routes never seen before | Promising moves blocked by the rules |
| --- | --- | --- | --- | --- |
| 1 | 7-14% | about 9% | 100% | 59-77% |
| 2 | 10-16% | about 3.5% | 100% | 65-77% |
| 3 | 8-14% | about 2.8% | 100% | 65-77% |
| 4 | 8-13% | about 1.3% | 97-98% | 65-77% |

The search keeps finding new routes, and climb rarely undoes a kick. The new routes are just rarely better. The share of blocked moves is high from the start, so it does not explain the slowdown.

## How far away are the better routes?

I compared 40 finished routes with the best route found for the same test across 14 runs:

- They share only **30-83%** of their links.
- The differences form locked groups of **21-272** links.
- In **0 of 40** cases could a single group be copied legally and improve the route. Pairs of groups worked in 2 of 40.

So better routes exist, but they sit in different basins, not one move away.

## How much is left?

| Measure | Points over 25 tests |
| --- | --- |
| Best of 14 runs minus one run | 0.9 |
| Four times the runtime | about 1 |

Two independent measures agree: on these instances, a better search of the same kind can gain about one point. Going further would need structure in the judge's data that the local generator does not have, which is the probe I would run next.
