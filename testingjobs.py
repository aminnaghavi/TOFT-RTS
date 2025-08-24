from Analysis import Analysis

A=Analysis()
A.get_tasks("Scheduler_attack/tasks.csv")
A.get_jobs("Scheduler_attack/jobs.csv")
tasks=A.TS.tasks
jobs=A.jobs
for i in range(A.tasknum):
    for j in range(len(jobs[i])-1):
        print(jobs[i][j+1].releasetime,' ',jobs[i][j].releasetime,' ',tasks[i].period)
        if(jobs[i][j+1].releasetime-jobs[i][j].releasetime<tasks[i].period):
            print("ERRORR")
            exit()