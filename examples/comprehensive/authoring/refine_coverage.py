from pathlib import Path
import json,re,csv
R=Path('/workspace/scratch/464b911bdd1c/output/zephyr_masterclass')
mods=json.loads((R/'masterclass_content.json').read_text())
# Exact entry mappings improve navigation beyond one broad module project.
MAP={
'06.01':'03_threads','06.02':'21_dynamic_threads','06.03':'21_dynamic_threads','06.04':'03_threads','06.05':'03_threads','06.06':'03_threads','06.07':'21_dynamic_threads','06.08':'03_threads','06.09':'03_threads','06.10':'32_spinlock',
'07.01':'04_mutex','07.02':'04_mutex','07.03':'04_mutex','07.04':'17_events','07.05':'23_condvar','07.06':'17_events','07.07':'32_spinlock','07.08':'04_mutex','07.09':'31_poll','07.10':'17_events',
'08.01':'05_msgq','08.02':'18_fifo','08.03':'29_pipe','08.04':'19_ringbuf','08.05':'18_fifo','08.06':'05_msgq','08.07':'05_msgq','08.08':'05_msgq','08.09':'32_spinlock','08.10':'07_workqueue',
'09.01':'22_periodic','09.02':'22_periodic','09.03':'07_workqueue','09.04':'07_workqueue','09.05':'25_button','09.06':'07_workqueue','09.07':'25_button','09.08':'22_periodic','09.09':'22_periodic',
'11.01':'20_memory','11.02':'20_memory','11.03':'20_memory','11.04':'20_memory','11.05':'21_dynamic_threads','11.06':'15_ai_review','11.09':'13_debug','11.10':'32_spinlock',
'13.01':'02_gpio_dts','13.02':'25_button','13.03':'26_uart_poll','13.04':'08_i2c',
'14.08':'30_sensor_capstone','14.09':'30_sensor_capstone',
'17.01':'10_nvs','17.02':'10_nvs','17.03':'10_nvs','17.04':'10_nvs','17.05':'27_settings','17.08':'27_settings','17.09':'27_settings','17.10':'27_settings',
'23.01':'32_spinlock','23.04':'16_rust','23.05':'14_edge_pipeline','23.06':'15_ai_review','24.01':'30_sensor_capstone','24.02':'09_ble','24.04':'11_mcuboot','24.05':'28_power_baseline','24.06':'24_virtual_driver'}
UP={
'10.06':'dma','10.07':'dma','10.08':'dma','10.09':'dma','10.10':'dma',
'11.07':'userspace','11.08':'userspace','11.10':'shared_memory',
'13.03':'uart_async','13.05':'spi','13.06':'adc','13.07':'pwm','13.08':'counter','13.09':'watchdog','13.10':'rtc','13.11':'sensor','13.12':'i2s','13.13':'can','13.14':'usb',
'14.02':'zbus_message','14.05':'zbus_message','15.02':'bluetooth_central','15.09':'bluetooth_security','15.12':'bluetooth_central',
'16.01':'wifi','16.02':'http_tls','16.03':'http_tls','16.04':'wifi','16.05':'mqtt','16.06':'http_tls','16.07':'mqtt','16.08':'http_tls','16.09':'wifi','16.10':'wifi',
'17.06':'littlefs','17.07':'littlefs','18.09':'smp_update','18.10':'smp_update','18.12':'smp_update',
'19.01':'device_pm','19.02':'device_pm','19.03':'device_pm','19.04':'device_pm','19.05':'device_pm','19.06':'device_pm',
'23.02':'ipc','23.03':'tfm','24.03':'bluetooth_central','24.07':'mqtt'}
for m in mods:
 for e in m['entries']:
  e['project']=MAP.get(e['id'],e['project']);e['integration_lab']=UP.get(e['id'],'')
(R/'masterclass_content.json').write_text(json.dumps(mods,indent=2))
p=R/'Detailed_Handbook.md';s=p.read_text()
for m in mods:
 for e in m['entries']:
  heading=f'## {e["id"]} {e["title"]}\n'
  links='\n**Implementation:** [project '+e['project']+'](projects/'+e['project']+'/README.md).'
  if e['integration_lab']:links+=' **Target-specific extension:** [upstream '+e['integration_lab']+'](upstream_labs/'+e['integration_lab']+'/LAB.md).'
  s=s.replace(heading,heading+links+'\n')
p.write_text(s)
# Preserve exact inventory columns, replace related project with specific navigation.
p=R/'Topic_Inventory.csv';rows=list(csv.DictReader(p.open()));es={e['id']:e for m in mods for e in m['entries']}
for row in rows:
 e=es[row['Topic ID']];row['Related project']=e['project']+(' + upstream '+e['integration_lab'] if e['integration_lab'] else '')
with p.open('w',newline='') as f:
 w=csv.DictWriter(f,fieldnames=rows[0].keys());w.writeheader();w.writerows(rows)
