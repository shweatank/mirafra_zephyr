# Exercise 3: worked solution

## Task
A slow subscriber expects every historical value. Explain why a message subscriber or explicit queue fits that requirement.

## Reasoning
A normal subscriber receives channel references. Reading later can return a newer channel message.

Listener work increases the publish call duration.

## Reference behavior
The listener observes each synchronous publication. The practical pipeline reports sequence, validity and alarm state.

## Concrete answer and verification
A normal subscriber queue carries a channel reference, so later reads can see the newest value. Select a message subscriber with sufficient bounded storage or copy records into an explicit queue when history matters.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
Listener work increases the publish call duration. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
