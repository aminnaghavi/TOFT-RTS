from Job import *
from itertools import count
import numpy as np
class Task:
    def __init__(self,id,period,wcet,chunks,priority,bcet=None,deadline=None,LastJobID=0,nplength=None) -> None:
        self.id=id
        self.period=period
        self.wcet=wcet
        self.bcet=bcet
        self.chunks=chunks
        self.priority=priority
        if deadline==None:
            self.deadline=period
        else:
            self.deadline=deadline
        self.LastJobID=LastJobID
        if nplength==None:
            self.nplength=wcet
        else:
            self.nplength=nplength
    # def chunkBounds(self):
    #     corenum=len(self.chunks)
    #     chunks_num=len(self.chunks[0])
    #     chunk_upperbounds=[0 for i in range(chunks_num)]
    #     chunk_lowerbounds=[np.inf for i in range(chunks_num)]
    #     for c in range(corenum):
    #         val=0
    #         for i in range(chunks_num):
    #             val=self.chunks[c][i]+val
    #             chunk_lowerbounds[i]=int(min(chunk_lowerbounds[i],val))
    #             chunk_upperbounds[i]=int(max(chunk_upperbounds[i],val))
    #         chunks_updiff=[chunk_upperbounds[0]]
    #         chunks_lodiff=[chunk_lowerbounds[0]]
    #         for i in range(1,chunks_num):
    #             chunks_updiff.append(chunk_upperbounds[i]-chunk_upperbounds[i-1])
    #             chunks_lodiff.append(chunk_lowerbounds[i]-chunk_lowerbounds[i-1])
    #     return chunks_lodiff,chunks_updiff
    def __str__(self) -> str:
        return "tau"+str(self.id)+"("+"T="+str(self.period)+", D="+str(self.deadline)+", W="+str(self.wcet)+", MC="+str(self.chunks)+", P="+str(self.priority)+")"