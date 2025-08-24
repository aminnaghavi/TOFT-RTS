import subprocess
from tracemalloc import start
from Analysis import Analysis
import csv
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
import numpy as np
import seaborn as sns

AN= Analysis()
AN.get_tasks("./Scheduler_debug/tasks")
AN.get_jobs("./Scheduler_debug/jobs")
corenom=AN.corenum
tasknom=AN.tasknum
# AminAttack=Analysis(TS=AN.TS,jobs=AN.jobs)

# Rodriguez=Analysis(TS=AN.TS,jobs=AN.jobs)

# Wang=Analysis(TS=AN.TS,jobs=AN.jobs)

# WorstCase=Analysis(TS=AN.TS,jobs=AN.jobs)

# AminEDF=Analysis(TS=AN.TS,jobs=AN.jobs)

# AminAttackEDF=Analysis(TS=AN.TS,jobs=AN.jobs)

# RodriguezEDF=Analysis(TS=AN.TS,jobs=AN.jobs)

# WorstCaseEDF=Analysis(TS=AN.TS,jobs=AN.jobs)

# WangEDF=Analysis(TS=AN.TS,jobs=AN.jobs)

AN.get_responsetime_timeline("./Scheduler_debug/AminAttackTimeline")
# AminAttack.get_responsetime_timeline("./Scheduler_debug/AminAttackTimeline")
# Rodriguez.get_responsetime_timeline("./Scheduler_debug/RodriguezTimeline")
# Wang.get_responsetime_timeline("./Scheduler_debug/WangTimeline")
# WorstCase.get_responsetime_timeline("./Scheduler_debug/WorstCaseTimeline")

# AminEDF.get_responsetime_timeline("./Scheduler_debug/AminEDFTimeline")
# AminAttackEDF.get_responsetime_timeline("./Scheduler_debug/AminAttackTimeline")
# RodriguezEDF.get_responsetime_timeline("./Scheduler_debug/RodriguezEDFTimeline")
# WangEDF.get_responsetime_timeline("./Scheduler_debug/WangTimeline")
# WorstCaseEDF.get_responsetime_timeline("./Scheduler_debug/WorstCaseEDFTimeline")
start_t=0
end_t=0

flag = 0
line_x=[]
line_x_title=[]

for k in range(corenom):
    for i in range(tasknom):
        for j in range(len(AN.response_times[k][i])):
            if(AN.response_times[k][i][j]>AN.TS.tasks[i].deadline):
                print('tid: '+str(i)+', jid: '+str(j))
                print(AN.response_times[k][i][j])
                for ts in AN.timelines[k]:
                    if(int(ts[2])==4 and int(ts[3])==20):
                        t_last=int(ts[6])
                        print("t_last is ",t_last)
                start_t=AN.jobs[i][j].releasetime
                print("t_last is ",ts)
                end_t = AN.jobs[i][j].releasetime+AN.response_times[k][i][j]
                line_x_title.append("start_t")
                line_x.append(start_t)
                line_x_title.append("t_last")
                line_x.append(t_last)
                line_x.append(AN.jobs[i][j].deadline)
                print('deadline: ', AN.jobs[i][j].deadline)
                line_x_title.append("D")
                line_x.append(AN.jobs[i][j].releasetime+AN.response_times[k][i][j])
                print('responsetime: ', AN.jobs[i][j].releasetime+AN.response_times[k][i][j])
                line_x_title.append("R")
                print(AN.jobs[i][j])
                print("start_t: ", start_t, "---","end_t: ",end_t)
                flag = 1
                break

        if(flag==1):
            break
    if(flag==1):
        break

if(end_t>0):
    AN.sketch("./Scheduler_debug/AminAttackTimeline",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
    # AminAttack.sketch("./Scheduler_debug/AminAttackTimeline",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
    # Rodriguez.sketch("./Scheduler_debug/timelineRodriguez",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
    # Wang.sketch("./Scheduler_debug/timelineWang",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
    # WorstCase.sketch("./Scheduler_debug/timelineWorstCase",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)

    # AminEDF.sketch("./Scheduler_debug/AminEDFTimeline",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
    # AminAttackEDF.sketch("./Scheduler_debug/AminAttackEDFTimeline",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
    # RodriguezEDF.sketch("./Scheduler_debug/timelineRodriguezEDF",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
    # WangEDF.sketch("./Scheduler_debug/timelineWangEDF",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
    # WorstCaseEDF.sketch("./Scheduler_debug/timelineWorstCaseEDF",start_t,end_t,lines_x=line_x,lines_x_titles=line_x_title)
    # AN.get_responsetime("./Scheduler/timelineAmin")

    plt.show()