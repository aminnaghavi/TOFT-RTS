from Job import *
from itertools import count
import numpy as np
class System:
    def __init__(tasks,jobs,replicanom) -> None:
        self.tasks=tasks
        self.jobs=jobs
        self.replicanom=replicanom
    def printToFile(self,filename):
        titles=["id","period","deadline","wcet","bcet","priority"]
        f = open(filename, 'w')
        writer = csv.writer(f)
        # write the header
        writer.writerow(titles)
        # write the data
        for task in self.tasks:
            values=[task.id, task.period, task.deadline, task.wcet, task.bcet, task.priority]
            writer.writerow(values)
        f.close()