from pathlib import Path
import json,csv,shutil,sys,textwrap,re
sys.path.insert(0,'/tmp')
from master_notes import NOTES
from master_meta import META
R=Path('/workspace/scratch/464b911bdd1c/output/zephyr_masterclass');Z=Path('/tmp/techdhaba-zephyr-v4.2.0')
mods=json.loads((R/'requirements_inventory.json').read_text()); allrows=[]
# Verified pinned source directories, used in place, not claimed as independently portable copies.
LABS=[
('dma','tests/drivers/dma/loop_transfer','DMA completion, routing and transfer verification'),
('adc','samples/drivers/adc/adc_dt','ADC channel and analog measurement'),
('pwm','samples/basic/blinky_pwm','PWM period and duty cycle'),
('counter','samples/drivers/counter/alarm','Hardware counter alarms'),
('watchdog','samples/drivers/watchdog','Watchdog setup and controlled expiry'),
('rtc','samples/drivers/rtc','Calendar time with a real RTC'),
('i2s','samples/drivers/i2s/output','I2S buffers and clocking'),
('can','samples/drivers/can/counter','CAN frames, filters and transceiver wiring'),
('usb','samples/subsys/usb/console','USB device console'),
('spi','samples/drivers/spi_flash','SPI transaction and flash peripheral'),
('uart_async','samples/drivers/uart/async_api','Asynchronous UART buffer lifecycle'),
('sensor','samples/sensor/bme280','Sensor API channel conversion'),
('bluetooth_central','samples/bluetooth/central_ht','BLE central discovery and temperature notifications'),
('bluetooth_peripheral','samples/bluetooth/peripheral_ht','BLE temperature peripheral'),
('bluetooth_security','samples/bluetooth/peripheral_sc_only','BLE secure connections policy'),
('wifi','samples/net/wifi/shell','FRDM-RW612 link setup and diagnostics'),
('mqtt','samples/net/mqtt_publisher','Broker connection, publish and keepalive'),
('http_tls','samples/net/sockets/http_client','HTTP request and secure transport configuration'),
('littlefs','samples/subsys/fs/littlefs','Filesystem mounting and recovery'),
('fatfs','samples/subsys/fs/fatfs_fstab','FAT-backed filesystem integration'),
('settings','samples/subsys/settings','Settings handlers and persistence'),
('smp_update','samples/subsys/mgmt/mcumgr/smp_svr','Image upload using an actual management transport'),
('device_pm','samples/subsys/pm/device_pm','Device PM transition behavior'),
('userspace','samples/userspace/hello_world_user','User thread and object permissions'),
('shared_memory','samples/userspace/shared_mem','Userspace shared memory domain'),
('ipc','samples/subsys/ipc/ipc_service/icmsg','Two-core IPC service lifecycle'),
('openamp','samples/subsys/ipc/openamp','RPMsg/OpenAMP integration'),
('tfm','samples/tfm_integration/psa_crypto','PSA services and TF-M isolation'),
('zbus_message','samples/subsys/zbus/msg_subscriber','Per-publication message copies'),
('zbus_priority','samples/subsys/zbus/priority_boost','zbus observer priorities'),
]
valid=[]
for slug,path,title in LABS:
 src=Z/path
 if not src.exists():print('MISSING sample:',path);continue
 p=R/'upstream_labs'/slug;p.mkdir(parents=True,exist_ok=True)
 # Source snapshots retain SPDX headers; use original workspace location for builds.
 shutil.copytree(src,p/'reference_source',dirs_exist_ok=True)
 meta_file=src/('testcase.yaml' if (src/'testcase.yaml').exists() else 'sample.yaml')
 import yaml
 data=yaml.safe_load(meta_file.read_text()) if meta_file.exists() else {}
 candidates=[]
 for t in (data.get('tests') or {}).values():
  for key in ('integration_platforms','platform_allow'):
   vals=t.get(key,[])
   if isinstance(vals,str):vals=vals.split()
   candidates+=vals
 candidates=list(dict.fromkeys(candidates))
 target=candidates[0] if candidates else 'SELECT_SUPPORTED_BOARD'
 if slug=='wifi':target='frdm_rw612'
 sysbuild='--sysbuild ' if slug in ['smp_update','ipc','openamp','tfm'] else ''
 cmd=f'west build -p always {sysbuild}-b {target} "$ZEPHYR_BASE/{path}" -d build/upstream_{slug}'
 p.joinpath('LAB.md').write_text(f'''# {title}

Class D: upstream integration lab; hardware validation not performed here.
Pinned Zephyr v4.2.0 commit: 413b789deb391d3a37d06b463288a5fe765ee57e.
Original source: {path}
Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/{path}

The reference_source folder is an unmodified source snapshot for study. Build from the original workspace location because shared include paths, snippets and sibling files may be required.

## Prerequisites and target selection
Read the pinned README.rst, {meta_file.name}, all relevant board overlays and Kconfig. Candidate targets from its own metadata: {', '.join(candidates[:12]) or 'not listed; select by the documented hardware requirements'}.
The command below is a starting configuration, not an assertion that it works on every board. Apply the documented configuration fragments/sysbuild flags for the selected sample variant. Never substitute STM32F407 or RW612 blindly.

```sh
{cmd}
```
Use west flash -d build/upstream_{slug} only after validating the target, probe, memory layout and sample prerequisites. Simulator samples may use the run target instead.

## Walkthrough
1. Trace main/entry, initialization, callback context and buffer ownership in reference_source.
2. List every required CONFIG_ symbol and hardware node. Read the generated .config and zephyr.dts.
3. Identify success/error return paths and the expected output described in the upstream README.
4. Build on the documented target and save the complete log; then run the experiment below.

## Experiment and evidence
Demonstrate {title.lower()}. Capture actual output, configuration, target revision, external wiring/tools and at least one deliberate error case. Expected behavior is defined in the pinned upstream README; it is not a captured run supplied by this pack.

## Common mistakes
Missing external modules/blobs, unsupported board capabilities, incorrect pinctrl, conflicting console ownership, missing transport configuration and invalid memory partitions. Inspect these before changing API calls.
''')
 valid.append(dict(slug=slug,path=path,title=title,candidates=candidates,target=target))
(R/'upstream_labs.json').write_text(json.dumps(valid,indent=2))
shutil.copy(Z/'LICENSE',R/'UPSTREAM_LICENSE.txt')
(R/'THIRD_PARTY_NOTICES.md').write_text('Upstream reference_source directories are copied from Zephyr v4.2.0, commit 413b789deb391d3a37d06b463288a5fe765ee57e, https://github.com/zephyrproject-rtos/zephyr. Preserve each source file SPDX notice; the top-level Apache-2.0 license is supplied as UPSTREAM_LICENSE.txt. Some files carry other SPDX licenses: their original notices remain authoritative. No SDK, binary radio blobs, private signing keys or proprietary inputs are bundled.\n')
# Explain expected output and mistakes at topic level with project-level implementation context.
NEW_IDS={3,7,8,9,10,11,12,13,16,19,22,23,24}
for m in mods:
 mid=m['id']; meta=META[mid];importance,project,overview,context,q,a,ref=meta
 if not (Z/ref).exists():
  # Preserve a valid pinned source reference if a doc moved in this release.
  ref='doc/kernel/index.rst' if mid in [5,7,8,9] else 'doc/index.rst'
 rows=NOTES[mid].strip().splitlines();assert len(rows)==len(m['topics'])
 m.update(importance=importance,project=project,overview=overview,context=context,question=q,answer=a,reference='https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/'+ref,expanded=mid in NEW_IDS)
 m['entries']=[]
 for j,(title,row) in enumerate(zip(m['topics'],rows),1):
  explanation,code=row.split('|',1);code=code.replace('\\n','\n')
  # Use valid original path for DMA test, not a nonexistent sample directory.
  code=code.replace('samples/drivers/dma/loop_transfer','tests/drivers/dma/loop_transfer')
  if mid==1 and j==3:code='const struct device *dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));'
  tid=f'{mid:02d}.{j:02d}'
  typ='D' if ('YOUR_' in code or 'SELECT_' in code or code.lstrip().startswith('/*') or mid in [1,2,3,22,23,24]) else 'B'
  entry=dict(id=tid,title=title,explanation=explanation,code=code,example_class=typ,importance=importance,project=project,module=mid,reference=m['reference'],context=context)
  m['entries'].append(entry);allrows.append(entry)
# Phase 1 outputs before presentation rendering.
with (R/'Topic_Inventory.csv').open('w',newline='') as f:
 w=csv.writer(f);w.writerow(['Topic ID','Module','Topic','Importance','Prerequisite','Example class','Related project','Target','Gap versus prior workshop','Validation'])
 for m in mods:
  for e in m['entries']:w.writerow([e['id'],m['name'],e['title'],m['importance'],'Earlier modules; C fundamentals',e['example_class'],m['project'],'See project README / upstream LAB.md','Expanded' if m['expanded'] else 'Retained and deepened','Topic snippet: illustrative; project execution tracked separately'])
index=['# TechDhaba Zephyr Masterclass: full topic inventory','', '24 modules / 235 requirement entries. Zephyr v4.2.0. Presenter: Prashant Soni.','', 'A = complete standalone application; B = extension fragment; C = hardware-dependent application; D = conceptual or upstream integration lab. A complete source tree is not proof of a successful target build.','', '| Module | Importance | Related project | Change |','|---|---|---|---|']
for m in mods:index.append(f'| {m["id"]:02d}. {m["name"]} | {m["importance"]} | {m["project"]} | {"Expanded scope" if m["expanded"] else "Retained and deepened"} |')
for m in mods:
 index+=['',f'## {m["id"]:02d}. {m["name"]}']+[f'- {e["id"]}: {e["title"]}' for e in m['entries']]
(R/'Topic_Inventory.md').write_text('\n'.join(index)+'\n')
(R/'masterclass_content.json').write_text(json.dumps(mods,indent=2))
# Full explanations/snippets in a searchable editable handbook; full files remain separate.
hand=['# TechDhaba Zephyr RTOS Masterclass','', 'Prashant Soni | Zephyr v4.2.0 | 22 November 2026','', 'Read Topic_Inventory.md first. The topic snippets below are B/D fragments, not 235 standalone applications. Use the related complete project or upstream integration lab for headers, declarations, configuration, wiring and build steps. Configuration/shell/devicetree examples are used where C would misrepresent the topic.','']
for m in mods:
 hand += [f'# Module {m["id"]}: {m["name"]}', '', m['overview'],'', '**Prerequisite:** C fundamentals and earlier modules. **Importance:** '+m['importance'], '', '**Execution/ownership:** '+m['context'],'', '**Complete implementation:** projects/'+m['project']+'/README.md. See upstream_labs/ for target-specific extensions.','', '**Reference:** '+m['reference'],'']
 for e in m['entries']:
  hand += [f'## {e["id"]} {e["title"]}','',e['explanation'],'',f'**Example class {e["example_class"]}:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.','', '```',e['code'],'```','', '**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.','', '**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.','']
 hand+=['## Common mistakes and debugging','',m['context']+' Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.','', '**Interview:** '+m['question'],'','**Answer:** '+m['answer'],'']
(R/'Detailed_Handbook.md').write_text('\n'.join(hand))
# Source API check: collect identifiers actually present in the pinned headers.
headers='\n'.join(p.read_text(errors='replace') for p in (Z/'include/zephyr').rglob('*.h'))
missing=[]
for e in allrows:
 for sym in re.findall(r'\b((?:k_|gpio_|uart_|adc_|spi_|i2c_|pwm_|wdt_|rtc_|counter_|sensor_|zbus_|bt_|settings_|pm_device_|zsock_|mqtt_|http_client_|tls_credential_|flash_|nvs_|fs_|ring_buf_|sys_cache_)[A-Za-z0-9_]+)\s*\(',e['code']):
  if sym not in headers:missing.append((e['id'],sym))
(R/'validation').mkdir(exist_ok=True);(R/'validation/api_identifier_check.json').write_text(json.dumps({'reference_commit':'413b789deb391d3a37d06b463288a5fe765ee57e','unresolved_identifiers':missing,'meaning':'Identifier presence only; not signature, runtime, or compilation proof.'},indent=2))
print('Inventory entries',len(allrows),'upstream labs',len(valid),'unresolved symbols',missing)
