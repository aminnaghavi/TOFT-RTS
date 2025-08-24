import os
import csv


#EDIFY
# clock="500000000"
# l1cache="64000"
# l1inscache="16000"
# l2cache="128000"
# memsize="32GB"

# memtype=""
def RunOnGem5(
cputype=None,
cpuclock="500MHz",
sysclock="500MHz",
l1cache="64kB",
l1inscache="16kB",
l2cache="128kB",
memory=None,
numcpus=None,
filename='gem5/my_benchmarks/Scheduler_release_efficient/Scheduler',
gem5_path="gem5",
arguments=None
):

    command=gem5_path+"/build/ARM/gem5.opt "+ gem5_path+"/configs/example/se.py"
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
    if arguments:
        command=command+" -o "+"\""+arguments+"\""
    command=command+" -c "
    os.system(command+filename)


