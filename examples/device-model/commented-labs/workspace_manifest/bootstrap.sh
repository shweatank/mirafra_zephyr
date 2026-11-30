#!/usr/bin/env bash
set -eu # Stop on failed commands and unset variables.
# Run from the training folder that contains west.yml.
west init -l . # Create the parent workspace using this local manifest.
west update # Fetch Zephyr and imported dependency revisions.
west zephyr-export # Register this checkout with CMake package discovery.
# Use the activated Python environment for the matching requirements.
python -m pip install -r ../zephyr/scripts/requirements.txt
# Save the exact resolved commit manifest for reproducibility evidence.
west manifest --freeze > frozen-west.yml
# For a deliberate custom filename, set: west config manifest.file west.yaml
