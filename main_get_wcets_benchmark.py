import os
import csv
import subprocess
import numpy as np

maxprecentile=95
samplenom=10
filename="a.out"
benchpath="./tacle-bench-master/bench"
command=""
benchcat=['app','kernel','sequential','test'] # +['parallel']

exetimefile = open("ExecutionTimesALL.csv","w")
writer = csv.writer(exetimefile)

if(os.path.exists('output.txt')):
    os.remove("output.txt")

titles=[]
for cat in benchcat:
    benchdir=benchpath+"/"+cat
    for subdir in os.listdir(benchdir):
        titles.append(subdir)
writer.writerow(titles)

affinity_mask = {1}#CPU 1
pid = 0
# os.sched_setaffinity(0, affinity_mask)
aves=[0]*len(titles)
maxs=[0]*len(titles)
vals=[[0]*samplenom for t in titles]
for s in range(samplenom):
    print("sample ",s)
    id=0
    values=[]
    for cat in benchcat:
        benchdir=benchpath+"/"+cat
        for subdir in os.listdir(benchdir):
            proc=subprocess.Popen(command+benchdir+"/"+subdir+"/"+filename, shell=True,stdout=subprocess.DEVNULL,
    stderr=subprocess.STDOUT)
            os.sched_setaffinity(proc.pid, affinity_mask)
            proc.wait()
            try:
                output = open("output.txt", "r")
                exetime=output.read()
                # print(exetime)
                # print("************************************************************")
                output.close()
                os.remove("output.txt")
            except FileNotFoundError:
                # print('***has not been executed correctly***')
                exetime="Error"
                aves[id]="Error"
                maxs[id]="Error"
            values.append(exetime)
            vals[id][s]=float(exetime)
            id+=1
    writer.writerow(values)
exetimefile.close()
aves=[np.average(vals[id]) for id in range(len(titles))]
maxs=[np.percentile(vals[id],maxprecentile) for id in range(len(titles))]
exetimefile2 = open("ExecutionTimes.csv","w")
writer2 = csv.writer(exetimefile2)
writer2.writerow(['benchmark','average','maximum'])
for i in range(len(titles)):
    writer2.writerow([titles[i],aves[i],maxs[i]])
exetimefile2.close()
