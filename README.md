###Cheetah Optimization Algorithm

1. Intuition

Cheetahs hunt using short bursts of very fast, directed runs to chase prey, interleaved with searching and stalking. We translate that into an optimization metaheuristic as follows:

Maintain a population of candidate solutions (cheetahs).

Each iteration has two behaviours:

Directed (exploitation): Move cheetahs toward the best-known solution (the "prey") with a strong, fast displacement.

Searching (exploration): Occasionally perform random jumps (stalk/scan) or Lévy-like steps to avoid local optima.

Control the balance with a parameter p (probability of exploitation) that can change over time.

This yields a simple population-based search that works well on continuous 2D benchmark functions and is easy to extend to higher dimensions.

##2) Algorithm (high-level pseudo-code)
Initialize population of N cheetahs (random positions in bounds)
Evaluate fitness of each cheetah
best = best cheetah
for t in 1..T:
decrease/randomize exploration factor (optional)
for each cheetah i:
if rand() < p(t): // exploitation (hunt)
move toward best with strong step + small random perturbation
else: // exploration (search)
perform a random or levy-like step
clip to bounds
evaluate fitnesses
update best
record positions for visualization
return best
