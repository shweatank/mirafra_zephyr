# Load symbols from the MCUboot domain with west debug --domain mcuboot.
break main
break boot_go
# Use the application's ELF in a SEPARATE session for these:
# break z_arm_reset
# break z_prep_c
# break main
# backtrace
# info registers
