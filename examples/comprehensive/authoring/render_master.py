from pathlib import Path
import json,html,textwrap,math,csv
from reportlab.pdfgen import canvas
from reportlab.lib.colors import HexColor
from reportlab.platypus import Paragraph,SimpleDocTemplate,Preformatted,Spacer,PageBreak,Table,TableStyle,KeepTogether
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.enums import TA_LEFT
R=Path('/workspace/scratch/464b911bdd1c/output/zephyr_masterclass');O=R.parent
mods=json.loads((R/'masterclass_content.json').read_text());results=json.loads((R/'validation/native_results.json').read_text());rs={x['project']:x for x in results}
W,H=1280,720; C=canvas.Canvas(str(O/'TechDhaba_Zephyr_Comprehensive_Masterclass.pdf'),pagesize=(W,H))
NAVY=HexColor('#10243b');INK=HexColor('#193047');CYAN=HexColor('#007f98');LIGHT=HexColor('#edf4f7');GRAY=HexColor('#506579');AMBER=HexColor('#ac6500');WHITE=HexColor('#ffffff')
page=0;bounds=[];coverage=[]
def p(txt,x,y,w,size=22,color=INK,bold=False):
 st=ParagraphStyle('p',fontName='Helvetica-Bold' if bold else 'Helvetica',fontSize=size,leading=size*1.32,textColor=color)
 ob=Paragraph(html.escape(txt),st);ww,hh=ob.wrap(w,660);ob.drawOn(C,x,y-hh)
 if y-hh<40:bounds.append((page,txt[:50],y-hh))
 return y-hh

def start(title,kicker='ZEPHYR RTOS MASTERCLASS'):
 global page
 page+=1;C.setFillColor(WHITE);C.rect(0,0,W,H,fill=1,stroke=0)
 C.setFillColor(CYAN);C.rect(46,650,58,5,fill=1,stroke=0)
 p(kicker,46,687,1180,12,CYAN,True)
 # Long topic titles need a smaller heading rather than clipping.
 p(title,46,627,1180,30 if len(title)<85 else 26,NAVY,True)
 C.setStrokeColor(HexColor('#d5e0e7'));C.line(46,43,1234,43)
 C.setFont('Helvetica',10);C.setFillColor(GRAY);C.drawString(46,24,'TechDhaba | Prashant Soni | Zephyr v4.2.0 | 22 November 2026');C.drawRightString(1234,24,str(page))
def end():C.showPage()
def bullet(items,y=538,size=24):
 for txt in items:
  C.setFillColor(CYAN);C.circle(52,y-12,3,fill=1,stroke=0);y=p(txt,69,y,1150,size)-24
 return y

def code(lines,x=680,y=530,w=550,h=300):
 C.setFillColor(NAVY);C.roundRect(x,y-h,w,h,8,fill=1,stroke=0)
 raw=lines.splitlines();wrapped=[]
 for line in raw:
  wrapped+=textwrap.wrap(line,max(30,int((w-36)/9.6)),break_long_words=True,break_on_hyphens=False,replace_whitespace=False,drop_whitespace=False) or ['']
 size=min(16, (h-40)/(max(len(wrapped),1)*1.3));size=max(9,size)
 yy=y-30
 for line in wrapped:
  C.setFillColor(WHITE);C.setFont('Courier',size);C.drawString(x+18,yy,line);yy-=size*1.3
 if yy<y-h+8:bounds.append((page,'code overflow',yy-(y-h)))

def diagram(mid,y=240):
 labels={1:['Application policy','Services / drivers','Kernel / hardware'],2:['Manifest + SDK','Configure / build','ELF + runner'],3:['CMake + Kconfig + DTS','Generated inputs','Compile / link'],4:['Board + overlay','Binding validation','Generated DT macros'],5:['Reset startup','Init levels','Main thread'],6:['Ready queue','Priority selection','Running / blocked'],7:['Shared predicate','Ownership / signaling','Waiting thread'],8:['Producer owner','Bounded transport','Consumer owner'],9:['Clock / deadline','Timer or delayed work','Thread execution'],10:['Peripheral IRQ / DMA','Completion signal','Worker + buffer owner'],11:['Allocation capacity','Lifetime / alignment','Access protection'],12:['DTS binding','Driver instance','Application API'],13:['Physical signal','Peripheral driver','Checked data'],14:['Publisher','Typed channel','Observers'],15:['Discovery','Connection + security','GATT / subscription'],16:['Link + address','Socket + TLS','Application protocol'],17:['Partition geometry','Storage backend','Validated config'],18:['Transport + staging','Verify + test boot','Health + confirm'],19:['Wake source','Active work','Idle / supported sleep'],20:['Stimulus','Matched ELF + trace','Root-cause evidence'],21:['Requirement','Boundary / fault test','Actual result'],22:['SoC support','Board wiring','Reusable module'],23:['Boundary contract','Pinned integration','Measured evidence'],24:['Validated components','Explicit state machine','Failure experiments']}[mid]
 gap=40;bw=(1188-2*gap)/3
 for i,t in enumerate(labels):
  x=46+i*(bw+gap);C.setFillColor(LIGHT);C.setStrokeColor(CYAN);C.roundRect(x,y,bw,80,6,fill=1,stroke=1);p(t,x+16,y+59,bw-32,20,NAVY,True)
  if i<2:
   C.setStrokeColor(CYAN);C.line(x+bw+5,y+40,x+bw+gap-6,y+40);C.line(x+bw+gap-13,y+45,x+bw+gap-6,y+40);C.line(x+bw+gap-13,y+35,x+bw+gap-6,y+40)

def special(mid):
 # Additional precise visual relationships, kept separate from conceptual chapter flows.
 if mid==6:
  start('Scheduling example: blocking permits lower-priority progress','VISUAL WALKTHROUGH | NOT A MEASURED TRACE')
  p('Priority 3 is higher than priority 5. This illustrative uniprocessor timeline shows readiness, not guaranteed elapsed times.',46,540,1180,23)
  for row,(label,spans) in enumerate([('High (3)',[(0,2),(5,7)]),('Low (5)',[(2,5),(7,9)])]):
   yy=350-row*100;p(label,46,yy+15,150,22)
   for a,b in spans:C.setFillColor(CYAN if row==0 else HexColor('#cc8a36'));C.rect(240+a*90,yy-18,(b-a)*90,43,fill=1,stroke=0)
  p('High blocks on an event here',420,415,490,19,GRAY);p('A CPU-bound ready High thread would prevent Low from progressing.',46,150,1180,24);end()
 if mid==8:
  start('Copy queues and pointer queues have different lifetimes','OWNERSHIP WALKTHROUGH')
  bullet(['Message queue: put copies a record; the sender may then reuse its source record.','FIFO: put queues a pointer; the object stays alive and unmodified until the receiver owns it.','DMA: transfer completion or confirmed cancellation determines when the buffer can be reused.'],size=24)
  diagram(8,120);end()
 if mid==18:
  start('Flash layout: reserve boot, slots and storage explicitly','ILLUSTRATIVE MAP | NO ADDRESSES IMPLIED')
  labels=['MCUboot','Primary slot','Secondary slot','Storage']
  widths=[180,350,350,250];xx=46
  for i,(label,width) in enumerate(zip(labels,widths)):
   C.setFillColor([NAVY,CYAN,HexColor('#4c9a83'),HexColor('#c69242')][i]);C.rect(xx,360,width,100,fill=1,stroke=0);p(label,xx+15,425,width-30,21,WHITE,True);xx+=width+12
  bullet(['This is a teaching layout; offsets/sizes come from the selected board and upgrade strategy.','Image metadata/trailers and erase alignment must fit the actual layout.','Separate configuration storage from executable image areas.'],y=285,size=22);end()
start('Zephyr RTOS: complete engineering masterclass','TECHDHABA | PRASHANT SONI')
p('24 modules. 235 topic entries. Code, configuration, projects and integration labs.',46,520,1160,35,NAVY,True)
p('From first build to drivers, connectivity, secure updates and system-level debugging.',46,390,1120,27,CYAN)
p('31 C applications + 30 upstream integration labs + guided Rust and capstones.',46,265,1160,24)
p('Native-simulator evidence is included. Physical hardware results are not claimed.',46,150,1160,21,GRAY);end()
start('Read the topic inventory before starting projects')
bullet(['Topic_Inventory.csv / .md lists every requirement and its related implementation.','Detailed_Handbook.md contains an explanation and example for each entry.','Topic snippets are B/D fragments. Complete applications and hardware examples live in projects/.','Upstream samples retain their target assumptions; integration capstones are explicitly marked.'],size=23);end()
start('Validation: what was actually executed')
bullet(['All 22 selected portable C projects compiled against the pinned v4.2.0 source on native_sim/native/64.','21 produced their expected normal behavior; the debug lab deliberately triggered its expected assertion/fatal path.','The ztest alarm suite passed all three threshold cases. Raw configure/build/console logs are included.','QEMU and physical board/radio/DMA/flash/power/Rust execution were not performed.'],size=23);end()
start('Learning map: foundation to integrated systems')
bullet(['01-05: architecture, workspace, build, devicetree and initialization.','06-12: scheduling, synchronization, data flow, timing, DMA, memory and drivers.','13-19: peripherals, zbus, BLE, networking, storage, updates and power.','20-24: debugging, testing, board/module work, advanced integration and capstones.'],size=25);end()
for m in mods:
 m['section_start']=page+1
 start(f'{m["id"]:02d} | {m["name"]}',m['importance'].upper()+' | MODULE OVERVIEW')
 p(m['overview'],46,530,1180,26)
 p('Execution and ownership: '+m['context'],46,405,1180,21,GRAY)
 diagram(m['id'],190)
 p('Related implementation: projects/'+m['project']+' | detailed topic IDs follow.',46,120,1180,18,CYAN)
 end();special(m['id'])
 for e in m['entries']:
  start(e['id']+' | '+e['title'],f'MODULE {m["id"]:02d} | '+m['importance'].upper())
  p(e['explanation'],46,520,580,25)
  p('Use and context',46,330,580,15,CYAN,True)
  p(m['context'],46,295,580,20,GRAY)
  code(e['code'],y=525,h=270)
  p('Example '+e['example_class']+': fragment / conceptual input; surrounding declarations and target configuration are required.',680,230,550,16,GRAY)
  p('Try it: '+('Use the mapped integration lab and record its actual prerequisites and failure behavior.' if e['example_class']=='D' else 'Change one input or failure condition in the related project; record the return value and resulting state.'),46,155,1180,19)
  p('Project: '+e['project']+(' | Upstream: '+e.get('integration_lab','') if e.get('integration_lab') else '')+' | Handbook: '+e['id'],46,85,1180,13,CYAN)
  coverage.append(dict(topic_id=e['id'],module=m['id'],topic=e['title'],slide=page,explanation='Detailed_Handbook.md: '+e['id'],example=e['example_class'],project='projects/'+e['project'],status='Example fragment; project execution tracked separately'))
  end()
 # Answers belong beside concepts, not hidden in the appendix.
 start('Check your understanding',f'MODULE {m["id"]:02d} | INTERVIEW AND DESIGN REVIEW')
 p(m['question'],46,530,1180,30,NAVY,True);p(m['answer'],46,405,1180,25)
 p('Primary reference (pinned source)',46,210,1180,15,CYAN,True);p(m['reference'],46,168,1180,14,GRAY)
 p('Exercise: explain a failure using actual configuration, execution context and ownership evidence.',46,105,1180,19);end()
# Project walkthroughs include actual source excerpt, classification and tests.
for path in sorted((R/'projects').iterdir()):
 if not (path/'src/main.c').exists():continue
 slug=path.name;readme=(path/'README.md').read_text();name=readme.splitlines()[0].lstrip('# ')
 start(name,'APPLICATION WALKTHROUGH | '+slug)
 result=rs.get(slug)
 if result:
  state='Expected assertion/fatal path observed' if slug=='13_debug' else 'Native build and execution succeeded'
  p(state,46,530,1180,25,CYAN,True)
 else:p('Hardware-dependent source application; target execution not performed.',46,530,1180,24,AMBER)
 conf=(path/'prj.conf').read_text();code(conf,x=46,y=440,w=525,h=245)
 src=(path/'src/main.c').read_text().splitlines()
 # Select core main-body excerpt instead of mostly includes.
 at=next((i for i,l in enumerate(src) if l.startswith('int main(')),0)
 excerpt='\n'.join(src[at:at+10]);code(excerpt,x=615,y=440,w=620,h=245)
 p('Full files: '+str(path.relative_to(R))+' | README, CMakeLists.txt, prj.conf and complete commented source.',46,145,1180,18)
 if result:
  output=re_strip=result.get('console','');import re
  output=re.sub(r'\x1b\[[0-9;]*m','',output)
  lines=[s for s in output.splitlines() if s and not s.startswith('***')][:2]
  p('Actual console: '+' / '.join(lines),46,96,1180,15,GRAY)
 else:p('Use the stated target and upstream hardware guide; inspect partitions/pins before flashing.',46,96,1180,17,GRAY)
 end()
start('Capstones: integrate in verified stages')
bullet(['1. Queue/zbus sensor node; 2. BLE configuration with persistence.','3. Two-board command/ACK; 4. signed update, confirmation and rollback.','5. Measured low-power node; 6. custom driver plus dedicated tests.','7. MQTT recovery; 8. integrated node with health/watchdog/diagnostics.'],size=25)
p('See capstones/*/SPEC.md. These are integration specifications; only the synthetic sensor-bus baseline is supplied as a combined runnable application.',46,155,1180,20,AMBER);end()
start('Corrections verified against Zephyr v4.2.0')
bullet(['CONFIG_DEBUG_INFO is undefined here. The corrected debug lab uses CONFIG_DEBUG and CONFIG_DEBUG_OPTIMIZATIONS.','CONFIG_PIPES=y selects the deprecated implementation. The new pipe API lab disables it and uses k_pipe_write/k_pipe_read.','Rust is an optional pinned module: enable zephyr-lang-rust with west and follow its supported platforms.','FRDM-RW612 wireless examples need the pinned HAL blobs and board-specific configuration.'],size=23);end()
start('Next: prove behavior on the actual board')
bullet(['Keep the frozen manifest, .config, generated DTS, ELF and real logs for every experiment.','Use BOARD_ADAPTATION.md before changing STM32F407 or FRDM-RW612 targets.','Treat physical timing, power, radio, analog and flash-update claims as separate measurements.','Use the full coverage audit to locate each topic and continue with a concrete failure-injection exercise.'],size=24);end()
C.save()
# Exact mapping exported after final pagination.
with (R/'Coverage_Audit.csv').open('w',newline='') as f:
 writer=csv.DictWriter(f,fieldnames=coverage[0].keys());writer.writeheader();writer.writerows(coverage)
(R/'slide_manifest.json').write_text(json.dumps({'slide_count':page,'bounds_flags':bounds,'modules':[{'id':m['id'],'start_slide':m['section_start'],'name':m['name']} for m in mods]},indent=2))
# Short printable inventory PDF: landscape table and per-module lists precede the examples.
styles={
 'title':ParagraphStyle('title',fontName='Helvetica-Bold',fontSize=23,leading=29,textColor=NAVY,spaceAfter=16),
 'h':ParagraphStyle('h',fontName='Helvetica-Bold',fontSize=15,leading=20,textColor=CYAN,spaceBefore=14,spaceAfter=8),
 'b':ParagraphStyle('b',fontName='Helvetica',fontSize=10.5,leading=15,spaceAfter=6),
}
story=[Paragraph('TechDhaba Zephyr: topic inventory',styles['title']),Paragraph('24 modules / 235 entries | Prashant Soni | Baseline v4.2.0',styles['b']),Paragraph('List first, then learn and implement. The companion presentation supplies one topic example per entry. The ZIP includes complete sources, upstream integration labs and detailed coverage mapping.',styles['b'])]
for m in mods:
 story.append(Paragraph(f'{m["id"]:02d}. {html.escape(m["name"])} - {m["importance"]}',styles['h']))
 story.append(Paragraph('Implementation: '+m['project']+' | '+('Expanded scope' if m['expanded'] else 'Retained and deepened'),styles['b']))
 for e in m['entries']:story.append(Paragraph('<b>'+e['id']+'</b> '+html.escape(e['title']),styles['b']))
def foot(c,doc):c.setFont('Helvetica',9);c.setFillColor(GRAY);c.drawString(42,25,'TechDhaba | Zephyr v4.2.0');c.drawRightString(553,25,str(doc.page))
SimpleDocTemplate(str(O/'TechDhaba_Zephyr_Topic_Inventory.pdf'),pagesize=(595,842),leftMargin=42,rightMargin=42,topMargin=42,bottomMargin=45).build(story,onFirstPage=foot,onLaterPages=foot)
print(json.dumps({'slides':page,'topics':len(coverage),'bounds_flags':bounds,'pdf':str(O/'TechDhaba_Zephyr_Comprehensive_Masterclass.pdf')}))
