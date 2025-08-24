import numpy as np
class Job:
    def actualExe(self,wcet) -> int:
        return np.random.randint(1,self.wcet)
    def __init__(self,task,releasetime,chunks,id=-1,priority=None) -> None:
        self.task=task
        if(id!=-1):
            self.jobID=id
        else:
            self.jobID=task.LastJobID
        task.LastJobID+=1
        self.chunks=chunks
        self.releasetime=releasetime
        self.deadline=self.releasetime+task.deadline
        if(priority==None):
            if (task.priority!=0):
                self.priority=task.priority
            else:
                self.priority=self.deadline #for EDF
        else:
            self.priority=priority
    
    def __str__(self) -> str:
        return "Job"+str(self.task.id)+","+str(self.jobID)+"(R="+str(self.releasetime)+", D="+str(self.deadline)+", W="+str(self.task.wcet)+", P="+str(self.priority)+")"+", Chunks="+str(self.chunks)