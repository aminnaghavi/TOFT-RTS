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
            ind+=1

    return [val,APIpoints]

TS=TaskSet(n=6,Ubound=0.9,priorities='RM',Tmin=10,Tmax=100)
TS.tasks.sort(key=lambda x: x.deadline)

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
writeExel("EDFAPIs.xlsx",titles,APIsgraph)
