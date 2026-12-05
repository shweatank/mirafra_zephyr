#!/usr/bin/env python3
"""Inspect every saved PPTX/PDF pair and course navigation link."""
import json,re,unicodedata
from pathlib import Path
from zipfile import ZipFile
from lxml import etree
import fitz

def norm(s):return re.sub(r'\s+','',unicodedata.normalize('NFKC',s)).replace('\u00ad','')
def main():
 train=Path(__file__).resolve().parents[1];topics=json.loads((train/'curriculum.json').read_text());results=[];problems=[]
 ns={'a':'http://schemas.openxmlformats.org/drawingml/2006/main','p':'http://schemas.openxmlformats.org/presentationml/2006/main'}
 for t in topics:
  root=train/t['folder'];stem=f'TechDhaba_{t["id"]:02d}_{t["slug"]}';ppt=root/'slides'/f'{stem}.pptx';pdf=ppt.with_suffix('.pdf')
  r={'topic':t['id'],'pptx':str(ppt.relative_to(train)),'pdf':str(pdf.relative_to(train))}
  with ZipFile(ppt) as z:
   bad=z.testzip()
   if bad:problems.append({'file':str(ppt),'bad_zip_member':bad})
   names=sorted([x for x in z.namelist() if re.fullmatch(r'ppt/slides/slide\d+\.xml',x)],key=lambda s:int(re.search(r'(\d+)\.xml',s).group(1)))
   notes=[x for x in z.namelist() if re.fullmatch(r'ppt/notesSlides/notesSlide\d+\.xml',x)]
   r.update(slides=len(names),speaker_note_parts=len(notes),editable_shapes=0)
   d=fitz.open(pdf);r['pdf_pages']=len(d)
   if len(names)!=22 or len(d)!=22 or len(notes)!=22:problems.append({'topic':t['id'],'count_mismatch':r})
   for i,name in enumerate(names):
    x=etree.fromstring(z.read(name));r['editable_shapes']+=len(x.findall('.//p:sp',ns))
    page=d[i];actual=norm(page.get_text())
    for shape in x.findall('.//p:sp',ns):
     s=''.join(shape.xpath('.//a:t/text()',namespaces=ns))
     if s and norm(s) not in actual:problems.append({'topic':t['id'],'slide':i+1,'text_not_in_pdf':s[:250]})
    for block in page.get_text('dict')['blocks']:
     for line in block.get('lines',[]):
      for span in line['spans']:
       b=fitz.Rect(span['bbox'])
       if b.x0 < -1 or b.y0 < -1 or b.x1 > page.rect.width+1 or b.y1>page.rect.height+1:
        problems.append({'topic':t['id'],'slide':i+1,'text_outside_page':span['text']})
   for name in notes:
    text=' '.join(etree.fromstring(z.read(name)).xpath('//a:t/text()',namespaces=ns))
    if 'Notes' not in text or 'Sources' not in text:problems.append({'topic':t['id'],'missing_note_sections':name})
   for f in ['README.md','references.md','notes/trainer-notes.md']:
    if not (root/f).exists():problems.append({'topic':t['id'],'missing':f})
   for n in [1,2,3]:
    for f in [root/f'exercises/exercise-{n:02d}/EXERCISE.md',root/f'exercises/exercise-{n:02d}/starter/CMakeLists.txt',root/f'solutions/exercise-{n:02d}/SOLUTION.md',root/f'solutions/exercise-{n:02d}/reference/CMakeLists.txt']:
     if not f.exists():problems.append({'topic':t['id'],'missing':str(f)})
  results.append(r)
 # Check authored navigation, not legacy prose copied into modules.
 paths=[train/'README.md',train/'learning-roadmap.md']+list(train.glob('*/README.md'))
 for p in paths:
  for link in re.findall(r'\]\(([^)]+)\)',p.read_text()):
   if link.startswith(('http:','https:','#')):continue
   if not (p.parent/link.split('#')[0]).exists():problems.append({'file':str(p.relative_to(train)),'broken_link':link})
 data={'presentations':len(results),'slides':sum(r['slides'] for r in results),'pdf_pages':sum(r['pdf_pages'] for r in results),'all_pages_text_and_bounds_checked':True,'problems':problems,'results':results}
 (train/'validation/delivery-check.json').write_text(json.dumps(data,indent=2)+'\n')
 print(json.dumps({k:v for k,v in data.items() if k not in ['results','problems']},indent=2));print('Problems:',len(problems));print(json.dumps(problems[:15],indent=2));return 0 if not problems else 1
if __name__=='__main__':raise SystemExit(main())
