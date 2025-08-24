from Job import *
from itertools import count
import numpy as np
class NPTask:
    def __init__(self,id,period,wcet,priority,bcet=None,deadline=None,LastJobID=0,nplength=None) -> None:
        self.id=id
        self.period=period
        self.wcet=wcet
        self.bcet=bcet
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
    def __str__(self) -> str:
        return "tau"+str(self.id)+"("+"T="+str(self.period)+", D="+str(self.deadline)+", W="+str(self.wcet)+", P="+str(self.priority)+")"