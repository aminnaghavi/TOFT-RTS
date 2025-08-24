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
Ubounds=np.arange(0.0,1.2,0.1)
Wcet=[0]*len(Ubounds)
Amin=[0]*len(Ubounds)
Rodriguez=[0]*len(Ubounds)
Wang=[0]*len(Ubounds)

AminEDF=[0]*len(Ubounds)
RodriguezEDF=[0]*len(Ubounds)
WangEDF=[0]*len(Ubounds)
Tmin=10
Tmax=1000
notes = '''
type = Synthetic
number of samples = {taskset_nom}
number of tasks = {tasknom}
Tmin = {Tmin}
Tmax = {Tmax}
'''.format(taskset_nom=taskset_nom,tasknom=tasknom,Tmin=Tmin,Tmax=Tmax)

ui=0
for Ubound in Ubounds:
    for iter in range(0,taskset_nom):
        TS=TaskSet()
        TS.generateTasks(n=tasknom,Ubound=Ubound,priorities='RM',Tmin=Tmin,Tmax=Tmax)
        # print(TS)
        # print("length ===== ", str(len(TS.tasks)))
        Sch=Schedulability(TS)
        if (Sch.checkSchedulabilityWcetRM()):
            Wcet[ui]+=1/taskset_nom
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
    print("************ Utilization="+str(Ubound)+" ***************")
    print("Wcet=",Wcet[ui])
    print("Amin=",Amin[ui])
    print("Rodriguez",Rodriguez[ui])
    print("Wang",Wang[ui])
    print("AminEDF=",AminEDF[ui])
    print("RodriguezEDF",RodriguezEDF[ui])
    print("WangEDF",WangEDF[ui])
    if(Ubound>nextuwrite): #it should be > not >=
        nextuwrite=nextuwrite+uwritetofile
        now = datetime.now()
        # dd/mm/YY H:M:S
        dt_string = now.strftime("%d-%m-%Y %H-%M-%S")
        print("date and time =", dt_string)	
        titles=["Ubounds","Amin", "Rodriguez", "Wang","AminEDF", "RodriguezEDF", "WangEDF","Wcet"]
        writeExelByCol("Results/Intermediate/AcceptanceRatio"+str(Ubound)+" "+dt_string,titles,[Ubounds,Amin,Rodriguez,Wang,AminEDF,RodriguezEDF,WangEDF,Wcet],notes=notes)

    ui+=1

now = datetime.now()
# dd/mm/YY H:M:S
dt_string = now.strftime("%d-%m-%Y %H-%M-%S")
print("date and time =", dt_string)	
titles=["Ubounds","Amin", "Rodriguez", "Wang","AminEDF", "RodriguezEDF", "WangEDF","Wcet"]
writeExelByCol("Results/AcceptanceRatio"+dt_string,titles,[Ubounds,Amin,Rodriguez,Wang,AminEDF,RodriguezEDF,WangEDF,Wcet],notes=notes)



# E=EventGenerator(TS.tasks)
# jobs=E.generateAllRandomJobs(0,1000)
# print(jobs)
# J=E.makeJob(TS.tasks[1],10)
# print(J)
