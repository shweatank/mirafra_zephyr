# Regenerating the course

Use a separate working branch and review changes before committing. Assembly
regenerates lesson folders, so do not run it over uncommitted learner edits.

- `curriculum.py`: authored problems, definitions, explanations, misconceptions and tasks.
- `new_projects.py`: complete new teaching applications.
- `solutions.py`: worked answers and concrete reference changes.
- `assemble_series.py`: project copies, provenance, exercises and lesson metadata.
- `render_series.mjs`: editable PowerPoint authoring using @oai/artifact-tool.
- `validate_native.py`: actual native configure/build/run evidence and source-equivalent deduplication.
- `validate_arm.py`, `validate_ble.py`, `validate_boot.py`: STM32, FRDM-RW612 and signed sysbuild checks.
- `check_delivery.py`: PPTX/PDF count, notes, text geometry and internal-link checks.

Assembly uses only the preserved repository material and the authored files:

```sh
python training/tools/assemble_series.py
```

The PowerPoint builder requires the documented @oai/artifact-tool runtime and
presentation helper paths. Set `RUNTIME_NODE`, `RUNTIME_NODE_MODULES`,
`RUNTIME_PYTHON`, and `PRESENTATION_SKILL_DIR` to an installed compatible runtime.
Keep its temporary build directory outside synchronized source. The published
PPTX and PDF files can be used without this authoring runtime.

For native verification on Linux with the v4.2.0 checkout and host prerequisites:

```sh
python training/tools/validate_native.py --zephyr /absolute/path/to/zephyr \
  --build-root /absolute/path/outside/repository/native-builds --solutions
```

Identical relevant source and configuration trees share one actual build/run.
The JSON lists every source-equivalent project path. Intentional fatal and
configuration-failure exercises must be interpreted according to their answer
guides and must never be described as a normal hardware pass.
