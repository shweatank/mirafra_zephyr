# Exercise 2: worked solution

## Task
Run two simulator sessions with the same flash backing file and verify the saved threshold loads.

## Reasoning
A message queue preserves accepted records. zbus publishes the latest processed state to observers.

The board extension requires verified sensor wiring, persistence layout, radio setup and update recovery evidence.

## Reference behavior
The native pipeline publishes valid and invalid synthetic records, saves/loads threshold 31000, and reports invalid=1 dropped=0 under normal load.

## Concrete answer and verification
Run the practical app twice with its own `-flash=/absolute/path/to/capstone.bin`. The first run saves 31000 and the second reports loaded_threshold=31000 without an unnecessary rewrite.

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
The board extension requires verified sensor wiring, persistence layout, radio setup and update recovery evidence. Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
