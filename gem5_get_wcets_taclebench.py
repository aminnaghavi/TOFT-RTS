import os
import csv


#EDIFY
# clock="500000000"
# l1cache="64000"
# l1inscache="16000"
# l2cache="128000"
# memsize="32GB"

# memtype=""

cputype=None
cpuclock="500MHz"
sysclock="500MHz"
l1cache="64kB"
l1inscache="16kB"
l2cache="128kB"
memory=None
cputype=None
numcpus=None
filename="a.out"
benchpath="gem5/my_benchmarks/tacle-bench/bench"
benchcat=['app','kernel','sequential','test'] # +['parallel']

command="gem5/build/ARM/gem5.opt gem5/configs/example/se.py"
if(cputype):
    command=command+" --cpu-type="+cputype
if(cpuclock):
    command=command+" --cpu-clock="+cpuclock
if(sysclock):
    command=command+" --sys-clock="+sysclock
if(l1cache):
    command=command +" --caches --l1d_size="+l1cache
if(l1inscache):
    command=command+" --l1i_size="+l1inscache
if(l2cache):
    command=command+" --l2cache --l2_size="+l2cache
if(memory):
    command=command+" --mem-size="+memory
if(numcpus):
    command=command+" --num-cpus="+numcpus

command=command+" -c "

exetimefile = open("ExecutionTimes.csv","w")
writer = csv.writer(exetimefile)
writer.writerow(["name","exetime"])

if(os.path.exists('output.txt')):
    os.remove("output.txt")

for cat in benchcat:
    benchdir=benchpath+"/"+cat
    for subdir in os.listdir(benchdir):
        os.system(command+benchdir+"/"+subdir+"/"+filename)
        try:
            output = open("output.txt", "r")
            exetime=output.read()
            print(exetime)
            print("************************************************************")
            os.remove("output.txt")
        except FileNotFoundError:
            print('***has not been executed correctly***')
            exetime="Error";
        writer.writerow([subdir,exetime])
        output.close()
exetimefile.close()

