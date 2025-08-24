from TaskSet import *
from excel import *

def getVal(TS):
    api=float('inf')
    # print(task)
    APIpoints=[0]*(len(TS.tasks)+1)
    val=[0]*(TS.hp+1)
    TS.tasks.sort(key=lambda x: x.deadline, reverse=True)
    minslack=float('inf')
    ind=0
    for l in reversed(range(0,TS.hp+1)):

        val[l]=l-TS.getCDBF(l)
        if(val[l]<=minslack):
            minslack=val[l]
            minslackl=l
        if l==TS.tasks[ind].deadline:
            APIpoints[TS.tasks[ind].id]=minslackl
            if(ind+1<len(TS.tasks)):
                ind+=1

    return [val,APIpoints]

tasks0=Task(0,10,2,1)
tasks1=Task(1,19,4,2)
tasks2=Task(2,21,5,3)
tasks3=Task(3,30,3,4)
tasks4=Task(4,40,2,5)
tasks=[tasks0, tasks1, tasks2, tasks3, tasks4]


TS=TaskSet(tasks=tasks)

# vals=list()
# for task in TS.tasks:
#     vals.append(getVal(task,TS))
values=getVal(TS)
slacks=values[0]
apipoints=values[1]

APIsgraph=[slacks]
titles=["val"]
for i in range(len(TS.tasks)):
    APInew=[0]*(TS.hp+1)
    APInew[apipoints[i]]=slacks[apipoints[i]]
    APIsgraph.append(APInew)
    titles.append("API"+str(i))

print(TS)
print(TS.apisEDF)
#writeExel("EDFAPIs.xlsx",titles,APIsgraph)
