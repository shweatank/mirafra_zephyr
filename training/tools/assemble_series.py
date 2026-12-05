#!/usr/bin/env python3
"""Assemble source projects, lesson metadata and standalone exercise folders."""
import json, shutil, re, hashlib
from pathlib import Path
from curriculum import TOPICS
from new_projects import create, write

REPO=Path(__file__).resolve().parents[2]
TRAIN=REPO/'training'
MASTER=json.loads((REPO/'examples/comprehensive/masterclass_content.json').read_text())
ZEPHYR_COMMIT='413b789deb391d3a37d06b463288a5fe765ee57e'

# These projects need a physical target or an Arm/module installation. Other
# examples have an executable native route, even where a later board lab is offered.
HARDWARE={'gpio','uart-poll-irq','uart-async-dma','i2c','spi','pwm','adc','custom-gpio','custom-uart','ble','mcuboot'}
SOURCE_LOG=[]

def copy_project(key,dst):
    dst=Path(dst)
    if key.startswith('new/'):
        create(dst,key.split('/',1)[1],REPO)
        return 'New TechDhaba v4.2.0 teaching project'
    if key.startswith('projects/'):
        src=REPO/'examples/comprehensive'/key
    elif key.startswith('day5/'):
        src=REPO/'examples/day-05/all-topics'/key.split('/',1)[1]
    elif key.startswith('day8/'):
        src=REPO/'examples/day-08'/key.split('/',1)[1]
    elif key.startswith('custom-'):
        family,sample=key.split('/')
        stem='stm32f407_gpio' if family=='custom-gpio' else 'stm32f407_uart'
        module=REPO/'examples/custom-drivers'/stem
        src=module/'samples'/sample
        shutil.copytree(src,dst,dirs_exist_ok=True)
        shutil.copytree(module,dst/'module',dirs_exist_ok=True,
            ignore=shutil.ignore_patterns('validation','*.pptx','*.pdf'))
        cm=dst/'CMakeLists.txt'
        cm.write_text(cm.read_text().replace('${CMAKE_CURRENT_SOURCE_DIR}/../..','${CMAKE_CURRENT_SOURCE_DIR}/module'))
        return str(src.relative_to(REPO))
    else: raise ValueError(key)
    shutil.copytree(src,dst,dirs_exist_ok=True,
        ignore=shutil.ignore_patterns('VIDEO_PROMPT.md','*.pyc','__pycache__'))
    cm=dst/'CMakeLists.txt'
    if cm.exists() and '../common' in cm.read_text():
        shutil.copytree(src.parent/'common',dst/'common',dirs_exist_ok=True)
        cm.write_text(cm.read_text().replace('../common','common'))
    return str(src.relative_to(REPO))

EXPECT={
 'overview':'The minimal app prints five heartbeats. The practical app interleaves main and worker output.',
 'setup-west':'Both build folders contain their own .config and zephyr.dts. Revisions match the captured environment.',
 'build-generated':'The final hardware and software files agree with their source inputs. The ELF contains the application symbols.',
 'boot-init':'The minimal app prints init markers 12PQA before main. The practical app starts after initialization.',
 'cmake-scopes':'The minimal app prints alarm=1. The practical app prints milli_c=31000 alarm=1.',
 'kconfig':'The output includes the configured period. Applying debug.conf changes the resolved period to 50 ms.',
 'devicetree':'The minimal app prints DT value=7. The virtual-driver application reads initial value 7 from its device.',
 'device-model':'The minimal counter starts at 7. The practical app demonstrates independent device values 10 and 100.',
 'threads':'The static app prints worker and main messages. The dynamic app joins its worker and prints result=42.',
 'scheduling':'The logs show the bounded worker burst and main ticks. Compare order and delays between cooperative and preemptive variants.',
 'timing':'The one-shot reports one expiry. The absolute-deadline example reports five releases and their observed lateness.',
 'interrupts':'Context output distinguishes the timer ISR and a thread. The queue example reports copied records and dropped puts.',
 'workqueues':'Delayed work runs once after the rescheduled delay. The counted-work example reports event batches.',
 'mutexes':'The minimal threshold is 31000. The practical protected counter reaches 2000 after both workers finish.',
 'semaphores':'With limit one, the second nonblocking take fails. Timer notifications wake the practical worker.',
 'message-queues':'Consumers receive accepted records. Slowing the worker causes reported overload or sequence gaps.',
 'fifo-lifo':'The FIFO yields values in insertion order. The practical pipeline returns all allocated blocks to the slab.',
 'events-polling':'The event example prints flags=1 count=1. Poll readiness precedes the actual resource take.',
 'memory':'Two slab allocations fit, the next fails, and a released block can be reused. Pool ownership stays balanced.',
 'atomics-ringbuffers':'The minimal stream accepts a bounded prefix. The practical parser decodes fragmented frames safely.',
 'gpio':'PD12 blinks. A debounced PA0 press produces one accepted event after the input settles.',
 'uart-poll-irq':'A terminal receives the greeting. The IRQ example reports bytes without a polling receive loop.',
 'uart-async-dma':'TX completion precedes buffer reuse. RX reports valid ranges and returns storage on buffer release.',
 'i2c':'A connected TMP102 produces signed milli-Celsius values. A missing device produces an error with valid=0.',
 'spi':'The wired PC3-PC2 loopback returns match=1. The practical app reports the first mismatched byte if comparison fails.',
 'pwm':'PD12 receives a 1 kHz PWM waveform. The minimal duty is 25 percent and the practical fade changes pulse duration.',
 'adc':'The app prints raw counts, conversion return code, and millivolts when conversion succeeds. Compare against a meter.',
 'custom-gpio':'The custom GPIO API path blinks PD12 and makes the LED follow the debounced PA0 input. Verify on hardware.',
 'custom-uart':'The echo lab returns input. The PA2-PA3 loopback lab validates its transmitted pattern through the private API.',
 'logging':'Information, debug and warning messages follow configured filtering. Diagnostics reports counters and stack-query results.',
 'zbus':'The listener observes each synchronous publication. The practical pipeline reports sequence, validity and alarm state.',
 'storage':'NVS increments its stored count on each run with the same backing file. Settings first saves 31000 and later loads it.',
 'ble':'The client sees the advertised name. After subscribing, it receives four-byte little-endian counter notifications.',
 'networking':'UDP and TCP loopback each print match=1 and the expected sent/received byte counts.',
 'modules':'The consumer prints module alarm=1 from the local reusable policy module.',
 'mcuboot':'The application prints its health decision and confirmation return code. This alone does not demonstrate an update or rollback.',
 'testing':'The minimal Ztest suite passes three boundary cases. The practical suite passes six policy cases.',
 'debugging':'The safe app prints reading=31000 alarm=1. Fatal injection is opt-in and intentionally terminates the simulator.',
 'power-production':'The practical runtime-PM device returns 42 and reports suspended after balanced transactions. Physical power remains a board test.',
 'capstone':'The native pipeline publishes valid and invalid synthetic records, saves/loads threshold 31000, and reports invalid=1 dropped=0 under normal load.',
}

def target(topic):
    if topic['slug']=='ble': return 'frdm_rw612'
    if topic['slug']=='mcuboot': return 'stm32f4_disco'
    return 'stm32f4_disco' if topic['slug'] in HARDWARE else 'native_sim/native/64'

def app_readme(t,p,flavour,origin):
    rel=p.relative_to(REPO).as_posix(); board=target(t)
    build=f"build/td-{t['id']:02d}-{flavour}"
    sysbuild=' --sysbuild' if t['slug']=='mcuboot' else ''
    command=f'west build -p always{sysbuild} -b {board} "$TD_REPO/{rel}" -d {build}'
    runtime=f'west build -d {build} -t run' if board.startswith('qemu') else (
        f'{build}/zephyr/zephyr.exe -no-color -stop_at=8' if board.startswith('native') else f'west flash -d {build}')
    wiring='No external wiring for the native route. The input or device is synthetic where stated.'
    if t['slug'] in HARDWARE:
        wiring={
         'gpio':'STM32F407 Discovery: on-board PD12 LED and PA0 user button. Observe polarity in the board DTS.',
         'uart-poll-irq':'STM32F407: USART2 PA2 TX to adapter RX, PA3 RX to adapter TX, common GND, 3.3 V TTL, 115200 8N1. Console consumers are disabled for this lab. The original Discovery ST-LINK does not guarantee a routed UART virtual COM port.',
         'uart-async-dma':'STM32F407: USART2 PA2/PA3 and common GND, 3.3 V TTL. The supplied overlay assigns DMA1 streams 5/6 channel 4. Verify driver support and board wiring. Console consumers are disabled.',
         'i2c':'External TMP102, normal 12-bit mode, address 0x48 with ADD0 tied to ground. Connect SCL to PB6, SDA to PB9, compatible 3.3 V supply and common ground. Provide suitable pull-ups. The board codec already uses this I2C bus at 0x4A.',
         'spi':'Wire SPI2 MOSI PC3 directly to MISO PC2. SCK is PB10. No external slave or CS wire is required for this loopback. The overlay removes ADC ownership of PA6 and reserves SPI pins through pinctrl.',
         'pwm':'On-board PD12 LED: TIM4 channel 1. Use a scope if available. No concurrent GPIO owner of PD12.',
         'adc':'ADC1 channel 1 on PA1. Use a safe 0–3.3 V input source and common ground. Never exceed MCU absolute limits. The board configuration must match VDDA/reference assumptions.',
         'custom-gpio':'On-board PD12 green LED and PA0 user button. The embedded module and overlay replace stock ownership for the selected GPIO controllers.',
         'custom-uart':'USART2 PA2 TX / PA3 RX, compatible 3.3 V peer and common ground. For loopback connect PA2 to PA3. Use the module wiring guide. The laboratory disables the normal serial console.',
         'ble':'FRDM-RW612, compatible debug probe, J10 serial console at 115200 8N1, and a BLE central/client. Follow v4.2.0 board setup, run west blobs fetch hal_nxp, and verify the selected radio blob exists.',
         'mcuboot':'STM32F407 Discovery, Arm toolchain, ST-LINK and MCUboot/crypto modules from west update. The supplied 1 MiB flash layout reserves 128 KiB boot, 384 KiB slot 0, 384 KiB slot 1 and 128 KiB scratch. Read WORKFLOW.md before flashing. This layout replaces existing firmware regions.'
        }[t['slug']]
    origin_text=origin
    write(p,'ORIGIN.md',f'# Provenance\n\n{origin_text}\n\nAdapted into this topic series on 6 December 2026. Existing SPDX notices are retained. Zephyr baseline: v4.2.0, {ZEPHYR_COMMIT}. Old validation records inside a reused module describe historical runs, not this delivery. Current checks are indexed in training/VALIDATION.md.\n')
    write(p,'README.md',f'''# {t['title']}: {flavour}

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Objective
{t['definition']}

## Target and requirements
Board target: `{board}`. Exact source commit: `{ZEPHYR_COMMIT}`.

{wiring}

Read the setup guide in `training/SETUP.md`. Set TD_REPO to the absolute clone path and run from an initialized west workspace. Keep build output outside the source folders.

```sh
{command}
{runtime}
```

For physical serial output use a terminal such as `python -m serial.tools.miniterm YOUR_PORT 115200` and reset the board. YOUR_PORT must name the actual host serial port. An application that disables the console uses its described LED, UART peer, debugger or counter evidence instead.

## Read the project
- `src/main.c`: execution flow, API calls and checked results.
- `CMakeLists.txt`: source selection and build requirements.
- `prj.conf`: software feature requests.
- `boards/`, `app.overlay` and `dts/bindings/`, when present: hardware selection and validated properties.
- `include/`, `common/` or `module/`, when present: public interfaces, shared logic, and reusable implementation.
- `Kconfig`, when present: definitions for custom configuration symbols.

## Expected observations, not a captured result
{t['expect']}

## Debugging
1. Confirm the selected board and Zephyr revision.
2. Read configuration warnings before the compiler errors.
3. Inspect `.config` and `zephyr.dts` for the requested feature and device.
4. Check readiness and every relevant transfer/allocation return code.
5. Record actual output, injected condition and expected result separately.

## Validation
Read `training/VALIDATION.md` and `training/validation/native-results.json` for actual builds and execution. Hardware behavior is untested unless an explicit matching record says otherwise. A native build does not prove electrical I/O, DMA, radio behavior, MCUboot rollback, or current consumption.
''')
    return command,runtime

def solve_notes(t,n):
    # Answer guides include specific expected evidence and technical reasoning.
    return f'''# Exercise {n}: worked solution

## Task
{t['tasks'][n-1]}

## Reasoning
{t['ideas'][min(n-1,3)]}

{t['traps'][min(n-1,1)]}

## Reference behavior
{t['expect']}

## Concrete answer and verification
{t['solution_answers'][n-1]}

The `reference/` folder contains the complete correct reference application. Compare its source with your starter and any `solution.patch`. Some tasks ask for design or build evidence rather than a firmware change. For those tasks, the answer above supplies the required reasoning and commands.

## Common incorrect approach
{t['traps'][min(n-1,1)]} Do not mark success from compilation alone. Record the acceptance evidence described in the exercise.
'''

def main():
    # Import separately so the course brief remains readable.
    from solutions import ANSWERS, apply_solution
    curriculum=[]
    for i,t in enumerate(TOPICS,1):
        t=dict(t); t['id']=i; t['folder']=f'{i:02d}-{t["slug"]}'
        t['board']=target(t); t['native']=t['slug'] not in HARDWARE
        t['expect']=EXPECT[t['slug']]
        t['solution_answers']=ANSWERS[t['slug']]
        m=MASTER[t['module']-1]
        t['background']=[m['entries'][e] for e in t['entries']]
        t['references']=list(dict.fromkeys([
            f'https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0',
            *[e['reference'] for e in t['background']],
        ]))
        if t['slug'] in {'custom-gpio','custom-uart','gpio','adc','pwm','spi','i2c'}:
            t['references'].append('https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts')
        if t['slug'] in {'custom-gpio','custom-uart'}:
            t['references'].append('https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf')
        if t['slug']=='i2c': t['references'].append('https://www.ti.com/lit/ds/symlink/tmp102.pdf')
        if t['slug']=='ble': t['references'].append('https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst')
        root=TRAIN/t['folder']; root.mkdir(parents=True,exist_ok=True)
        for flavour in ['minimal','practical']:
            p=root/'examples'/flavour
            if p.exists(): shutil.rmtree(p)
            origin=copy_project(t[flavour],p)
            SOURCE_LOG.append({'topic':i,'flavour':flavour,'origin':origin})
            # Reused private module gets a self-contained local path. Other
            # source corrections are applied before copying exercise starters.
            if t['slug']=='modules':
                f=p/'src/main.c'; f.write_text(f.read_text().replace('td_policy_alarm','td_alarm_high'))
            if t['slug']=='device-model' and flavour=='minimal':
                f=p/'src/td_counter.c'; f.write_text(f.read_text().replace('struct td_data *data = dev->data;\n    *out', 'if (out == NULL) { return -EINVAL; }\n    struct td_data *data = dev->data;\n    *out').replace('#include "td_counter.h"','#include "td_counter.h"\n#include <errno.h>'))
            if t['slug'] in {'uart-poll-irq','uart-async-dma'}:
                write(p,'boards/stm32f4_disco.overlay','''/ { aliases { uartlab = &usart2; }; };
&usart2 { status = "okay"; };
'''+('''&usart2 {
    dmas = <&dma1 5 4 (STM32_DMA_PERIPH_RX | STM32_DMA_PRIORITY_HIGH) STM32_DMA_FIFO_1_4>,
           <&dma1 6 4 (STM32_DMA_PERIPH_TX | STM32_DMA_PRIORITY_HIGH) STM32_DMA_FIFO_1_4>;
    dma-names = "rx", "tx";
};''' if t['slug']=='uart-async-dma' else ''))
                if t['slug']=='uart-async-dma':
                    f=p/'boards/stm32f4_disco.overlay'; f.write_text('#include <zephyr/dt-bindings/dma/stm32_dma.h>\n'+f.read_text())
                f=p/'prj.conf'; config=f.read_text()+'\nCONFIG_CONSOLE=n\nCONFIG_UART_CONSOLE=n\nCONFIG_LOG=n\nCONFIG_BOOT_BANNER=n\n'
                if t['slug']=='uart-async-dma': config+='CONFIG_DMA=y\n'
                # printk has no console in this lab. RX worker state is visible
                # in the debugger; the guide explains the observation route.
                f.write_text(config)
            if t['slug']=='mcuboot':
                write(p,'sysbuild.conf','SB_CONFIG_BOOTLOADER_MCUBOOT=y')
            if t['slug']=='capstone' and flavour=='practical':
                f=p/'src/main.c'; f.write_text(f.read_text().replace('#include <zephyr/settings/settings.h>','#include <zephyr/settings/settings.h>\n#include <zephyr/sys/atomic.h>'))
            command,runtime=app_readme(t,p,flavour,origin)
            if flavour=='minimal': t['build_command']=command; t['run_command']=runtime
        for n,task in enumerate(t['tasks'],1):
            flavour='minimal' if n==1 else 'practical'
            ex=root/'exercises'/f'exercise-{n:02d}'
            sol=root/'solutions'/f'exercise-{n:02d}'
            if (ex/'starter').exists(): shutil.rmtree(ex/'starter')
            if (sol/'reference').exists(): shutil.rmtree(sol/'reference')
            (sol/'solution.patch').unlink(missing_ok=True)
            shutil.copytree(root/'examples'/flavour,ex/'starter',dirs_exist_ok=True)
            shutil.copytree(root/'examples'/flavour,sol/'reference',dirs_exist_ok=True)
            apply_solution(t,n,ex/'starter',sol/'reference',sol)
            app_readme(t,ex/'starter',f'exercise-{n:02d}-starter',f'{t[flavour]} copied into a complete exercise starter')
            app_readme(t,sol/'reference',f'exercise-{n:02d}-solution',f'{t[flavour]} with the worked exercise variant; read SOLUTION.md for changed observations')
            write(ex,'EXERCISE.md',f'''# Exercise {n}: {['Understand','Apply','Debug or design'][n-1]}

## Objective
{task}

## Prerequisites and hardware
Complete the lesson and read `starter/README.md`. Target: `{t['board']}` on Zephyr v4.2.0. {('Use the physical connections in the starter guide.' if t['slug'] in HARDWARE else 'No physical hardware is required for the native route.')}

## Starting files
Use the complete application in `starter/`. Build that path, rather than modifying the separate lesson example. Read `src/main.c`, `prj.conf`, CMake and any overlay before editing.

## Required behavior
{task}

## Steps
1. Build and observe the unchanged starter. Record its output or build artifacts.
2. Predict the effect of the requested change or identify the design failure.
3. Make the smallest relevant change. Rebuild with an isolated output folder.
4. Compare the observed result with the prediction and explain any difference.

## Hint
{t['ideas'][min(n-1,3)]}

## Expected observation
{t['expect']}
After your change, explain precisely which part of this baseline observation changes. Design-only tasks require the corrected execution or ownership sequence.

## Acceptance criteria
- The project builds for its stated target, or the requested deliberate configuration failure is reproduced and explained.
- Evidence directly answers the requested task and includes the actual board, revision and command.
- Every introduced resource has a clear owner and lifetime.
- Error paths remain bounded and observable.

## Review questions
{t['quiz']}

How would you distinguish a build success from proof of the requested runtime behavior?

Write your answer before opening the separate `solutions/exercise-{n:02d}` folder.
''')
            write(sol,'SOLUTION.md',solve_notes(t,n))
        # Attach slide source and teaching notes after examples exist.
        write(root,'references.md','# References\n\n'+'\n'.join('- '+u for u in t['references'])+'\n\nThe v4.2.0 source checkout was inspected for the API and board definitions. STM32 register sections: RM0090 GPIO, RCC and USART. No version claim relies on an unpinned latest page.\n')
        write(root,'README.md',f'''# {i:02d}. {t['title']}

TechDhaba · Prashant Soni · Zephyr v4.2.0

{t['definition']}

## Learn
- [Editable PowerPoint](slides/TechDhaba_{i:02d}_{t['slug']}.pptx)
- [Matching PDF](slides/TechDhaba_{i:02d}_{t['slug']}.pdf)
- [Trainer notes and slide script](notes/trainer-notes.md)
- [Minimal application](examples/minimal/README.md)
- [Practical application](examples/practical/README.md)
- [Exercise 1](exercises/exercise-01/EXERCISE.md), [exercise 2](exercises/exercise-02/EXERCISE.md), [exercise 3](exercises/exercise-03/EXERCISE.md)
- [Separate worked solutions](solutions)
- [Official references](references.md)

## Prerequisites
Basic C. Follow the [course setup](../SETUP.md) and earlier topics in the [roadmap](../learning-roadmap.md). Target: `{t['board']}`. Estimated teaching plus practice: 60–120 minutes. This is a planning estimate, not measured learner time.

## Practical boundary
{t['traps'][0]}

## Actual verification
See the matching paths in [validation records](../VALIDATION.md). Hardware execution is not claimed. Examples and solutions include complete source even when a slide displays only a short excerpt.
''')
        curriculum.append(t)
        print(f'Assembled {i:02d} {t["slug"]}',flush=True)
    write(TRAIN,'curriculum.json',json.dumps(curriculum,indent=2))
    write(TRAIN,'source-map.json',json.dumps(SOURCE_LOG,indent=2))
    rows=['| # | Topic | Target | Teaching + practice |','| --- | --- | --- | --- |']
    for t in curriculum: rows.append(f'| {t["id"]:02d} | [{t["title"]}]({t["folder"]}/README.md) | `{t["board"]}` | 60–120 min |')
    index='\n'.join(rows)
    write(TRAIN,'learning-roadmap.md',f'''# TechDhaba Zephyr learning roadmap

Trainer: Prashant Soni. Baseline: Zephyr v4.2.0, `{ZEPHYR_COMMIT}`.

The sequence starts with build inputs, then kernel behavior, peripherals, reusable services and integration. Each topic has its own 22-slide editable presentation, matching PDF, two complete projects and three exercises with separate solutions.

{index}

Suggested gates: complete topics 01–08 before driver work, 09–20 before concurrent pipelines, 21–29 before board integration, and 30–39 before the capstone. Networking, BLE and bootloader modules have additional dependencies. Estimated times are planning assumptions.

Use the native route for software behavior. Use STM32F407 Discovery for selected wired-peripheral labs and FRDM-RW612 for BLE. Hardware validation is a separate task with recorded wiring and measurements.
''')
    write(TRAIN,'README.md',f'''# TechDhaba Zephyr topic series

**Prashant Soni · Zephyr v4.2.0 · 40 separate lessons**

Start with [SETUP.md](SETUP.md), then follow the [learning roadmap](learning-roadmap.md). Every lesson contains an editable PowerPoint, matching PDF, detailed speaker notes, a minimal example, a practical example, and three exercises with separate worked answers and reference source.

{index}

## Validation and sources
Read [VALIDATION.md](VALIDATION.md) for the actual build and runtime results. See [SOURCE_AUDIT.md](SOURCE_AUDIT.md) for the material reviewed and corrections. Expected output in teaching text is labelled and is not a captured execution result.

The baseline is pinned for reproducible teaching. This does not assert that v4.2.0 is the newest or an LTS release. Existing repository material remains in place.

## Rebuild the teaching artifacts
`tools/curriculum.py` holds the authored topic briefs. `tools/assemble_series.py` creates projects and exercise folders. `tools/render_series.mjs` generates native editable slide objects using @oai/artifact-tool. See [tools/README.md](tools/README.md) before regeneration.

## License
Code retains its SPDX notices. New TechDhaba example code uses Apache-2.0. Reused upstream and module files retain their existing licenses. Presentations are TechDhaba educational material.
''')

if __name__=='__main__': main()
