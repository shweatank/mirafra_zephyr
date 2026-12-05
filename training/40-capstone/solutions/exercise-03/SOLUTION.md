# Exercise 3: worked solution

## Task
Overload the queue and inject an invalid reading. Prove the reported drop and invalid counters match the injected conditions.

## Reasoning
Settings stores a threshold in simulated flash. Save configuration changes rather than every reading.

The board extension requires verified sensor wiring, persistence layout, radio setup and update recovery evidence.

## Reference behavior
The native pipeline publishes valid and invalid synthetic records, saves/loads threshold 31000, and reports invalid=1 dropped=0 under normal load.

## Concrete answer and verification
Make the consumer lower priority than the nonblocking producer, remove producer sleeps and reduce queue capacity to two. Keep invalid sample at sequence zero so an accepted invalid sample is visible. Count every rejected put, wait for the consumer to drain, and compare accepted+rejected with eight attempts.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
The board extension requires verified sensor wiring, persistence layout, radio setup and update recovery evidence. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
