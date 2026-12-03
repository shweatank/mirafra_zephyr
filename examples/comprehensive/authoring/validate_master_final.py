from pathlib import Path
import json,re,csv,fitz,shutil
from PIL import Image,ImageOps,ImageDraw
R=Path('/workspace/scratch/464b911bdd1c/output/zephyr_masterclass');O=R.parent
results=json.loads((R/'validation/native_results.json').read_text())
need={
'01_boot':['heartbeat 4'],'03_threads':['worker 7','main 3'],'04_mutex':['counter=2000'],'05_msgq':['drop seq=','seq=9'],
'06_zbus':['listener: 25400','publish rc=0'],'07_workqueue':['work executed in thread context'],
'12_ztest':['pass = 3, fail = 0','PROJECT EXECUTION SUCCESSFUL'],'13_debug':['ASSERTION FAIL','intentional lab failure','Halting system'],
'14_edge_pipeline':['energy=4 rule=QUIET','energy=400 rule=ACTIVE'],'15_ai_review':['value=4660','short rc=-22'],
'17_events':['flags=1 count=1'],'18_fifo':['item=10','item=11','item=12'],'19_ringbuf':['written=8 read=8 match=1'],
'20_memory':['alloc=0,0 exhausted=-12','heap_ok=1'],'21_dynamic_threads':['result=42'],'22_periodic':['release=4'],
'23_condvar':['predicate ready'],'24_virtual_driver':['virtual counter=7'],'29_pipe':['write=4 read=4 match=1'],
'30_sensor_capstone':['state seq=2 valid=1 alarm=1','state seq=3 valid=0 alarm=0'],'31_poll':['take after poll=0'],'32_spinlock':['snapshot=1']}
for x in results:
 assert x['configure']==0 and x['build']==0,x
 assert x['run']==(1 if x['project']=='13_debug' else 0),x
 for s in need[x['project']]:assert s in x['console'],(x['project'],s)
 x['expected_behavior_check']='PASS'
(R/'validation/native_results.json').write_text(json.dumps(results,indent=2))
# Validate all inventory entries have explanation, example and page mapping.
mods=json.loads((R/'masterclass_content.json').read_text());entries=[e for m in mods for e in m['entries']]
audit=list(csv.DictReader((R/'Coverage_Audit.csv').open()))
assert len(entries)==len(audit)==235
assert len({e['id'] for e in entries})==235
assert all(e['code'].strip() and e['explanation'].strip() for e in entries)
apps=list((R/'projects').glob('*/src/main.c'));assert len(apps)==31
assert len(list((R/'upstream_labs').glob('*/LAB.md')))==30
for p in apps:
 for file in ['prj.conf','CMakeLists.txt','README.md']:assert (p.parent.parent/file).exists()
# Each generated PDF text span must stay on the page. Render ALL slides to review contact sheets.
reports=[]
for filename in ['TechDhaba_Zephyr_Comprehensive_Masterclass.pdf','TechDhaba_Zephyr_Topic_Inventory.pdf']:
 doc=fitz.open(str(O/filename));bad=[]
 for i,pg in enumerate(doc):
  for b in pg.get_text('dict')['blocks']:
   if b['type']!=0:continue
   for line in b['lines']:
    for sp in line['spans']:
     x0,y0,x1,y1=sp['bbox']
     if x0<0 or y0<0 or x1>pg.rect.width+1 or y1>pg.rect.height+1:bad.append((i+1,sp['text']))
 assert not bad,(filename,bad)
 reports.append({'file':filename,'pages':len(doc),'text_outside_page':bad})
 if 'Comprehensive' in filename:
  thumbs=[]
  for pg in doc:
   pix=pg.get_pixmap(matrix=fitz.Matrix(.25,.25));im=Image.frombytes('RGB',[pix.width,pix.height],pix.samples);thumbs.append(ImageOps.expand(im,border=3,fill='#bbbbbb'))
  for part in range((len(thumbs)+47)//48):
   group=thumbs[part*48:(part+1)*48];tw,th=group[0].size;sheet=Image.new('RGB',(tw*4,th*((len(group)+3)//4)),'#999999')
   for i,im in enumerate(group):sheet.paste(im,((i%4)*tw,(i//4)*th))
   sheet.save(O/f'master_review_{part+1}.jpg')
# Native reproduction commands and outcomes, no hardware overclaim.
summary={'zephyr_tag':'v4.2.0','commit':'413b789deb391d3a37d06b463288a5fe765ee57e','native_platform':'native_sim/native/64','portable_projects_built':22,'expected_normal_behavior':21,'expected_assertion_behavior':1,'ztest_alarm_cases_passed':3,'inventory_entries':235,'application_source_projects':31,'upstream_labs':30,'module_extension':1,'guided_rust_lab':1,'capstone_specifications':8,'pdf_checks':reports,'untested':['QEMU execution','physical boards','BLE/Wi-Fi radios','DMA on hardware','analog peripherals','NVS/settings flash persistence','MCUboot signed update/rollback','power/current measurement','Rust toolchain','external module consumer build','combined hardware capstones']}
(R/'validation/FINAL_REPORT.json').write_text(json.dumps(summary,indent=2))
(R/'validation/README.md').write_text('''# What was actually validated
Zephyr tag v4.2.0 resolves to 413b789deb391d3a37d06b463288a5fe765ee57e.
22 projects configured and compiled using host GCC and native_sim/native/64. 21 produced expected normal outputs; the deliberate debug assertion produced its expected fatal exit. All three alarm ztest cases passed. Native build/console logs and output checks are included.
No QEMU run or physical hardware, radio, flash, signed update, power, Rust or final combined hardware capstone was executed. The other 9 C projects have source/package checks, not build/run certification. Upstream lab paths and API identifiers were verified in the pinned source; their target builds were not performed.
Coverage_Audit.csv maps all 235 entries to explanation, illustrative example, related implementation and presentation slide. Coverage of written material is not runtime test coverage.
''')
# Remove inherited per-project false implication that no compilation occurred at all.
for p in (R/'projects').glob('*/README.md'):
 if (p.parent.name) in {x['project'] for x in results} and '## Native validation in this expanded edition' not in p.read_text():
  p.write_text(p.read_text()+'\n## Native validation in this expanded edition\nThis project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/'+p.parent.name+'_console.txt for actual output. This does not certify its QEMU or physical-board behavior.\n')
# Make reproduction scripts available, without bundling scratch paths as installation requirements.
(R/'authoring').mkdir(exist_ok=True)
for file in ['master_notes.py','master_meta.py','assemble_master.py','render_master.py','finish_pack.py','validate_native.py','validate_master_final.py']:
 shutil.copy('/tmp/'+file,R/'authoring'/file)
(R/'authoring/README.md').write_text('Authoring scripts contain the exact source data and rendering/validation logic used for these artifacts. They refer to this authoring environment through constants at the top; update R/Z/output paths before reusing. Running the authoring scripts can overwrite generated content. For training, use the projects and SETUP.md, not these internal generation scripts.\n')
print(json.dumps(summary,indent=2))
