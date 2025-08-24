from EventGenerator import EventGenerator
from Schedulability import Schedulability
from TaskSet import *
from drs import *
from excel import *
from datetime import datetime

taskset_nom=1000
tasknom=100
uwritetofile=0.1
nextuwrite=uwritetofile
Ubounds=np.arange(0.0,1.2,0.02)
Amin=[1]+[0]*(len(Ubounds)-1)
Rodriguez=[1]+[0]*(len(Ubounds)-1)
Wang=[1]+[0]*(len(Ubounds)-1)

AminEDF=[1]+[0]*(len(Ubounds)-1)
RodriguezEDF=[1]+[0]*(len(Ubounds)-1)
WangEDF=[1]+[0]*(len(Ubounds)-1)

Cmin=10000
Cmax=1000000
bcetratio=0.2
prmincmaxratio=2 #There is a bound on the smallest period
prmaxcmaxratio=None

notes = '''
type = Benchmark
number of samples = {taskset_nom}
number of tasks = {tasknom}
prmincmaxratio = {prmincmaxratio}
prmaxcmaxratio = {prmaxcmaxratio}
Cmin = {Cmin}
Cmax = {Cmax}
'''.format(taskset_nom=taskset_nom,tasknom=tasknom,prmincmaxratio=prmincmaxratio,prmaxcmaxratio=prmaxcmaxratio,Cmin=Cmin,Cmax=Cmax)

ui=1
for u in Ubounds:
    if(u<=0):
        continue
    for iter in range(0,taskset_nom):
        # print("sample: ",iter)
        TS=TaskSet()
        TS.generateTasksFromFile(tasknom,u,"./ExecutionTimes.csv",priorities='RM',Cmin=Cmin,Cmax=Cmax,bcetratio=bcetratio,normalizewcets=True,Regulator=1,prmincmaxratio=prmincmaxratio,prmaxcmaxratio=prmaxcmaxratio)
        # print(TS)
        # print("length ===== ", str(len(TS.tasks)))
        Sch=Schedulability(TS)
        if (Sch.checkSchedulabilityAminRM()):
            Amin[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityRodriguezRM()):
            Rodriguez[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityWangRM()):
            Wang[ui]+=1/taskset_nom

        if (Sch.checkSchedulabilityAminEDF()):
            AminEDF[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityRodriguezEDF()):
            RodriguezEDF[ui]+=1/taskset_nom
        if (Sch.checkSchedulabilityWangEDF()):
            WangEDF[ui]+=1/taskset_nom
        # print(Sch.checkSchedulabilityAmin())
        # print(Sch.checkSchedulabilityRodriguez())
        # print(Sch.checkSchedulabilityWang())


    print("************ Utilization="+str(u)+" ***************")
    print("Amin=",Amin[ui])
    print("Rodriguez",Rodriguez[ui])
    print("Wang",Wang[ui])
    print("AminEDF=",AminEDF[ui])
    print("RodriguezEDF",RodriguezEDF[ui])
    print("WangEDF",WangEDF[ui])
    if(u>nextuwrite): #it should be > not >=
        nextuwrite=nextuwrite+uwritetofile
        now = datetime.now()
        dt_string = now.strftime("%d-%m-%Y %H-%M-%S")
        print("date and time =", dt_string)	
        titles=["Ubounds","Amin", "Rodriguez", "Wang","AminEDF", "RodriguezEDF", "WangEDF"]
        writeExelByCol("Results/Intermediate/AcceptanceRatio"+str(u)+" "+dt_string,titles,[Ubounds,Amin,Rodriguez,Wang,AminEDF,RodriguezEDF,WangEDF],notes=notes)

    ui+=1

now = datetime.now()
dt_string = now.strftime("%d-%m-%Y %H-%M-%S")
print("date and time =", dt_string)	
titles=["Ubounds","Amin", "Rodriguez", "Wang","AminEDF", "RodriguezEDF", "WangEDF"]
writeExelByCol("Results/AcceptanceRatio"+dt_string,titles,[Ubounds,Amin,Rodriguez,Wang,AminEDF,RodriguezEDF,WangEDF],notes=notes)



# E=EventGenerator(TS.tasks)
# jobs=E.generateAllRandomJobs(0,1000)
# print(jobs)
# J=E.makeJob(TS.tasks[1],10)
# print(J)
