import csv
import random
from pyparsing import col
from Job import Job
from Task import Task
from TaskSet import TaskSet
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
import numpy as np
from distinctipy import distinctipy
from itertools import chain

def flatten(listOfLists):
    "Flatten one level of nesting"
    return chain.from_iterable(listOfLists)

def getDistinctColors(n): 
    colors = {k: [] for k in 'rgb'} 
    for i in range(n): 
        temp = {k: random.randint(0, 255) for k in 'rgb'} 
        for k in temp: 
            while 1: 
                c = temp[k] 
                t = set(j for j in range(c-25, c+25) if 0 <= j <= 255) 
                if t.intersection(colors[k]): 
                    temp[k] = random.randint(0, 255) 
                else: 
                    break 
            colors[k].append(temp[k]) 
    return[(colors['r'][i], colors['g'][i], colors['b'][i] ) for i in range(n)]

class Analysis:
    
    def __init__(self,TS=[],jobs=[],corenum=0,tasknum=0) -> None:
        self.colors=None
        self.response_times=[]
        self.timelines=[]
        # self.worstresponse_times=[]
        # self.averageresponse_times=[]
        self.TS=TS
        self.jobs=jobs
        self.corenum=corenum
        self.tasknum=tasknum
        
        if(TS!=[]):
            self.tasknum=len(TS.tasks)
        if(jobs!=[]):
            self.corenum=len(jobs[0][0].chunks)
            self.jobnum=[0 for i in range(self.corenum)]
            self.alljobnum=0


    def get_tasks(self,path) -> TaskSet:
        file = open(path+".csv","r")
        self.TS=TaskSet(tasks=[])
        prefix=8
        corenum=0
        if(file):
            tasks=[]
            csvreader = csv.reader(file)
            header = next(csvreader)
            for row in csvreader:
                if(row!=[]):
                    core_chunks=[]
                    chunks=[]
                    for i in range(prefix,len(row)):
                        if (row[i]=='_'):
                            core_chunks=[]
                            i=i+1
                            corenum=corenum+1
                            chunks.append(core_chunks)
                        core_chunks.append(int(row[i]))
                    chunks.append(core_chunks)

                    self.TS.tasks.append(Task(id=int(row[0]),period=int(row[1]),wcet=int(float(row[3])),chunks=chunks,priority=int(row[5]),bcet=int(row[4]),deadline=int(row[2])))
                    self.TS.apis.append(int(float(row[6])))
                    self.TS.apisEDF.append(int(float(row[7])))
        self.tasknum=len(self.TS.tasks)
        return self.TS

    def get_jobs(self,path):
        file = open(path+".csv","r")
        self.jobs=[[] for i in range(self.tasknum)]
        prefix=6
        if(file):
            csvreader = csv.reader(file)
            header = next(csvreader)
            for row in csvreader:
                if(row!=[]):
                    core_chunks=[]
                    chunks=[]
                    for i in range(prefix,len(row)):
                        if (row[i]=='_'):
                            core_chunks=[]
                            i=i+1
                            chunks.append(core_chunks)
                        core_chunks.append(int(row[i]))
                    chunks.append(core_chunks)
                    self.jobs[int(row[0])].append(Job(task=self.TS.tasks[int(row[0])],releasetime=int(row[3]),chunks=chunks,priority=int(row[2])))
        self.corenum=len(self.jobs[0][0].chunks)
        self.jobnum=[len(list(flatten(self.jobs))) for i in range(self.corenum)]
        self.alljobnum=len(list(flatten(self.jobs)))*self.corenum
        return self.jobs

    def get_responsetime_timeline(self,path):
        response_times=[[[ 0 for x in range(len(self.jobs[i]))] for i in range(self.tasknum)] for y in range(self.corenum)]
        self.timelines=[[] for i in range(self.corenum)]
        for i in range(self.corenum):
            self.jobnum[i]=0
            file = open(path+str(i)+".csv","r")
            if(file):
                csvreader = csv.reader(file)
                next(csvreader)
                for row in csvreader:
                    self.timelines[i].append(row)
                    if(row[5]=='e'):
                        response_times[i][int(row[2])][int(row[3])]=(int(row[1]) - self.jobs[int(row[2])][int(row[3])].releasetime)
                        self.jobnum[i]+=1
                        if (response_times[i][int(row[2])][int(row[3])]<0):
                            print("ERORORORORORORO");
                            print(response_times[i][int(row[2])][int(row[3])])
                            print(self.jobs[int(row[2])][int(row[3])])
                        # print(response_times[i][int(row[2])][int(row[3])])
                        # print(self.jobs[int(row[2])][int(row[3])])
            file.close()
        self.response_times=response_times
        self.alljobnum=sum(self.jobnum)
        return response_times

    def normalizeByDeadline(self):
        for c in range(self.corenum):
            for i in range(self.tasknum):
                self.response_times[c][i]=np.divide(self.response_times[c][i],self.TS.tasks[i].deadline).tolist()

    def normalizeByWCRT(self,WCRTs,pr=False):
        for c in range(self.corenum):
            for i in range(self.tasknum):
                self.response_times[c][i]=np.divide(self.response_times[c][i],WCRTs[c][i]).tolist()

    # def get_worstresponsetime(self):
    #     self.worstresponse_times=self.response_times[0]
    #     for i in range(self.tasknum):
    #         for j in range(len(self.response_times[0][i])):
    #             maxres=0
    #             for c in range(self.corenum):
    #                 maxres=max(maxres,self.response_times[c][i][j])
    #             self.worstresponse_times[i][j]=maxres
    #     return self.worstresponse_times


    def countDeadlineMisses(self,cores=None):
        if(cores==None):
            cores=range(self.corenum)
        num=0
        for c in cores:
            for i in  range(len(self.response_times[c])):
                for j in range(len(self.response_times[c][i])):
                    if(self.response_times[c][i][j] > self.TS.tasks[i].deadline):
                        num+=1
        return num


    # def countWcrtBetween(self,Rmin,Rmax):
    #     if (self.worstresponse_times==[]):
    #         self.get_worstresponsetime()
    #     num=0
    #     for taskres in self.worstresponse_times:
    #         for jobres in taskres:
    #             if(Rmin<jobres and jobres<=Rmax):
    #                 num+=1
    #     return num

    # def countRtBetween(self,Rmin,Rmax):
    #     if (self.worstresponse_times==[]):
    #         self.get_worstresponsetime()
    #     num=0
    #     for coreres in self.response_times:
    #         for taskres in coreres:
    #             for jobres in taskres:
    #                 if(Rmin<jobres and jobres<=Rmax):
    #                     num+=1
    #     return num

    # def get_averageresponsetime(self):
    #     self.averageresponse_times=self.response_times[0]
    #     for i in range(self.tasknum):
    #         for j in range(len(self.response_times[0][i])):
    #             resp=[]
    #             for c in range(self.corenum):
    #                 resp.append(self.response_times[c][i][j])
    #             resp.sort()
    #             self.averageresponse_times[i][j]=resp[int(self.corenum/2)]
    #     return self.averageresponse_times

    # def countAvrtBetween(self,Rmin,Rmax):
    #     if (self.averageresponse_times==[]):
    #         self.get_averageresponsetime()
    #     num=0
    #     for taskres in self.averageresponse_times:
    #         for jobres in taskres:
    #             if(Rmin<jobres and jobres<=Rmax):
    #                 num+=1
    #     return num
    def flattenResponseTime(self,cores=None):
        if(cores==None):
            cores=range(self.corenum)
        cores_res=[]
        for c in cores:
            cores_res+=self.response_times[c]
        return list(flatten(cores_res))
    def sketch(self,path,start_t=0,end_t=np.inf,guidshow=True,lines_x=[],lines_x_titles=[]):
        tasks_id=set()
        fig, ax = plt.subplots()
        width=0
        begining=0
        t_last=0
        r_time=0
        jobsthatweneed=[]
        if(self.colors==None):
            self.colors = distinctipy.get_colors(self.tasknum)
        ax.plot([start_t,start_t],[0,self.corenum*3])
        for i in range(self.corenum):
            file = open(path+str(i)+".csv","r")
            if(file):
                csvreader = csv.reader(file)
                header = next(csvreader)
                for row in csvreader:
                    if(int(row[1])>=start_t and int(row[1])<=end_t):
                        # if(row[5]=='t' and t_last==0):
                        #     r_time=int(row[0])
                        #     t_last=int(row[5])
                        #     continue
                        if(row[5]=='t'):
                            lines_x.append(int(row[0]))
                            lines_x_titles.append("J"+row[2]+","+row[3]+"("+row[4]+")")
                        else:
                            ax.add_patch(Rectangle((int(row[0]), i*3), int(row[1])-int(row[0]), 2,edgecolor = 'black',facecolor = self.colors[int(row[2])]))
                            plt.text(int(row[0])+(int(row[1])-int(row[0]))/3, i*3+1,"J"+row[2]+","+row[3]+"("+row[4]+")", fontsize=15)
                            tasks_id.add(int(row[2]))
                            width=max(width,int(row[1])-start_t)
                            if(i==2):
                                if(jobsthatweneed!=[] and jobsthatweneed[-1].task.id==int(row[2]) and jobsthatweneed[-1].jobID==int(row[3])):
                                    continue
                                else:
                                    jobsthatweneed.append(self.jobs[int(row[2])][int(row[3])])
            # for job in jobsthatweneed:
            #     print(job)
            #     wcrt=max(self.response_times[x][job.task.id][job.jobID] for x in range(self.corenum))
            #     print("responsetime = ",job.releasetime+wcrt)
            file.close()
        # if(t_last!=0):
        #     lines_x.append(t_last)
        #     lines_x_titles.append("t_last")    
        #     lines_x.append(r_time)
        #     lines_x_titles.append("r_time") 
        for i in range(len(lines_x)):
            plt.plot([lines_x[i],lines_x[i]], [0,self.corenum*3])
            plt.text(lines_x[i],0, lines_x_titles[i], fontsize=15)

        if(guidshow):
            x=0
            for id in tasks_id:
                ax.add_patch(Rectangle((start_t+(width/len(tasks_id))*x, self.corenum*3), (width/len(tasks_id))-1, 1,color=self.colors[id]))
                plt.text(start_t+(width/len(tasks_id))*x+(width/len(tasks_id))/3, self.corenum*3+0.5, "t"+str(id), fontsize=15)
                x+=1
            
        plt.title(path)

    def getOverheads(self,path):
        overheads=[]
        imminenttasksnum=[]
        queuetasks=[]
        taskchunks=[]
        queuechunks=[]
        readyhpjobs=[]
        deletedjobs=[]
        file = open(path+".csv","r")
        if(file):
            csvreader = csv.reader(file)
            next(csvreader)
            for row in csvreader:
                overheads.append(int(row[0]))
                imminenttasksnum.append(int(row[1]))
                queuetasks.append(int(row[2]))
                taskchunks.append(int(row[3]))
                queuechunks.append(int(row[4]))
                readyhpjobs.append(int(row[5]))
                deletedjobs.append(int(row[6]))
        return overheads,imminenttasksnum,queuetasks,taskchunks,queuechunks,readyhpjobs,deletedjobs

    def getCommunicationOverheads(self,path):
        overheads=[]
        file = open(path+".csv","r")
        if(file):
            csvreader = csv.reader(file)
            next(csvreader)
            for row in csvreader:
                overheads.append(int(row[0]))
        return overheads


    def printToFile(self,filename):
        titles=["tid","jid"]
        for ci in range(self.corenum):  
            titles.append("r"+str(ci))

        f = open(filename+".csv", 'w')
        writer = csv.writer(f)
        # write the header
        writer.writerow(titles)
        # write the data
        for ti in range(self.tasknum):
            for ji in range(len(self.jobs[ti])):
                values=[ti, ji]
                for ci in range(self.corenum):
                    values.append(self.response_times[ci][ti][ji])
                writer.writerow(values)
        f.close()

    
    def get_responsetime(self,filename):
        response_times=[[[] for i in range(self.tasknum)] for y in range(self.corenum)]
        for i in range(self.corenum):
            file = open(filename+".csv","r")
            if(file):
                csvreader = csv.reader(file)
                next(csvreader)
                ci=0
                aets=[]
                for row in csvreader:
                    if(row!=[]):  
                        for ci in range(self.corenum):
                            response_times[ci][int(row[0])].append(int(row[ci+2]))
        file.close()
        self.response_times=response_times
        return response_times
