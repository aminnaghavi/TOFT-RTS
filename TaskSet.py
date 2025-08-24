from asyncio import tasks
import math
from Task import *
from drs import *
import numpy as np
from functools import reduce
import csv
import random
import WCET

class TaskSet:
    def __init__(self,tasks=[],scheduler='FP',cnum=5) -> None:
        self.tasks=tasks
        if(tasks!=[]):
            self.apis=[0]*len(tasks)
            self.apisEDF=[0]*len(tasks)
            self.cnum=cnum
            self.U = self.getU()
            self.hp=self.getHP()
            self.getAllAPIs()
            self.getAllAPIsEDF()
        else:
            self.cnum=cnum
            self.U=0
            self.hp=0
            self.apis=[]
            self.apisEDF=[]
    def getU(self):
        self.U=sum (task.wcet/task.period for task in self.tasks)
        return self.U

    def generateSyntheticTasks(self,n,Ubound,priorities='Random',UmaxArray=None,UminArray=None,Tmin=100000,Tmax=10000000,Tstep=1000,bcetratio=0.2,implicit=True,calAPI=True,UtilMinGranularity=10,UtilMaxGranularity=10,regulator=1,wcetmin=1000,wcetmax=np.inf) -> None:
        self.tasks=[]
        self.apis=[0]*n
        self.apisEDF=[0]*n


        r=np.random.uniform(low=np.log(Tmin), high=np.log(Tmax+Tstep), size=n)
        periods = np.floor(np.exp(r)/Tstep)*Tstep

        if priorities=='Dynamic':
            priorities=[None]*n
        else:
            if priorities=='Random':
                random.shuffle(periods)
            elif priorities=='RM':
                periods=np.sort(periods)
            else:
                raise Exception('priorities')
            priorities=range(0,n)

        if UmaxArray!=None and UminArray!=None:
            utilizations = drs(n=n, sumu=Ubound,upper_constraints=UmaxArray,lower_constraints=UminArray)
        elif(UmaxArray!=None):
            utilizations = drs(n=n, sumu=Ubound,upper_constraints=UmaxArray)
        elif(UmaxArray!=None):
            utilizations = drs(n=n, sumu=Ubound,lower_constraints=UminArray)
        else:
            UminArray=[]
            UmaxArray=[]
            for period in periods:
                UminArray.append(max(wcetmin/period,(Ubound/n)/UtilMinGranularity))
                UmaxArray.append(min(wcetmax/period,(Ubound/n)*UtilMaxGranularity))
            utilizations = drs(n=n,sumu=Ubound,lower_constraints=UminArray,upper_constraints=UmaxArray)
        # print(utilizations)
        for util in utilizations:
            if(util<=0):
                # print("ERROR NEGATIVE UTILIZATION")
                return None
        # print(utilizations)

        self.U=0
        for i in range(0,n):
            period=int(periods[i]*regulator)
            wcet = max(int(utilizations[i]*period),1) #max(round(utilizations[i]*period),1)
            bcet = max(1,int(bcetratio*wcet)) #max(1,round(bcetratio*wcet))
            self.U+=wcet/period
            if(self.U>1):
                print("couldn't make feasible tasks!")
            self.tasks.append(Task(
                period=period,
                wcet = wcet,
                bcet = bcet,
                priority=priorities[i],
                id=i,
            ))
        self.hp=self.getHP()
        self.getAllAPIs()
        self.getAllAPIsEDF()

    def generateSyntheticTasksByWcet(self,n,Ubound,priorities='Random',UmaxArray=None,UminArray=None,Cmin=1000,Cmax=1000000,bcetratio=0.2,implicit=True,calAPI=True,UtilMinGranularity=None,UtilMaxGranularity=None,regulator=1,prmincmaxratio=2,prmaxcmaxratio=None,adjustperiods=True,adjustingprimes=[2,3,5]) -> None:
        self.tasks=[]
        self.apis=[0]*n
        self.apisEDF=[0]*n

        wcets=np.random.randint(Cmin, Cmax, size=n)


        Cmax=max(wcets)
        Cmin=min(wcets)

        if(prmaxcmaxratio):
            Prmax=Cmax*prmaxcmaxratio
        else:
            Prmax=np.inf

        if(prmincmaxratio!=None):
            Prmin=int(prmincmaxratio*Cmax)
        else:
            Prmin=1

        if UmaxArray!=None and UminArray!=None:
            utilizations = drs(n=n, sumu=Ubound,upper_constraints=UmaxArray,lower_constraints=UminArray)
        elif(UmaxArray!=None):
            utilizations = drs(n=n, sumu=Ubound,upper_constraints=UmaxArray)
        elif(UmaxArray!=None):
            utilizations = drs(n=n, sumu=Ubound,lower_constraints=UminArray)
        else:
            UmaxArray=[]
            UminArray=[]
            for i in range(n):
                wcet=wcets[i]
                u_lower=wcet/Prmax
                if(UtilMinGranularity!=None):
                    u_lower=max(u_lower,(Ubound/n)/UtilMinGranularity)
                u_upper=wcet/Prmin
                if(UtilMaxGranularity!=None):
                    u_lower=max(u_upper,(Ubound/n)*UtilMinGranularity)
                UminArray.append(u_lower)
                UmaxArray.append(u_upper)

            utilizations = drs(n=n,sumu=Ubound,lower_constraints=UminArray,upper_constraints=UmaxArray)
        # print(utilizations)
        for util in utilizations:
            if(util<=0):
                # print("ERROR NEGATIVE UTILIZATION")
                return None
        # print(utilizations)

        self.U=0
        for i in range(0,n):
            wcet = int(wcets[i]*regulator) #max(round(utilizations[i]*period),1)
            period=int(wcet/utilizations[i])
            bcet = max(1,int(bcetratio*wcet))
            if priorities=='Dynamic':
                priority=None
            elif priorities=='Random':
                priority=i
            self.U+=wcet/period
            if(self.U>1):
                print("couldn't make feasible tasks!")
            self.tasks.append(Task(
                period=period,
                wcet = wcet,
                bcet = bcet,
                priority=i,
                id=i,
            ))
        if(adjustperiods):
            self.adjustPeriods(primes=adjustingprimes,implicit=implicit)
        self.tasks.sort(key=lambda x: x.period, reverse=False)
        for i in range(0,n):
            self.tasks[i].id=i  
            if priorities=='RM':
                self.tasks[i].priority=i
        self.hp=self.getHP()
        self.getAllAPIs()
        self.getAllAPIsEDF()

    def generateTasksFromFile(self,n,Ubound,path,priorities='Random',Preemption=True,Cmin=0,Cmax=np.inf,MinChunk=None,MaxChunk=None,bcetratio=0.2,implicit=True,calAPI=True,UtilMinGranularity=None,UtilMaxGranularity=None, wcetnormalizefactor=1,adjustperiods=True,adjustingprimes=[2,3,5,7,11],regulator=1,Prmin=1,Prmax=np.inf,maxORave='max') -> None:
        #Regulating
        Cmin*=regulator
        Cmax*=regulator
        MinChunk*=regulator
        MaxChunk*=regulator
        Prmin*=regulator
        Prmax*=regulator
        #end of Regulating
        self.apis=[0]*n
        self.apisEDF=[0]*n
        self.tasks=[]
        titles,fwcets=WCET.getWCETs(path=path,scalemult=1000000,regulator=regulator,Cmin=Cmin,Cmax=Cmax)
        
        wcets=[random.choice(fwcets) for i in range(n)]

        Cmax=max(wcets)
        Cmin=min(wcets)

        if(wcetnormalizefactor!=1):
            wcets=[round(wcet/wcetnormalizefactor) for wcet in wcets]
            Cmin = round(Cmin/wcetnormalizefactor)
            Cmax = round(Cmax/wcetnormalizefactor)

        UmaxArray=[]
        UminArray=[]

        if(MaxChunk==None):
            MaxChunk=Cmax
        if(MinChunk==None):
            MinChunk=Cmin

        for i in range(n):
            wcet=wcets[i]
            u_lower=wcet/Prmax
            if(UtilMinGranularity):
                u_lower=max(u_lower,(Ubound/n)/UtilMinGranularity)
            u_upper=wcet/Prmin
            if(UtilMaxGranularity):
                u_upper=min(u_upper,(Ubound/n)*UtilMinGranularity)
            UminArray.append(u_lower)
            UmaxArray.append(u_upper)

        utilizations = drs(n=n, sumu=Ubound,upper_constraints=UmaxArray,lower_constraints=UminArray)

        # print(utilizations)
        for util in utilizations:
            if(util<=0):
                # print("ERROR NEGATIVE UTILIZATION")
                return None

        
        #end of for regulating numbers
        self.U=0
        for i in range(n):
            wcet=wcets[i]
            util=utilizations[i]
            # myumin=wcet/Prmin
            # myumax=wcet/Prmin      
            # candidates=[]
            # for u in utilizations:
            #     if(myumin<=u and u<=myumax):
            #         candidates.append(u)
            # if(candidates):
            #     util=random.choice(candidates)*regulator
            # else:
            #     print("Cannot find a utilization candidate!")
            #     self.tasks=[]
            #     return 0
            # print(candidates)
            period=int(wcet/util)
            # if(normalizeperiodsbycmin):
            #     digits=len(str(Cmin))
            #     period=(round(period/pow(10,digits-1)))*pow(10,digits-1)
            # if(normalizeperiodsbypmin):
            #     digits=len(str(Prmin))
            #     period=(round(period/pow(10,digits-1)))*pow(10,digits-1)
            # print(period)
            bcet = max(1,int(bcetratio*wcet))

            if(Preemption==True):
                if(math.ceil(wcet/MaxChunk)<math.floor(wcet/MinChunk)):
                    num = random.randint(math.ceil(wcet/MaxChunk),math.floor(wcet/MinChunk))
                else:
                    num = math.ceil(wcet/MaxChunk)
            else:
                num=1
            # print("num:",num,", wcet:",wcet)
            # print("MinChunk:",MinChunk," ,MaxChunk:",MaxChunk)
            chunks=[]
            # for i in range(1):#range(self.cnum):
            #     if(num==1):
            #         replica_chunks=[wcet]
            #     elif(num*MinChunk==wcet):
            #         replica_chunks=[math.ceil(MinChunk)]*num
            #     else:
            #         print(num)
            #         print(MaxChunk)
            #         print(MinChunk)
            #         replica_chunks = drs(n=num, sumu=wcet,upper_constraints=[MaxChunk]*num,lower_constraints=[MinChunk]*num)
            #         replica_chunks = [round(chunk) for chunk in replica_chunks]
            #         x=sum(replica_chunks)-wcet
            #         while(x>0):
            #             for j in reversed(range(num)):
            #                 if(replica_chunks[j]>MinChunk):
            #                     replica_chunks[j]-=1
            #                     x-=1
            #                     if(x==0):
            #                         break

            #         while(x<0):
            #             for j in reversed(range(num)):
            #                 if(replica_chunks[j]<MaxChunk):
            #                     replica_chunks[j]+=1
            #                     x+=1
            #                     if(x==0):
            #                         break
            rem_wcet=wcet
            replica_chunks=[]
            while(rem_wcet>=MinChunk):
                chunk_wcet=random.randint(MinChunk,min(MaxChunk,rem_wcet))
                rem_wcet-=chunk_wcet
                replica_chunks.append(chunk_wcet)
            
            if(rem_wcet>0):
                random_numbers = random.sample(range(0, len(replica_chunks)),len(replica_chunks))
                while(rem_wcet>0):
                    for rndid in random_numbers:
                        diff=min(MaxChunk-replica_chunks[rndid],rem_wcet)
                        if(diff>0):
                            replica_chunks[rndid]+=diff
                            rem_wcet-=diff
                        else:
                            replica_chunks[rndid]+=1
                            rem_wcet-=1
                        if(rem_wcet<=0):
                            break
                        
                

            #for debug:
            for i in range(0,self.cnum):
                chunks.append(replica_chunks)
            #end for debug
            self.U+=wcet/period
            # if(self.U>1):
            #     print("couldn't make feasible tasks!")
            self.tasks.append(Task(
                period=period,
                wcet = wcet,
                chunks = chunks,
                bcet = bcet,
                priority=i,
                id=i,
            ))
        if(adjustperiods):
            self.adjustPeriods(primes=adjustingprimes,implicit=implicit)
        
        self.tasks.sort(key=lambda x: x.period, reverse=False)
        for i in range(0,n):
            self.tasks[i].id=i  
            if priorities=='RM':
                self.tasks[i].priority=i
                # print(self.tasks[i])
        self.U = self.getU()
        self.hp=self.getHP()
        print("U=",self.U)
        print("HP=",self.hp)


    def updateTaskSpecs(self,WCEToverhead):
        for i in range(len(self.tasks)):
            self.tasks[i].wcet+=WCEToverhead
            self.tasks[i].chunks[0][0]+=WCEToverhead
        

    def generateLoopTasksFromFile(self,n,Ubound,path,priorities='Random',UmaxArray=None,UminArray=None,Cmin=1000,Cmax=1000000,bcetratio=0.2,implicit=True,calAPI=True,UtilMinGranularity=10,UtilMaxGranularity=10,wcetnormalizefactor=1,adjustperiods=True,adjustingprimes=[2,3,5],regulator=1,prmincmaxratio=2,prmaxcmaxratio=None) -> None:
        self.tasks=[]
        self.apis=[0]*n
        self.apisEDF=[0]*n
        
        if UmaxArray!=None and UminArray!=None:
            utilizations = drs(n=n, sumu=Ubound,upper_constraints=UmaxArray,lower_constraints=UminArray)
        elif(UmaxArray!=None):
            utilizations = drs(n=n, sumu=Ubound,upper_constraints=UmaxArray)
        elif(UmaxArray!=None):
            utilizations = drs(n=n, sumu=Ubound,lower_constraints=UminArray)
        else:
            # utilizations = drs(n=n,sumu=Ubound)
            UmaxArray=[(Ubound/n)*UtilMaxGranularity]*n
            UminArray=[(Ubound/n)/UtilMinGranularity]*n
            utilizations = drs(n=n,sumu=Ubound,lower_constraints=UminArray,upper_constraints=UmaxArray)
        # print(utilizations)
        for util in utilizations:
            if(util<=0):
                # print("ERROR NEGATIVE UTILIZATION")
                return None
        fwcets=[]
        file = open(path,"r")
        if(file):
            csvreader = csv.reader(file)
            header = next(csvreader)
            for row in csvreader:
                try:
                    if(float(row[1])>0):
                        fwcets.append(int(float(row[1])*1000000))
                except:
                    continue
        else:
            print("File does not exist")

        
        #regulating numbers
        umin=min(utilizations)
        umax=max(utilizations)


        if(prmaxcmaxratio):
            Prmax=Cmax*prmaxcmaxratio
        else:
            Prmax=int(Cmax/umin)
        # Prmin=int(Cmin/umax)
        if(prmincmaxratio!=None):
            Prmin=int(prmincmaxratio*Cmax)
        else:
            Prmin=1
        #end of for regulating numbers
        self.U=0
        minp=np.inf #TO DEBUG
        maxc=0 #TO DEBUG
        for i in range(0,n):
            mycmax=min(Cmax,round(Prmax*utilizations[i]))
            mycmin=max(Cmin,round(Prmin*utilizations[i]))
            destwcet=random.randint(mycmin,mycmax)    
            wcet=0
            while(wcet<destwcet):
                x=random.randint(0,len(fwcets)-1)
                if(fwcets[x]+wcet<destwcet):
                    wcet+=fwcets[x]
                elif(fwcets[x]+wcet<mycmax):
                    wcet+=fwcets[x]
                    break
                elif(wcet>mycmin):
                    break
            #Make the WCET
            period=int(wcet/utilizations[i])
            bcet = max(1,int(bcetratio*wcet))
            if priorities=='Dynamic':
                priority=None
            elif priorities=='Random':
                priority=i
            minp=min(period,minp) #TO DEBUG
            maxc=max(wcet,maxc) #TO DEBUG
            self.U+=wcet/period
            # if(self.U>1):
            #     print(self.U)
            #     print("couldn't make feasible tasks!")
            self.tasks.append(Task(
                period=period,
                wcet = wcet,
                bcet = bcet,
                priority=i,
                id=i,
            ))
        # print("********************",self.U,"*************************")
        # print(minp/maxc)
        if(adjustperiods):
            self.adjustPeriods(primes=adjustingprimes,implicit=implicit)
        
        self.tasks.sort(key=lambda x: x.period, reverse=False)
        for i in range(0,n):
            self.tasks[i].id=i  
            if priorities=='RM':
                self.tasks[i].priority=i
                # print(self.tasks[i])
        # print("previous hp:", self.getHP()," and U:",self.getU())
        self.U = self.getU()
        # print(self.U)
        self.hp=self.getHP()
        # print("new hp:", self.getHP()," and U:",self.getU())
        self.getAllAPIs()
        self.getAllAPIsEDF()
        # print("wcets")
        # print(wcets)
        # print("apis")
        # print(self.apis)
        # print("apisEDF")
        # print(self.apisEDF)


    def generateTasksByBenchWCET(self,n,Ubound,path,priorities='Random',Cmin=0,Cmax=np.inf,bcetratio=0.2,implicit=True,calAPI=True,UtilMinGranularity=10,UtilMaxGranularity=10, wcetnormalizefactor=1,adjustperiods=True,adjustingprimes=[2,3,5],regulator=1,prmincmaxratio=2,prmaxcmaxratio=None,maxORave='max') -> None:
        self.tasks=[]
        wcets=[]

        file = open(path,"r")
        if(maxORave=='max'):
            rowid=2
        else:
            rowid=1
        if(file):
            csvreader = csv.reader(file)
            header = next(csvreader)
            for row in csvreader:
                try:
                    wcet=int(float(row[rowid])*1000000)
                    if(wcet>0 and wcet>=Cmin and wcet<=Cmax):
                        wcets.append(wcet)
                except:
                    continue
            file.close()
        else:
            print("File does not exist")
        
        n=min(n,len(wcets))

        if(Cmax==None):
            Cmax=max(wcets)
        else:
            Cmax=min(Cmax,max(wcets))
        if(Cmin==None):
            Cmin=min(wcets)
        else:
            Cmin=max(Cmin,min(wcets))

        if(wcetnormalizefactor!=1):
            wcets=[round(wcet/wcetnormalizefactor) for wcet in wcets]
            Cmin = round(Cmin/wcetnormalizefactor)
            Cmax = round(Cmax/wcetnormalizefactor)

        if(prmaxcmaxratio):
            Prmax=Cmax*prmaxcmaxratio
        else:
            Prmax=np.inf

        if(prmincmaxratio!=None):
            Prmin=int(prmincmaxratio*Cmax)
        else:
            Prmin=1

        UmaxArray=[]
        UminArray=[]
        for i in range(n):
            wcet=wcets[i]
            UminArray.append(wcet/Prmax)
            UmaxArray.append(wcet/Prmin)

        utilizations = drs(n=n, sumu=Ubound,upper_constraints=UmaxArray,lower_constraints=UminArray)

        # print(utilizations)
        for util in utilizations:
            if(util<=0):
                # print("ERROR NEGATIVE UTILIZATION")
                return None

        
        #end of for regulating numbers
        self.U=0
        for i in range(n):
            wcet=wcets[i]
            util=utilizations[i]
            # myumin=wcet/Prmin
            # myumax=wcet/Prmin      
            # candidates=[]
            # for u in utilizations:
            #     if(myumin<=u and u<=myumax):
            #         candidates.append(u)
            # if(candidates):
            #     util=random.choice(candidates)*regulator
            # else:
            #     print("Cannot find a utilization candidate!")
            #     self.tasks=[]
            #     return 0
            # print(candidates)
            period=int(wcet/util)
            # if(normalizeperiodsbycmin):
            #     digits=len(str(Cmin))
            #     period=(round(period/pow(10,digits-1)))*pow(10,digits-1)
            # if(normalizeperiodsbypmin):
            #     digits=len(str(Prmin))
            #     period=(round(period/pow(10,digits-1)))*pow(10,digits-1)
            # print(period)
            bcet = max(1,int(bcetratio*wcet))
            if priorities=='Dynamic':
                priority=None
            elif priorities=='Random':
                priority=i
            self.U+=wcet/period
            # if(self.U>1):
            #     print("couldn't make feasible tasks!")
            self.tasks.append(Task(
                period=period,
                wcet = wcet,
                bcet = bcet,
                priority=i,
                id=i,
            ))
        if(adjustperiods):
            self.adjustPeriods(primes=adjustingprimes,implicit=implicit)
        
        self.tasks.sort(key=lambda x: x.period, reverse=False)
        for i in range(0,n):
            self.tasks[i].id=i  
            if priorities=='RM':
                self.tasks[i].priority=i
                # print(self.tasks[i])
        # print("previous hp:", self.getHP()," and U:",self.getU())
        self.U = self.getU()
        # print(self.U)
        self.hp=self.getHP()
        # print("new hp:", self.getHP()," and U:",self.getU())
        self.apis=[0]*n
        self.apisEDF=[0]*n
        self.getAllAPIs()
        self.getAllAPIsEDF()
        # print("wcets")
        # print(wcets)
        # print("apis")
        # print(self.apis)
        # print("apisEDF")
        # print(self.apisEDF)


    def adjustPeriods(self,primes=[2,3,5],implicit=True):
        maxperiod = max(self.tasks,key=lambda x:x.period).period
        # print("maxperiod:"+str(maxperiod))
        maxcloseperiod = np.inf
        # print(maxperiod)
        maxexps=[]
        allperiods=[]
        val=1
        for prime in primes:
            maxexps.append(math.ceil(math.log(maxperiod,prime)))
        # print(maxexps)
        exps=[0]*len(primes)
        dig=0
        while(1):
            val=1
            # print(exps)
            for i in range(len(primes)):
                val=val*(primes[i]**exps[i])
            if(val<maxcloseperiod):
                allperiods.append(val)
                if(val>maxperiod):
                    maxcloseperiod=val
            exps[0]+=1
            dig=0
            while(val>=maxcloseperiod):
                exps[dig]=0
                dig+=1
                if(dig<len(primes)):
                    exps[dig]+=1
                else:
                    break
                val=1
                for i in range(len(primes)):
                    val=val*(primes[i]**exps[i])
            if(dig>=len(primes)):
                break     
            while(exps[dig]>=maxexps[dig]):
                exps[dig]=0
                dig+=1
                if(dig<len(primes)):
                    exps[dig]+=1
                else:
                    break
            if(dig>=len(primes)):
                break
        allperiods.sort()

        for i in range(len(self.tasks)):
            j=0
            while allperiods[j]<=self.tasks[i].period:
                j+=1
            self.tasks[i].period=allperiods[j]
            if(implicit==True):
                self.tasks[i].deadline=self.tasks[i].period
        # self.getHP()
        # print(allperiods)


    def getCRBF(self,task,l):
        crbf=0
        for t in self.tasks:
            if t.priority<=task.priority:
                rbf=math.ceil(l/t.period)*t.wcet
                crbf+=rbf
        return crbf

    def getAPI(self,task):
        api=task.deadline-self.getCRBF(task,task.deadline)
        # if(api<=0):
        #     return api
        points=[]
        for t in self.tasks:
            if(t.priority<=task.priority):
                newpoints=[n*t.period for n in (range(1,math.ceil(task.deadline/t.period)))]
                points=list(set().union(points,newpoints))
        
        for l in points:
            api=max(api,l-self.getCRBF(task,l))
        return api


    def getAllAPIs(self):
        self.tasks.sort(key=lambda x: x.priority)
        for task in self.tasks:
            self.apis[task.id]=self.getAPI(task)
        # print(self.apis)
        return self.apis
    
    def getCRBFOverhead(self,task,l,overhead):
        crbf=0
        for t in self.tasks:
            if t.priority<=task.priority:
                rbf=math.ceil(l/t.period)*(t.wcet+overhead)
                crbf+=rbf
        return crbf

    def getAPIOverhead(self,task,overhead):
        api=task.deadline-self.getCRBFOverhead(task,task.deadline,overhead)
        # if(api<=0):
        #     return api
        points=[]
        for t in self.tasks:
            if(t.priority<=task.priority):
                newpoints=[n*t.period for n in (range(1,math.ceil(task.deadline/t.period)))]
                points=list(set().union(points,newpoints))
        
        for l in points:
            api=max(api,l-self.getCRBFOverhead(task,l,overhead))
        return api


    def getAllAPIsOverhead(self,overhead):
        self.tasks.sort(key=lambda x: x.priority)
        for task in self.tasks:
            self.apis[task.id]=self.getAPIOverhead(task,overhead)
        # print(self.apis)
        return self.apis

    def __str__(self) -> str:
        msg="TaskSet = {"
        for tau in self.tasks:
            msg += (tau.__str__() + ", ")
        msg+="}"
        return msg 
    def getBusyPeriod(self):
        Bp=0
        lm=0
        lm1=sum(task.wcet for task in self.tasks)
        lm1=2*lm1 #to consider maximum blocking
        while(lm1 !=lm):
            lm = lm1
            lm1 = sum(math.ceil(lm/task.period)*task.wcet for task in self.tasks)
        return lm

    # def getAllAPIsEDF_Baruah(self):
    #     #Baruah
    #     if(self.hp==0):
    #         self.hp=self.getHP()
    #     D=[task.deadline for task in self.tasks]
    #     flags=[0]*len(self.tasks)
    #     dmax=max(D)
    #     # BP=self.getBusyPeriod()
    #     if(self.U<1):
    #         Ts=min(self.hp,
    #         max(dmax,(1/(1-self.U))*sum((task.wcet/task.period)*(task.period-task.deadline) for task in self.tasks))
    #         )
    #     else:
    #         self.apisEDF=[-1]*len(self.tasks)
    #         self.slacksEDF=[-1]*len(self.tasks)
    #         return self.apisEDF
    #     # print(Ts)
    #     Dk=0
    #     slack=np.inf
    #     while(Dk<=Ts):
    #         x=np.argmin(D)
    #         Dk=D[x]
    #         slack=min(slack,Dk-self.getCDBF(Dk))
    #         if(slack<0):
    #             for i in range(0,len(self.tasks)):
    #                 self.slacksEDF[x]=-1
    #             self.apisEDF=[-1]*len(self.slacksEDF)
    #             return self.apisEDF
    #         if(flags[x]==0):
    #             flags[x]=1 #when for the first time absulote deadline becomes equal to our relative deadline
    #             self.slacksEDF[x]=slack
    #         D[x]=D[x]+self.tasks[x].period
    #     # apiEDF=min(self.slacksEDF)
    #     # self.apisEDF=[apiEDF for s in self.slacksEDF]
    #     #NEW APIEDF
    #     for i in range(len(self.tasks)-1):
    #         self.apisEDF[i]=min(self.slacksEDF[i+1:])
    #     self.apisEDF[-1]=self.tasks[-1].deadline-self.tasks[-1].wcet
    #     #End of NEW APIEDF
    #     return self.apisEDF


    def getAllAPIsEDF(self):
        #Buttazo
        self.apisEDF=[0]*len(self.tasks)
        if(self.hp==0):
            self.hp=self.getHP()
        D=[task.deadline for task in self.tasks]
        flags=[0]*len(self.tasks)
        dmax=max(D)
        # BP=self.getBusyPeriod()
        if(self.U<1):
            Ts=min(self.hp,
            max(dmax,(1/(1-self.U))*sum((task.wcet/task.period)*(task.period-task.deadline) for task in self.tasks))
            )
        else:
            return self.apisEDF
        D.append(Ts)
        # print(Ts)
        x=0
        Dk=D[0]
        slack=np.inf
        while(True):
            if(slack<0):
                for i in range(0,len(self.tasks)):
                    self.apisEDF[x]=-1
                return self.apisEDF
            if(x>0 and flags[x-1]==0):
                flags[x-1]=1 #when for the first time absulote deadline becomes equal to our relative deadline
                self.apisEDF[x-1]=slack
                slack=Dk-self.getCDBF(Dk)
                if(x>=len(self.tasks)):
                    break
            else:
                slack=min(slack,Dk-self.getCDBF(Dk))
            D[x]=D[x]+self.tasks[x].period
            x=np.argmin(D)
            Dk=D[x]
        return self.apisEDF



    def getDBFOverhead(self,task,l,overhead):
        dbf = max(0,(math.floor((l-task.deadline)/task.period)+1)*task.wcet)+(l/task.period)*overhead
        return dbf

    def getCDBFOverhead(self,l,overhead):
        cdbf=0
        for task in self.tasks:
            cdbf=cdbf+self.getDBFOverhead(task,l,overhead)
        return cdbf


    def getAllAPIsEDFOverhead(self,overhead):
        #Buttazo
        self.apisEDF=[0]*len(self.tasks)
        if(self.hp==0):
            self.hp=self.getHP()
        D=[task.deadline for task in self.tasks]
        flags=[0]*len(self.tasks)
        dmax=max(D)
        # BP=self.getBusyPeriod()
        if(self.U<1):
            Ts=min(self.hp,
            max(dmax,(1/(1-self.U))*sum(((task.wcet+overhead)/task.period)*(task.period-task.deadline) for task in self.tasks))
            )
        else:
            return self.apisEDF
        
        D.append(Ts)
        # print(Ts)
        x=0
        Dk=D[0]
        slack=np.inf
        while(True):
            if(slack<0):
                for i in range(0,len(self.tasks)):
                    self.apisEDF[i]=-1
                return self.apisEDF
            if(x>0 and flags[x-1]==0):
                flags[x-1]=1 #when for the first time absulote deadline becomes equal to our relative deadline
                self.apisEDF[x-1]=slack
                slack=Dk-self.getCDBFOverhead(Dk,overhead)
                if(x>=len(self.tasks)):
                    break
            else:
                slack=min(slack,Dk-self.getCDBFOverhead(Dk,overhead))
            D[x]=D[x]+self.tasks[x].period
            x=np.argmin(D)
            Dk=D[x]
        return self.apisEDF

        
    '''
    def getAPIEDF(self,task=[]):
        
        for t in self.tasks:
            newpoints=[n*t.period for n in (range(1,int(self.hp/t.period)))]
            points=list(set().union(points,newpoints))
        points.sort()
        if(task!=[]):
            ib=next(x[0] for x in enumerate(points) if x[1] >= task.deadline)#find the id of an element bigger than task.dealine
            points=points[ib:]

        # print(points)

        api=float('inf')
        # print("task(",str(task.id),")")
        for l in points:
            api=min(api,l-self.getCDBF(l))
        return api
    '''

    def getDBF(self,task,l):
        dbf = max(0,(math.floor((l-task.deadline)/task.period)+1)*task.wcet)
        return dbf

    def getCDBF(self,l):
        cdbf=0
        for task in self.tasks:
            cdbf=cdbf+self.getDBF(task,l)
        return cdbf

    def getHP(self):
        lcm=1
        for task in self.tasks:
            lcm = lcm*task.period//math.gcd(lcm,task.period)
        self.hp=lcm
        return lcm

    def printToFile(self,filename):
        titles=["id","period","deadline","wcet","bcet","priority","apiRM","apiEDF","chunk_bounds"]
        f = open(filename+".csv", 'w')
        writer = csv.writer(f)
        # write the header
        writer.writerow(titles)
        # write the data
        for task in self.tasks:
            values=[task.id, task.period, task.deadline, task.wcet, task.bcet, task.priority,self.apis[task.id],self.apisEDF[task.id]]


            for chunk_core_upperbound in task.chunks:
                for chunk in chunk_core_upperbound:
                    values.append(chunk)
                values.append('_')
            values.pop()
            # for chunk in chunk_lowerbounds:
            #     values.append(chunk)

            writer.writerow(values)
        f.close()