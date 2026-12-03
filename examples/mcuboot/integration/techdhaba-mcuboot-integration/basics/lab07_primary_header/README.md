# 07 — Read primary image version

Requires the conventional slot0_partition devicetree label. Reading a header parses metadata; it does not authenticate that metadata or validate a signature. Read the primary here to avoid secondary-offset assumptions in offset-swap mode.
