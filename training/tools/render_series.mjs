// Editable technical-training slides. Run from a private build folder containing
// a node_modules symlink to the documented @oai/artifact-tool runtime.
import fs from 'node:fs/promises';
import path from 'node:path';
import {pathToFileURL} from 'node:url';
import {Presentation, PresentationFile} from '@oai/artifact-tool';

const TRAIN=process.env.TD_TRAINING_DIR;
const WORK=process.env.TD_AUTHORING_DIR;
const SKILL=process.env.PRESENTATION_SKILL_DIR;
if (![TRAIN,WORK,SKILL].every(v=>v&&path.isAbsolute(v))) throw new Error('Set absolute TD_TRAINING_DIR, TD_AUTHORING_DIR and PRESENTATION_SKILL_DIR');
const {makeSpeakerNotesParagraphs,finalizePresentation,resolvePresentationFont}=await import(pathToFileURL(path.join(SKILL,'container_tools/artifact_tool_utils.mjs')));
const FONT=resolvePresentationFont();
const C={navy:'#102A43',ink:'#16324F',muted:'#486581',teal:'#087E8B',orange:'#C75016',paper:'#FFFFFF',pale:'#F0F5F8',line:'#CBD5DF',blue:'#2455A4'};
const topics=JSON.parse(await fs.readFile(path.join(TRAIN,'curriculum.json'),'utf8'));
const selection=process.argv[2] ? topics.filter(t=>t.id===Number(process.argv[2])) : topics.filter(t=>t.id>=Number(process.env.TD_START_AT||1));

const heads={
 'overview':['Application and kernel','Hardware drivers','The project files','One linked firmware'],
 'setup-west':['An isolated Python environment','Pin the workspace revision','Build for an exact target','Flash and observe'],
 'build-generated':['Configuration comes first','Compile and link','Read generated evidence','ELF, map, HEX and BIN'],
 'boot-init':['From reset to startup','Early initialization limits','Initialization levels and priorities','Init priority and thread priority'],
 'cmake-scopes':['PRIVATE: this target','PUBLIC: target and consumers','INTERFACE: consumers','Public headers and private sources'],
 'kconfig':['Define an option','Request and resolve a value','Dependencies and selection','Configuration fragments'],
 'devicetree':['Node labels and aliases','The chosen role','Overlays and bindings','Nodes and device objects'],
 'device-model':['Constant configuration and live data','The API function table','Register each device instance','Check initialization success'],
 'threads':['Ready, running and blocked','Static and dynamic threads','Stack and object lifetime','Join before reusing storage'],
 'scheduling':['The priority number scale','Cooperative execution','Yield and sleep','Time slicing and starvation'],
 'timing':['Uptime and cycle counters','Relative and absolute deadlines','Timer callback context','Due time and completion time'],
 'interrupts':['Identify callback context','ISR operation limits','Static and dynamic registration','Direct and zero-latency ISRs'],
 'workqueues':['A worker thread executes jobs','One work item can coalesce requests','Schedule and reschedule','Lifetime and synchronized shutdown'],
 'mutexes':['Shared updates need synchronization','The mutex owner','Priority inheritance','Lock order prevents cycles'],
 'semaphores':['A binary token','A bounded count','Signaling without ownership','ISR-safe notification'],
 'message-queues':['Copy one fixed-size record','A copied pointer still needs storage','Bound capacity and waiting','Sequences expose missing data'],
 'fifo-lifo':['The reserved linkage word','Transfer ownership','Return blocks to a pool','One intrusive queue per item'],
 'events-polling':['Bits describe conditions','Wait for any or all','Readiness comes before consumption','Readiness can change'],
 'memory':['Capacity and allocation failure','The final user releases storage','Measure stack usage','MPU and access protection'],
 'atomics-ringbuffers':['Handle partial transfers','Parse across chunk boundaries','Producer and consumer roles','Atomics and hardware coherence'],
 'gpio':['Read the GPIO specification','Configure polarity and direction','Keep the callback short','Debounce in a worker'],
 'uart-poll-irq':['Agree on serial settings','Polling input and output','Service the interrupt FIFO','Give the peripheral one owner'],
 'uart-async-dma':['Keep TX storage alive','Receive offsets and lengths','Request and release RX buffers','DMA memory requirements'],
 'i2c':['Choose the 7-bit address','Check voltage and pull-ups','Read and decode registers','Bound retries and mark failures'],
 'spi':['Choose the clock mode','Generate clocks to receive data','Chip-select transaction boundaries','The STM32 loopback wiring'],
 'pwm':['Period, pulse and duty cycle','Frequency and resolution','Select a timer channel','One owner for the PWM pin'],
 'adc':['Configure channel and sequence','Counts need a voltage scale','The PA1 input connection','Noise and measurement accuracy'],
 'custom-gpio':['The standard GPIO API path','Per-instance configuration and state','MODER, IDR and BSRR','Select the custom implementation'],
 'custom-uart':['Pins and peripheral clock','Calculate the baud divisor','Status, errors and receive data','Private API and ownership'],
 'logging':['Choose module and severity','Direct and deferred output','Record useful bounded evidence','Measure with the real log mode'],
 'zbus':['Channels and observer registration','Synchronous listener context','Subscriber channel references','Subscribers that retain copies'],
 'storage':['Flash geometry and ownership','NVS records in a partition','Named settings and backend','Save changes and test recovery'],
 'ble':['Discovery and connection','Services and characteristics','Subscription and security','The FRDM-RW612 radio setup'],
 'networking':['Address and port','UDP datagram boundaries','TCP streams and framing','Loopback before real networking'],
 'modules':['The module metadata file','Discover the module','Expose a reusable API','Freeze dependency revisions'],
 'mcuboot':['Authentication and transport','Image slots and update mode','Health before confirmation','Test recovery deliberately'],
 'testing':['Write independent expectations','Separate policy from hardware','Declare scenarios and suites','Build evidence and run evidence'],
 'debugging':['Keep the matching symbols','Stop at the first wrong state','Read the fault registers','Control the fault trigger'],
 'power-production':['Create an idle opportunity','Balance runtime PM operations','Verify the real wake path','Bound recovery and measure margins'],
 'capstone':['Own acquisition and policy','Queue records and publish state','Persist configuration changes','Inject faults and verify evidence']
};
const codePaths={
 'cmake-scopes':['CMakeLists.txt','CMakeLists.txt'],
 'kconfig':['Kconfig','src/main.c'],
 'devicetree':['app.overlay','src/td_counter.c'],
 'device-model':['src/td_counter.c','src/demo_driver.c'],
 'custom-gpio':['module/drivers/td_gpio_hw.c','module/drivers/gpio_td_stm32f407.c'],
 'custom-uart':['module/drivers/td_uart_hw.c','module/drivers/td_uart_stm32f407.c'],
 'modules':['module/zephyr/module.yml','CMakeLists.txt']
};
const codeFocus={
 'cmake-scopes':['add_library(td_policy','add_library(td_units'],
 'kconfig':['config TD_PERIOD_MS','for (int i'],
 'devicetree':['/ {','#define TD_DEFINE'],
 'device-model':['struct td_config','#define DEMO_DEFINE'],
 'custom-gpio':['void td_gpio_hw_write','static DEVICE_API'],
 'custom-uart':['int td_uart_baud_calculate','#define TD_UART_DEFINE'],
 'modules':['name:','list(APPEND'],
 'threads':['K_THREAD_DEFINE','k_thread_create'],
 'mutexes':['k_mutex_lock','k_mutex_lock'],
 'uart-async-dma':['ret = uart_tx','case UART_RX_BUF_REQUEST'],
 'adc':['adc_sequence_init_dt','for (int i'],
 'storage':['rc=nvs_mount','rc=settings_load'],
 'zbus':['ZBUS_CHAN_DEFINE','k_msgq_get'],
 'networking':['int sent=zsock_sendto','size_t sent=0,got=0'],
 'capstone':['k_msgq_get','for (uint32_t i=0']
};
function addText(s,name,text,x,y,w,h,size=22,color=C.ink,bold=false){
 const q=s.shapes.add({name,geometry:'textbox',position:{left:x,top:y,width:w,height:h},fill:'none',line:{style:'solid',fill:'none',width:0}});
 q.text=text;q.text.style={fontSize:`${size}pt`,typeface:FONT,color,bold,autoFit:'none',wrap:'square',insets:0,verticalAlignment:'top'};
 return q;
}
function rect(s,name,x,y,w,h,fill,line='none'){
 return s.shapes.add({name,geometry:'rect',position:{left:x,top:y,width:w,height:h},fill,line:{style:'solid',fill:line,width:line==='none'?0:1}});
}
function paragraphs(s,items,x,y,w,size=23,gap=90,color=C.ink){
 items.forEach((line,i)=>addText(s,`body-${i}`,line,x,y+i*gap,w,gap-14,size,color));
}
function flowFor(t){
 const slug=t.slug;
 if(['overview','setup-west','build-generated','cmake-scopes','kconfig','devicetree','modules'].includes(slug))return ['Source inputs','Configuration','Compile + link','Firmware'];
 if(slug==='boot-init')return ['Reset entry','Early startup','Device init','main thread'];
 if(['device-model','custom-gpio','custom-uart'].includes(slug))return ['Application','Public API','Driver','Registers','Hardware'];
 if(slug==='networking')return ['Client socket','Protocol stack','Loopback','Server socket'];
 if(slug==='ble')return ['Advertise','Connect','Discover GATT','Enable CCC','Receive value'];
 if(slug==='storage')return ['Application key','Settings / NVS','Flash partition','Flash driver'];
 if(slug==='mcuboot')return ['Stage image','Verify image','Trial boot','Health check','Confirm'];
 if(slug==='testing')return ['Requirement','Test input','Execution','Assertion'];
 if(slug==='debugging')return ['Trigger','Capture state','Locate cause','Verify repair'];
 if(slug==='power-production')return ['Get device','Perform I/O','Put device','Suspend'];
 if(slug==='capstone')return ['Acquire','Queue record','Apply policy','Publish state','Observe'];
 if(['gpio','uart-poll-irq','uart-async-dma','i2c','spi','pwm','adc'].includes(slug))return ['Application','Device API','Controller','Electrical I/O'];
 return ['Event source','Handoff object','Ready worker','Process result'];
}
function diagram(s,labels){
 const n=labels.length,gap=26,w=(1136-gap*(n-1))/n,y=282;
 labels.forEach((v,i)=>{
  let fill=[C.blue,C.orange,C.teal,C.navy,C.muted][i];
  const box=rect(s,`diagram-node-${i}`,72+i*(w+gap),y,w,100,fill);
  box.text=v;box.text.style={fontSize:'18pt',typeface:FONT,color:'#FFFFFF',alignment:'center',verticalAlignment:'middle',insets:8,autoFit:'none'};
  if(i<n-1)s.shapes.add({name:`diagram-arrow-${i}`,geometry:'chevron',position:{left:72+(i+1)*w+i*gap+6,top:y+41,width:14,height:18},fill:C.muted,line:{style:'solid',fill:'none',width:0}});
 });
}
function codeExcerpt(text,hint){
 const lines=text.split('\n');
 let start=hint?lines.findIndex(l=>l.includes(hint)):-1;
 if(start<0)start=lines.findIndex(l=>/^int main\(/.test(l.trim()));
 if(start<0)start=lines.findIndex(l=>l.trim()&&!l.startsWith('#include')&&!l.startsWith('/*'));
 start=Math.max(0,start);
 let selected=lines.slice(start,start+12);
 // Wrap only at safe token boundaries outside quoted strings. The excerpt is
 // labelled, and the full file remains unchanged in its example directory.
 let out=[];
 for(const line of selected){
  if(line.length<=94){out.push(line);continue;}
  if(line.trim().startsWith('//')||line.trim().startsWith('/*')){continue;}
  let quote=false,cut=-1;
  for(let j=0;j<Math.min(90,line.length);j++){
   if(line[j]==='"'&&line[j-1]!=='\\')quote=!quote;
   if(!quote&&[',',' '].includes(line[j])&&j>35)cut=j;
  }
  if(cut>0){out.push(line.slice(0,cut+1));out.push('    '+line.slice(cut+1).trimStart());}
  else out.push(line);
 }
 return {text:out.slice(0,14).join('\n'),start:start+1};
}
async function build(t){
 const dir=path.join(TRAIN,t.folder),p=Presentation.create({slideSize:{width:1280,height:720}});
 const master=p.masters.add('TechDhaba teaching master');
 const body=p.layouts.add('TechDhaba body');body.setParentLayoutId(master.id);
 body.placeholders.add({type:'title',index:0,geometry:'textbox',position:{left:72,top:62,width:1136,height:65}});
 const cover=p.layouts.add('TechDhaba cover');cover.setParentLayoutId(master.id);
 addText(body,'Brand footer','TechDhaba',72,675,180,25,12,C.navy,true);
 addText(body,'Trainer footer','Prashant Soni',250,675,270,25,12,C.muted);
 addText(body,'Version footer','Zephyr v4.2.0',1010,675,198,25,12,C.muted);
 const script=[];
 function slide(title,subtitle,draw,notes,kind='body'){
  const s=p.slides.add();s.setLayout(kind==='cover'?cover:body);s.background.fill=kind==='cover'?C.navy:C.paper;
  if(kind!=='cover'){
   const h=s.placeholders.getItem('title');h.text=title;h.name='Title';h.text.style={fontSize:'32pt',typeface:FONT,bold:true,color:C.navy,autoFit:'none',insets:0};
   if(subtitle)addText(s,'Subtitle',subtitle,72,139,1136,58,18,C.muted);
  }
  draw(s);
  let cues=notes.filter(Boolean);
  s.speakerNotes.text=makeSpeakerNotesParagraphs({cues,sources:t.references.slice(1,3)});
  script.push({slide:script.length+1,title,subtitle,cues,sources:t.references.slice(1,3)});
  return s;
 }
 // A plain, type-led cover is intentional for the consistent textbook series.
 slide(t.title,'',s=>{
  addText(s,'Course','TECHDHABA ZEPHYR COURSE',72,70,950,44,18,'#9EDCE1');
  addText(s,'Module',`LESSON ${String(t.id).padStart(2,'0')}`,72,145,1000,55,24,'#F8B08C');
  addText(s,'Title',t.title,72,231,1110,235,46,'#FFFFFF',true);
  addText(s,'Presenter','Prashant Soni',72,520,900,45,24,'#FFFFFF');
  addText(s,'Course baseline','Zephyr v4.2.0\nExplain the concept. Read the code. Practise it.',72,585,1100,65,18,'#D8E5EF');
 },[`Open with the embedded problem: ${t.problem}`,`Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward ${t.definition.toLowerCase()}`],'cover');
 slide('What you will learn','Prerequisite: basic C and the earlier lessons in the roadmap',s=>{
  paragraphs(s,[`Explain ${t.title.toLowerCase()} in your own words.`,`Trace the smallest example from input to result.`,`Build it for ${t.board} and record real observations.`,`Complete three exercises and explain the failure cases.`],72,226,1120,24,85);
 },[`Spend a few minutes checking the prerequisite vocabulary. ${t.definition}`,`Have learners locate examples/minimal, examples/practical, exercises and solutions in ${t.folder}. Ask them to keep the answer folders closed until they have made a prediction.`]);
 slide('The embedded problem','Begin with the behavior the product needs',s=>{
  addText(s,'Problem',t.problem,72,238,1100,190,31,C.navy,true);
  addText(s,'Prompt','What could go wrong if we use one uncontrolled loop or shared resource?',72,481,1080,90,23,C.teal);
 },[`Discuss a concrete trigger, then ask what the application must guarantee. ${t.problem}`,`Use the subsequent example as evidence for one behavior at a time. ${t.traps[0]}`]);
 slide('The idea in simple words','Separate the real definition from the analogy',s=>{
  addText(s,'Definition',t.definition,72,224,1120,160,27,C.navy,true);
  addText(s,'Analogy',t.analogy,72,435,1120,146,23,C.muted);
 },[`Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.`,`${t.background[0].explanation} Ask a learner to explain where the analogy stops matching the implementation.`]);
 slide('How the pieces connect','Conceptual flow, not a measured timing trace',s=>{
  diagram(s,flowFor(t));
  addText(s,'Flow detail',t.definition,72,460,1110,125,23,C.ink);
 },[`Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.`,`${t.ideas[0]} Connect the terms to the corresponding code and files before introducing the next concept.`]);
 for(let j=0;j<4;j++){
  const heading=heads[t.slug][j];const extra=t.background[Math.min(j,t.background.length-1)];
  slide(heading,'One concept at a time',s=>{
   addText(s,'Concept number',String(j+1).padStart(2,'0'),72,235,125,100,44,C.teal,true);
   addText(s,'Concept text',t.ideas[j],230,236,956,220,27,C.navy);
   addText(s,'Check label','Check your understanding',230,510,920,35,19,C.orange,true);
   addText(s,'Check text',[t.quiz,'Which input or state changes at this step?','Which return value or generated file confirms the result?','What must remain valid when this operation finishes?'][j],230,554,940,80,19,C.muted);
  },[`${extra.explanation}`,`Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.`,j===0?t.answer:t.traps[j%2]]);
 }
 const pair=codePaths[t.slug]||['src/main.c','src/main.c'];
 const minText=await fs.readFile(path.join(dir,'examples/minimal',pair[0]),'utf8');
 const practicalText=await fs.readFile(path.join(dir,'examples/practical',pair[1]),'utf8');
 for(const [name,text,file] of [['minimal',minText,pair[0]],['practical',practicalText,pair[1]]]){
  const ex=codeExcerpt(text,codeFocus[t.slug]?.[name==='minimal'?0:1]);
  slide(name==='minimal'?'The smallest useful example':'A practical embedded example',`Excerpt: examples/${name}/${file}, line ${ex.start}`,s=>{
   rect(s,'Code backdrop',72,216,1136,370,C.pale);
   const q=addText(s,'Editable code',ex.text,92,234,1090,337,17,C.navy);
   for(const token of ['k_msgq_put','k_sem_take','k_work_reschedule','DEVICE_DT_GET','td_alarm','gpio_pin','zbus_chan_pub','adc_read_dt','spi_transceive_dt','i2c_write_read_dt','settings_load','zsock_recv']){
    if(ex.text.includes(token)){q.text.get(token).color=C.orange;q.text.get(token).bold=true;}
   }
   addText(s,'Code caption','The complete buildable source and configuration are in the project folder',72,605,1120,35,17,C.muted);
  },[`The slide shows an excerpt only. Open the full examples/${name}/${file} and inspect its inputs, declarations, target usage or execution behavior.`,`${name==='minimal'?t.ideas[0]:t.ideas[2]}`,`Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. ${t.expect}`]);
 }
 slide('Read the code step by step','Use the full file while explaining these boundaries',s=>{
  paragraphs(s,['1. Find the objects and configuration that exist before execution.','2. Identify the entry function and every callback context.','3. Trace each API call, return value and ownership change.','4. Follow the normal result and the bounded error path.'],72,226,1120,23,85);
 },[`${t.background[Math.min(1,t.background.length-1)].explanation}`,`${t.ideas[1]}`,`Pause at the first operation that can fail. Ask what remains valid if it fails. ${t.traps[1]}`]);
 slide('Files and configuration','Each file has a different responsibility',s=>{
  const rows=[['src/main.c','Application flow and API calls'],['CMakeLists.txt','Sources, targets and usage requirements'],['prj.conf / Kconfig','Feature requests / option definitions'],['Overlay / binding','Hardware changes / property validation'],['include / common / module','Interfaces and reusable implementation']];
  rows.forEach((r,i)=>{addText(s,`file-${i}`,r[0],72,230+i*73,395,50,22,C.teal,true);addText(s,`meaning-${i}`,r[1],510,230+i*73,680,60,22,C.ink);});
 },[`Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.`,`${t.background[Math.min(2,t.background.length-1)].explanation}`,`For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.`]);
 const build=`west build -p always${t.slug==='mcuboot'?' --sysbuild':''} \\\n  -b ${t.board} \\\n  "$TD_REPO/training/${t.folder}/examples/minimal" \\\n  -d build/td-${String(t.id).padStart(2,'0')}-minimal`;
 slide('Build and run the example',`Target: ${t.board}. Set TD_REPO to the absolute repository path`,s=>{
  rect(s,'Command backdrop',72,220,1136,320,C.pale);
  addText(s,'Build commands',build+'\n\n'+t.run_command,94,244,1090,285,17,C.navy);
  addText(s,'Setup note','Use the initialized v4.2.0 workspace and the project README for wiring and dependencies',72,572,1130,70,19,C.muted);
 },[`Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.`,`${t.native?'The native route was selected for portable software behavior.':'This route requires hardware or the additional QEMU/MCUboot dependencies. No physical-board execution is claimed.'}`,`For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.`]);
 slide('What you should observe','Expected behavior, not captured console output',s=>{
  addText(s,'Expected behavior',t.expect,72,232,1120,220,26,C.navy);
  addText(s,'Evidence rule','Record the command, target, source revision and actual result together',72,510,1110,75,23,C.teal,true);
 },[`Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. ${t.expect}`,`Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.`]);
 slide('Common mistakes and diagnosis','Find the first incorrect assumption',s=>{
  paragraphs(s,t.traps,72,239,1120,25,174);
 },[`${t.solution_answers[2]}`,`Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.`]);
 for(let n=1;n<=3;n++){
  slide(`Exercise ${n}: ${['understand','apply','debug or design'][n-1]}`,'Attempt the task before opening its separate solution',s=>{
   addText(s,'Exercise task',t.tasks[n-1],72,229,1120,180,27,C.navy,true);
   addText(s,'Exercise location',`exercises/exercise-0${n}/starter`,72,461,1100,47,20,C.teal);
   addText(s,'Exercise acceptance','Predict the result, perform the task, and explain the evidence that proves it',72,535,1100,75,22,C.muted);
  },[`Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.`, `Trainer answer: ${t.solution_answers[n-1]}`,`The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.`]);
 }
 slide('Knowledge check','Answer before revealing the trainer notes',s=>{
  addText(s,'Knowledge question',t.quiz,72,244,1110,160,30,C.navy,true);
  addText(s,'Knowledge follow-up','Which observation would prove your answer in this example?',72,478,1100,100,24,C.teal);
 },[`Answer: ${t.answer}`,`Follow-up: ${t.solution_answers[2]}`,`Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.`]);
 slide('Recap and next practice','Explain the behavior before adding more complexity',s=>{
  addText(s,'Recap definition',t.definition,72,231,1100,155,27,C.navy,true);
  addText(s,'Recap action','Run both examples, complete the three exercises, then explain one failure path',72,439,1100,100,24,C.teal);
  addText(s,'Recap next',t.id<40?`Next: ${topics[t.id].title}`:'Next: adapt the capstone to verified board interfaces and collect integration evidence',72,574,1100,65,19,C.muted);
 },[`Use the learner's own explanation to decide whether to progress. ${t.answer}`,`${t.ideas[3]} Keep this constraint visible when the next topic adds concurrency or hardware.`]);
 slide('References and practical limits','Use the pinned source and the project-specific guide',s=>{
  paragraphs(s,['Official source: zephyrproject-rtos/zephyr, tag v4.2.0','Versioned references and exact URLs: references.md','Complete examples, exercise starters and separate worked solutions','Actual build and run evidence: training/VALIDATION.md'],72,229,1120,23,76);
  addText(s,'Boundary',t.native?'Native tests establish the recorded software behavior. Check physical integration separately.':'Board, electrical, radio and bootloader behavior require the stated target setup and execution.',72,566,1110,72,19,C.orange);
 },t.references.map(u=>`Reference: ${u}`));
 if(p.slides.items.length!==22)throw new Error(`Unexpected count ${p.slides.items.length}`);
 const stem=`TechDhaba_${String(t.id).padStart(2,'0')}_${t.slug}`;
 const buildDir=path.join(WORK,process.env.TD_RENDER_REVISION||'current',t.folder);await fs.mkdir(buildDir,{recursive:true});await fs.mkdir(path.join(dir,'slides'),{recursive:true});
 const candidate=path.join(buildDir,'candidate.pptx');await (await PresentationFile.exportPptx(p)).save(candidate);
 const finalPath=path.join(dir,'slides',`${stem}.pptx`);
 const result=await finalizePresentation({workspaceDir:path.dirname(path.dirname(TRAIN)),candidatePath:candidate,finalPath,
  pythonExecutable:process.env.RUNTIME_PYTHON,
  integrityValidatorPath:path.join(SKILL,'container_tools/inspect_presentation_package_integrity.py'),
  layoutValidatorPath:path.join(SKILL,'container_tools/inspect_presentation_layout_geometry.py'),
  layoutArgs:['--expected-slide-size-emu','12192000,6858000','--validate-bullet-geometry'],
  requestedContentSlideCount:21,fontPolicy:{basis:'design',families:[FONT]},verifyArtifactToolImport:true,
  receiptPath:path.join(buildDir,'validation.json')});
 await fs.mkdir(path.join(dir,'notes'),{recursive:true});
 let md=`# ${t.title}: trainer notes\n\nTechDhaba · Prashant Soni · Zephyr v4.2.0\n\n`;
 for(const sl of script){md+=`## Slide ${sl.slide}: ${sl.title}\n\n${sl.subtitle||''}\n\n${sl.cues.map(s=>'- '+s).join('\n')}\n\nSources:\n${sl.sources.map(s=>'- '+s).join('\n')}\n\n`;}
 await fs.writeFile(path.join(dir,'notes/trainer-notes.md'),md.trimEnd()+'\n');
 await fs.writeFile(path.join(dir,'notes/slide-manifest.json'),JSON.stringify(script,null,2)+'\n');
 console.log(`Created ${t.id}: ${t.title} (${FONT}, 22 slides)`);
}
for(const t of selection) await build(t);
