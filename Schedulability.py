from TaskSet import TaskSet
import numpy as np
class Schedulability:
    def __init__(self,taskset) -> None:
        self.taskset=taskset
        self.tasks=taskset.tasks

    def checkSchedulabilityRM(self)->bool:
        for api in self.taskset.apis:
            if(api<0):
                return False
        return True

    def checkSchedulabilityAminRM(self)->bool:
        self.tasks.sort(key=lambda x: x.priority)
        chunks_wcet=[]
        for t in self.tasks:
            chunks_T = np.array(t.chunks).T.tolist()
            chunks_wcet.append([max(ch) for ch in chunks_T])
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                max_wcet = max(max(ch) for ch in chunks_wcet[i+1:])
            else:
                max_wcet = 0
            if(max_wcet>self.taskset.apis[self.tasks[i].id]):
                return False
        return True

    def checkSchedulabilityAminNPRM(self)->bool:
        self.tasks.sort(key=lambda x: x.priority)
        wcets=[t.wcet for t in self.tasks]+[0]
        for i in range(len(self.tasks)):
            max_wcet = max(wcets[i+1:])
            if(max_wcet>self.taskset.apis[self.tasks[i].id]):
                return False
        return True


    def checkSchedulabilityRodriguezNPRM(self):
        self.tasks.sort(key=lambda x: x.priority)
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                sum_wcet = sum([task.wcet for task in self.tasks[i+1:]])
            else:
                sum_wcet = 0
            if(sum_wcet>self.taskset.apis[self.tasks[i].id]):
                return False
        return True
    
    # Same as Non-Preemptive
    def checkSchedulabilityRodriguezRM(self):
        self.tasks.sort(key=lambda x: x.priority)
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                sum_wcet = sum([task.wcet for task in self.tasks[i+1:]])
            else:
                sum_wcet = 0
            if(sum_wcet>self.taskset.apis[self.tasks[i].id]):
                return False
        return True

    def checkSchedulabilityWangNPRM(self):
        self.tasks.sort(key=lambda x: x.priority)
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                sum_wcet = sum([task.wcet for task in self.tasks[i+1:]])
                sum_bcet = sum([task.bcet for task in self.tasks[i+1:]])
                max_bcet = max([task.bcet for task in self.tasks[i+1:]])
            else:
                sum_wcet = 0
                sum_bcet = 0
                max_bcet = 0
            if(sum_wcet-(sum_bcet-max_bcet)>self.taskset.apis[self.tasks[i].id]):
                return False
        return True


    def checkSchedulabilityWangRM(self,chwcetbcetratio=0.2):
        self.tasks.sort(key=lambda x: x.priority)
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                sum_wcet = sum([task.wcet for task in self.tasks[i+1:]])
                min_bcet_withoutlast=np.inf
                min_bcet_withoutlast_id=0
                for j in range(i+1,len(self.tasks)):
                    bcet_withoutlast=max(self.tasks[j].bcet-self.tasks[j].chunks[0][-1]*chwcetbcetratio,0)
                    if(bcet_withoutlast<min_bcet_withoutlast):
                        min_bcet_withoutlast=bcet_withoutlast
                        min_bcet_withoutlast_id=j
                sum_bcet=min_bcet_withoutlast
                for j in range(i+1,len(self.tasks)):
                    if(j!=min_bcet_withoutlast_id):
                        sum_bcet+=self.tasks[j].bcet
            else:
                sum_wcet = 0
                sum_bcet = 0
                
            if((sum_wcet-sum_bcet)>self.taskset.apis[self.tasks[i].id]):
                return False
        return True

    def checkSchedulabilityEDF(self)->bool:
        for api in self.taskset.apisEDF:
            if(api<0):
                return False
        return True

    def checkSchedulabilityAminEDF(self)->bool:
        self.tasks.sort(key=lambda x: x.deadline)
        chunks_wcet=[]
        for t in self.tasks:
            chunks_T = np.array(t.chunks).T.tolist()
            chunks_wcet.append([max(ch) for ch in chunks_T])
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                max_wcet = max(max(ch) for ch in chunks_wcet[i+1:])
            else:
                max_wcet = 0
            if(max_wcet>self.taskset.apisEDF[self.tasks[i].id]):
                return False
        return True
    
    def checkSchedulabilityAminNPEDF(self)->bool:
        self.tasks.sort(key=lambda x: x.deadline)
        wcets=[t.wcet for t in self.tasks]+[0]
        for i in range(len(self.tasks)):
            max_wcet = max(wcets[i+1:])
            if(max_wcet>self.taskset.apisEDF[self.tasks[i].id]):
                return False
        return True


    def checkSchedulabilityRodriguezNPEDF(self):
        self.tasks.sort(key=lambda x: x.deadline)
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                sum_wcet = sum(t.wcet for t in self.tasks[i+1:])
            else:
                sum_wcet = 0
            if(sum_wcet>self.taskset.apisEDF[self.tasks[i].id]):
                return False
        return True
    
    # Same as Preemptive
    def checkSchedulabilityRodriguezEDF(self):
        self.tasks.sort(key=lambda x: x.deadline)
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                sum_wcet = sum(t.wcet for t in self.tasks[i+1:])
            else:
                sum_wcet = 0
            if(sum_wcet>self.taskset.apisEDF[self.tasks[i].id]):
                return False
        return True
    
    def checkSchedulabilityWangNPEDF(self):
        self.tasks.sort(key=lambda x: x.deadline)
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                sum_wcet = sum(t.wcet for t in self.tasks[i+1:])
                sum_bcet = sum(t.bcet for t in self.tasks[i+1:])
                max_bcet = max(t.bcet for t in self.tasks[i+1:])
            else:
                sum_wcet = 0
                sum_bcet = 0
                max_bcet = 0
            if(sum_wcet-(sum_bcet-max_bcet)>self.taskset.apisEDF[self.tasks[i].id]):
                return False
        return True
    
    def checkSchedulabilityWangEDF(self,chwcetbcetratio=0.2):
        self.tasks.sort(key=lambda x: x.deadline)
        for i in range(len(self.tasks)):
            if (i<len(self.tasks)-1):
                sum_wcet = sum([task.wcet for task in self.tasks[i+1:]])
                min_bcet_withoutlast=np.inf
                min_bcet_withoutlast_id=0
                for j in range(i+1,len(self.tasks)):
                    bcet_withoutlast=max(self.tasks[j].bcet-self.tasks[j].chunks[0][-1]*chwcetbcetratio,0)
                    if(bcet_withoutlast<min_bcet_withoutlast):
                        min_bcet_withoutlast=bcet_withoutlast
                        min_bcet_withoutlast_id=j
                sum_bcet=min_bcet_withoutlast
                for j in range(i+1,len(self.tasks)):
                    if(j!=min_bcet_withoutlast_id):
                        sum_bcet+=self.tasks[j].bcet
            else:
                sum_wcet = 0
                sum_bcet = 0
                
            if((sum_wcet-sum_bcet)>self.taskset.apisEDF[self.tasks[i].id]):
                return False
        return True

    # def checkSchedulabilityAminEDF_Baruah(self)->bool:
    #     for t in self.tasks:
    #         ch_wcets = max(max(core_chunk) for core_chunk in t.chunks)
    #     for i in range(len(self.tasks)):
    #         if(ch_wcets[i].wcet>self.slacksEDF[i]):
    #             return False
    #     return True

    # def checkSchedulabilityRodriguezEDF_Baruah(self)->bool:
    #     wcets=[t.wcet for t in self.tasks]
    #     for i in range(0,len(self.tasks)):
    #         tempwcets=wcets[i]
    #         wcets[i]=0
    #         sum_wcet = sum(wcets)
    #         wcets[i]=tempwcets
    #         if(sum_wcet>self.taskset.apisEDF[i]):
    #             return False

    #     return True

    # def checkSchedulabilityWangEDF_Baruah(self)->bool:
    #     wcets=[t.wcet for t in self.tasks]
    #     bcets=[t.bcet for t in self.tasks]
    #     for i in range(0,len(self.tasks)):
    #         tempwcets=wcets[i]
    #         tempbcets=bcets[i]
    #         wcets[i]=0
    #         bcets[i]=0
    #         sum_wcet = sum(wcets)
    #         sum_bcet = sum(bcets)
    #         wcets[i]=tempwcets
    #         bcets[i]=tempbcets
    #         if(sum_wcet-sum_bcet>self.taskset.apisEDF[i]):
    #             return False
    #     return True
