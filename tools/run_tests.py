"""Compile the C++11 programs and reproduce the recorded tests and timings."""
import csv
import datetime
import hashlib
import json
import pathlib
import platform
import subprocess

root=pathlib.Path(__file__).resolve().parents[1]
build=root/'tmp'/'build'
results=root/'results'
cases=root/'data'/'cases'
for directory in (build,results,cases):
    directory.mkdir(parents=True,exist_ok=True)

flags=['-O2','-std=c++11','-Wall','-Wextra','-Wpedantic']
# The course counts commented source lines, including useful inline comments.
# Count blank lines in the denominator as a conservative interpretation.
with (results/'comment_coverage.csv').open('w',newline='',encoding='utf-8') as stream:
    writer=csv.writer(stream)
    writer.writerow(['file','total_lines','commented_lines','percent'])
    for source in sorted((root/'code').iterdir()):
        if source.suffix not in ('.h','.cpp'):
            continue
        lines=source.read_text(encoding='utf-8').splitlines()
        commented=sum('//' in line for line in lines)
        if commented*10<len(lines)*3:
            raise RuntimeError(f'{source.name}: less than 30 percent commented lines')
        writer.writerow([source.name,len(lines),commented,f'{100*commented/len(lines):.1f}'])
suffix='.exe' if platform.system()=='Windows' else ''
programs={}
for name in ('shopping','selftest','benchmark'):
    target=build/(name+suffix)
    subprocess.run(['g++',*flags,str(root/'code'/(name+'.cpp')),'-o',str(target)],check=True)
    programs[name]=target

output=subprocess.run([str(programs['selftest'])],text=True,capture_output=True,check=True).stdout
(results/'selftest.txt').write_text(output,encoding='utf-8')
print(output,end='')

fixed=[
    ('sample',[12,20,15,10],[9,6,8,7],30,'8 2'),
    ('cannot-buy',[10],[3],6,'0 6'),
    ('exact-budget',[10],[3],7,'1 0'),
    ('pair-not-reusable',[10],[3],100,'1 93'),
    ('partial-tie',[10,10,10],[9,9,9],5,'5 0'),
    ('tie-remainder',[10,10],[8,8],3,'1 1'),
    ('small-prefix',[5,6],[1,2],10,'2 3'),
    ('all-pairs',[5,6],[1,2],16,'4 0'),
    ('large-values',[1000000000,1000000000],[1,999999999],1000000,'2 999998'),
]
with (results/'regression.csv').open('w',newline='',encoding='utf-8') as stream:
    writer=csv.writer(stream)
    writer.writerow(['case','expected','actual','status'])
    for name,price,coupon,money,expected in fixed:
        data=f'{len(price)} {money}\n'+ ' '.join(map(str,price))+'\n'+' '.join(map(str,coupon))+'\n'
        (cases/(name+'.in')).write_text(data,encoding='utf-8')
        (cases/(name+'.out')).write_text(expected+'\n',encoding='utf-8')
        actual=subprocess.run([str(programs['shopping'])],input=data,text=True,capture_output=True,check=True).stdout.strip()
        if actual!=expected:
            raise RuntimeError(f'{name}: expected {expected}, got {actual}')
        writer.writerow([name,expected,actual,'PASS'])

output=subprocess.run([str(programs['benchmark'])],text=True,capture_output=True,check=True).stdout
(results/'benchmark.csv').write_text(output,encoding='utf-8')
print(output,end='')
cpu=platform.processor()
if platform.system()=='Windows':
    import winreg
    with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE,r'HARDWARE\DESCRIPTION\System\CentralProcessor\0') as key:
        cpu=winreg.QueryValueEx(key,'ProcessorNameString')[0].strip()
environment={
    'date':datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
    'os':platform.platform(),
    'machine':platform.machine(),
    'cpu':cpu,
    'compiler':subprocess.run(['g++','--version'],text=True,capture_output=True,check=True).stdout.splitlines()[0],
    'flags':flags,
    'repetitions':5,
    'timing':'Median of five runs; includes input-vector copies, sorting, allocation, and solving; excludes file input and output.',
    'sources':{p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted((root/'code').glob('*')) if p.suffix in ('.h','.cpp')},
}
(results/'environment.json').write_text(json.dumps(environment,indent=2)+'\n',encoding='utf-8')
