import subprocess
from Analysis import Analysis
import csv
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
import numpy as np
folder='./Scheduler_idle_communicate'
process = subprocess.call('./Scheduler',cwd=folder)
Amin= Analysis()
Amin.get_tasks(folder+"/tasks")
Amin.get_jobs(folder+"/jobs")

AminAttack=Analysis(TS=Amin.TS,jobs=Amin.jobs)

Rodriguez=Analysis(TS=Amin.TS,jobs=Amin.jobs)

Wang=Analysis(TS=Amin.TS,jobs=Amin.jobs)

DelayWCET=Analysis(TS=Amin.TS,jobs=Amin.jobs)

WCRT=Analysis(TS=Amin.TS,jobs=Amin.jobs)

AminEDF=Analysis(TS=Amin.TS,jobs=Amin.jobs)

AminAttackEDF=Analysis(TS=Amin.TS,jobs=Amin.jobs)

RodriguezEDF=Analysis(TS=Amin.TS,jobs=Amin.jobs)

DelayWCETEDF=Analysis(TS=Amin.TS,jobs=Amin.jobs)

WCRTEDF=Analysis(TS=Amin.TS,jobs=Amin.jobs)

# Amin.get_responsetime(".\\Scheduler_attack\\timelineAmin")
# Rodriguez.get_responsetime(".\\Scheduler_attack\\timelineRodriguez")

# for c in range(Amin.corenum):
#     print("core "+str(c)+": ")
#     for i in range(Amin.tasknum):
#         print("Amin task "+str(i)+": ")
#         print(np.max(Amin.response_times[c][i][:]))
#         print("Rodriguez task "+str(i)+": ")
#         print(np.max(Rodriguez.response_times[c][i][:]))

Amin.sketch(folder+"/AminTimeline")
AminAttack.sketch(folder+"/AminAttackTimeline")
Rodriguez.sketch(folder+"/RodriguezTimeline")
Wang.sketch(folder+"/WangTimeline")
DelayWCET.sketch(folder+"/DelayWCETTimeline")
WCRT.sketch(folder+"/WCRTTimeline")

AminEDF.sketch(folder+"/AminEDFTimeline")
AminAttackEDF.sketch(folder+"/AminAttackEDFTimeline")
RodriguezEDF.sketch(folder+"/RodriguezEDFTimeline")
DelayWCETEDF.sketch(folder+"/DelayWCETEDFTimeline")
WCRTEDF.sketch(folder+"/WCRTEDFTimeline")

# Amin.get_responsetime("./Scheduler/timelineAmin")
print(Amin.response_times)

plt.show()