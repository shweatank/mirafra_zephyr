# Exercise 2: worked solution

## Task
Add a second listener that records a bounded diagnostic count.

## Reasoning
A listener callback executes synchronously in the publisher context. Keep it short and obey that context's restrictions.

Listener work increases the publish call duration.

## Reference behavior
The listener observes each synchronous publication. The practical pipeline reports sequence, validity and alarm state.

## Concrete answer and verification
The practical solution adds a second synchronous listener with a bounded publication counter. Both observers stay short and never block on unrelated work.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Listener work increases the publish call duration. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
