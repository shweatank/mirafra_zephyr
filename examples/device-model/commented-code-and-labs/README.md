# TechDhaba Zephyr training code

Start with the PowerPoint and the line-by-line Markdown guide. `snippets/` contains independent teaching fragments. Do not combine these files indiscriminately.

## Complete projects
- projects/gpio_poll: complete application using led0 and sw0 aliases.
- projects/uart_poll: complete polling echo application.
- projects/uart_irq: complete IRQ RX application with a bounded queue and a thread echo consumer.
- projects/td_tmp102_app: complete custom sensor source, local binding and build files.
- projects/host_tests: SDK-independent C conversion test.

Every nonblank source line has a comment, or is itself a comment. Macro comments preserve trailing backslash continuations. Blank lines separate logical blocks.

## Board adaptation
UART and sensor overlay templates deliberately use unresolved controller names. Inspect the board DTS, pinctrl and schematic. Copy app.overlay.template to app.overlay, substitute a verified controller label and add the correct pinctrl if required. Select a free UART with no conflicting console/shell owner. The custom sensor needs an external TMP102, correct power, pull-ups and an address of 0x48. Avoid enabling the upstream and private driver for the same target address. GPIO uses existing led0 and sw0 aliases when available.

Run these commands from this ZIP root in an active Zephyr environment:

```sh
west build -p always -d build/gpio -b frdm_rw612/rw612 projects/gpio_poll
west flash -d build/gpio
west build -p always -d build/temp -b frdm_rw612/rw612 projects/td_tmp102_app
west flash -d build/temp
```

The TMP102 contract supports continuous normal 12-bit mode only. It rejects shutdown or extended mode. A successful fetch marks the cache valid. A failed fetch clears validity. An unsupported channel reports -ENOTSUP. Multiple callers need an outer ownership policy to associate fetch/get pairs.

## Verification
Host test: `cc -std=c11 -Wall -Wextra -Werror projects/host_tests/test_tmp102_decode.c -o /tmp/td_decode && /tmp/td_decode`

All 4096 normal-mode 12-bit codes and five reference vectors passed. Zephyr applications have not been compiled with a Zephyr SDK or run on hardware here. UART async and raw TX queue examples remain explicitly labelled fragments and require implementation-specific ownership and recovery integration.
