import numpy as np
from Job import *
from drs import *
import csv
import random
import math

class EventGenerator:
    def __init__(self,tasks,cnum=1,scheduler='FP') -> None:
        self.scheduler=scheduler
        self.tasks=tasks
        self.cnum=cnum
        self.jobnum=0
        self.jobs=[[] for i in range(len(tasks))]
        #Randomly generate some jobs
    def randomAET(self,task,AETdist='random',minaet=None,maxaet=None,mius=None,sigmas=None):
        if(minaet==None):
            minaet_val=[task.bcet]*self.cnum
        else:
            minaet_val=[math.ceil(val*task.wcet) for val in minaet]
        if(maxaet==None):
            maxaet_val=[task.wcet]*self.cnum
        else:
            maxaet_val=[math.ceil(val*task.wcet) for val in maxaet]
        aet=[0]*self.cnum
        if(AETdist=='random'):
            for i in range(self.cnum):
                aet[i]=random.randint(minaet_val[i],maxaet_val[i])
        if(AETdist=='normal'):
            if (mius==None):
                mius=[0.5]*self.cnum
            if(sigmas==None):
                sigmas=[0.5]*self.cnum
            for i in range(self.cnum):
                miu=minaet+mius[i]*(maxaet_val-minaet_val)
                sigma=(maxaet_val-minaet_val)*sigmas[i]
                aet[i]=round(np.random.normal(miu,sigma)) #we should change it maybe
                aet[i]=min(max(aet[i],minaet_val),task.wcet)
        return aet
    
    def randomChunks(self,task,AETs):
        chunks=[]
        sum_chunk=0
        chunks_num=len(task.chunks[0])
        # print("*************************************************************")
        # print(len(task.chunks[0]))
        # print(task.chunks)
        # print(AETs)
        for c in range(self.cnum):
            if(AETs[c]==task.wcet):
                replica_chunks=task.chunks[c]
            elif(chunks_num==1):
                replica_chunks=[AETs[c]]
            else:
                replica_chunks=[0]*len(task.chunks[c])
                remaining=AETs[c]
                while(remaining>0):
                    for i in range(len(task.chunks[c])):
                        if(remaining<=0):
                            break
                        if(task.chunks[c][i]-replica_chunks[i]<=0):
                            continue
                        ch_aet=random.randint(0,min(remaining,task.chunks[c][i]-replica_chunks[i]))
                        remaining-=ch_aet
                        replica_chunks[i]+=ch_aet
                        

                # DRS
                # replica_chunks=drs(n=chunks_num, sumu=AETs[c],upper_constraints=task.chunks[c],lower_constraints=[0]*chunks_num)
                # replica_chunks = [math.floor(chunk) for chunk in replica_chunks]
                # x=sum(replica_chunks)-AETs[c]
                # while(x<0):
                #     for j in reversed(range(chunks_num)):
                #         if(replica_chunks[j]<task.chunks[c][j]):
                #             replica_chunks[j]+=1
                #             x+=1
                #             if(x==0):
                #                 break
            chunks.append(replica_chunks)
        return chunks
    
    def makeJob(self,task,releasetime,priority=None,AETdist='random',minaet=None,maxaet=None,mius=None,sigmas=None) -> Job:
        if priority==None:
            if self.scheduler=='EDF':
                priority=releasetime+task.deadline
            else:
                priority=task.priority
            AETs=self.randomAET(task,AETdist=AETdist,minaet=minaet,maxaet=maxaet,mius=mius,sigmas=sigmas)
        return Job(
            task=task,
            releasetime=releasetime,
            chunks=self.randomChunks(task,AETs),
            priority=priority)

    # def generateRandomJobs(self,task,probability,begintime,endtime,mius=[],sigmas=[]):
    #     jobs=[]
    #     releasetimes=[]
    #     periodms=task.period
    #     # periodms=math.ceil(task.period/mysconfig.REGULATOR)
    #     jobnom=math.ceil(probability*((endtime-begintime)/periodms))
    #     r=np.random.randint(begintime,endtime)
    #     releasetimes.append(r)
    #     availables=list(range(begintime,r-periodms))+list(range(r+periodms,endtime))
        
    #     for i in range(1,jobnom):
    #         if(len(availables)==0):
    #             break;
    #         rid=np.random.randint(0,len(availables))
    #         r=availables[rid]
    #         releasetimes.append(r)
    #         availables.pop(rid)
    #         for i in range(1,periodms):
    #             if (rid-i>=0 and availables[rid-i]<r-periodms):
    #                 availables.pop(rid-i)
    #             if (rid+i<len(availables) and availables[rid+i]<r+periodms):
    #                 availables.pop(rid+i)
    #     releasetimes.sort()
    #     for r in releasetimes:
    #         jobs.append(self.makeJob(task,r,mius=mius,sigmas=sigmas))
    #     return jobs

    def ranks(self,sample):
        """
        Return the ranks of each element in an integer sample.
        """
        indices = sorted(range(len(sample)), key=lambda i: sample[i])
        return sorted(indices, key=lambda i: indices[i])

    def sample_with_minimum_distance(self,n=40, k=4, d=10):
        """
        Sample of k elements from range(n), with a minimum distance d.
        """
        sample = random.sample(range(n-(k-1)*(d-1)), k)
        return [s + (d-1)*r for s, r in zip(sample, self.ranks(sample))]

    def generateRandomJobs(self,task,probability,begintime,endtime,AETdist,minaet=None,maxaet=None,mius=None,sigmas=None):
        jobnom=math.ceil(probability*((endtime-begintime)/task.period))
        releasetimes=self.sample_with_minimum_distance(n=endtime,k=jobnom,d=task.period)
        releasetimes.sort()
        # print(releasetimes)
        # print(len(releasetimes))
        jobs=[]
        i=0
        for r in releasetimes:
            jobs.append(self.makeJob(task,r,AETdist=AETdist,minaet=minaet,maxaet=maxaet,mius=mius,sigmas=sigmas))
            i=i+1
        return jobs

    def generateAllRandomJobs(self,begintime=0,endtime=10,probabilities=0.6,mius=[],sigmas=[],minaet=None,maxaet=None):
        if isinstance(probabilities,int):
            probabilities=[probabilities]*len(self.tasks)
        elif len(probabilities)<len(self.tasks):
            probabilities=probabilities+[0.6]*(len(self.tasks)-len(probabilities))
        i=0
        for task in self.tasks:
            self.jobs[task.id]=self.generateRandomJobs(task,probability=probabilities[i],begintime=begintime,endtime=endtime,mius=mius,sigmas=sigmas,minaet=minaet,maxaet=maxaet)
            self.jobnum=self.jobnum+len(self.jobs[task.id])
            i=i+1
        return self.jobs

    def __str__(self) -> str:
        s=''
        for task in self.tasks:
            s+= str([job.__str__() for job in self.jobs[task.id]])+','
        return s


    def generateAllRandomJobsbyNumber(self,number,probabilities=0.6,AETdist='random',minaet=None,maxaet=None,mius=None,sigmas=None):
        if isinstance(probabilities,int):
            probabilities=[probabilities]*len(self.tasks)
        elif len(probabilities)<len(self.tasks):
            probabilities=probabilities+[0.6]*(len(self.tasks)-len(probabilities))
        lcm=1
        for task in self.tasks:
            lcm = lcm*task.period//math.gcd(lcm,task.period)
        
        alljobsnom=0
        for task in self.tasks:
            alljobsnom+=int((lcm/task.period)*probabilities[task.id])
        
        timespan=math.ceil(number*(lcm/alljobsnom))
        
        if isinstance(probabilities,int):
            probabilities=[probabilities]*len(self.tasks)
        elif len(probabilities)<len(self.tasks):
            probabilities=probabilities+[0.6]*(len(self.tasks)-len(probabilities))
        i=0
        alljobs=[]
        for task in self.tasks:
            alljobs+=self.generateRandomJobs(task,probability=probabilities[i],begintime=0,endtime=timespan,AETdist=AETdist,minaet=minaet,maxaet=maxaet,mius=mius,sigmas=sigmas)
            i=i+1
        alljobs.sort(key=lambda x: x.releasetime, reverse=False)
        alljobs=alljobs[:number]

        for job in alljobs:
            self.jobs[job.task.id].append(job)
            self.jobnum+=1
        
        return self.jobs
    def __str__(self) -> str:
        s=''
        for task in self.tasks:
            s+= str([job.__str__() for job in self.jobs[task.id]])+','
        return s


    # def printToFile(self,filename):
    #     f = open(filename, "w")
    #     f.writelines(["TID ","JID ","P ","R ","WCET ","AET ","D\n"])
    #     for job in self.jobs:
    #         f.writelines([
    #             str(job.task.id),
    #             str(job.jobID),
    #             str(job.priority),
    #             str(job.releasetime),
    #             str(job.ret),
    #             str(job.deadline)
    #             ])
    #     f.close()
        
    def printToFile(self,filename):
        titles=["taskid","jobid","priority","releasetime","wcet","deadline"]
        titles.append("chunks")
        f = open(filename+".csv", 'w')
        writer = csv.writer(f)
        # write the header
        writer.writerow(titles)
        # write the data
        for task in self.tasks:
            for job in self.jobs[task.id]:
                values=[job.task.id,job.jobID,job.priority,job.releasetime,job.task.wcet,job.deadline]
                for c in range(self.cnum):
                    for chunk in job.chunks[c]:
                        values.append(chunk)
                    if(c<self.cnum-1):
                        values.append('_')
                writer.writerow(values)
        f.close()

