from random import sample
from datetime import datetime
from numpy import Infinity
from EventGenerator import EventGenerator
from Schedulability import Schedulability
import subprocess
from Analysis import Analysis
from TaskSet import *
from excel import *
import sys
import matplotlib.pyplot as plt
from itertools import chain
import seaborn as sns
import numpy as np
import pandas as pd
from Plot import *
from gem5_getoverhead import *

UVs=[0.9]
corenom=3
samplenom=1
tasknom=100
NRT=np.arange(0.0,2.01,0.01)
minnumjobs=1
release_probability=1
prmincmaxratio=2
folder_name='./Scheduler_release_efficient/'
file_name='SchedulingOAmin'
AET_mius=[0,0.4,1] # 0 is bcet 1 is wcet
AET_Sigmas=[0,0.3,0] #0 is narrow 1 is wide

Cmin=100
Cmax=1000000
bcetratio=0.2

u=UVs[0]
# Creating dataset
overheads_data=[]
imminenttasksnum_data=[]
readyjobsnum_data=[]

Amin=Analysis()
readyjobsnum,imminenttasksnum,overheads=Amin.getSchedulingOverheads(folder_name+file_name)

overheads_data=overheads_data+overheads
imminenttasksnum_data=imminenttasksnum_data+imminenttasksnum
readyjobsnum_data=readyjobsnum + readyjobsnum_data

data=[overheads_data,imminenttasksnum_data,readyjobsnum_data]
print(len(overheads_data))
print(len(imminenttasksnum_data))
print(len(readyjobsnum_data))
titles2=['Overhead(ns)','Imminent tasks','Ready jobs']
plot2=PlotAxes(data,titles2)
# plot2.scatterplotXY('Ready jobs','Overhead')
# plot2.scatterplotXY('Imminent tasks','Overhead')
plot2.countplot('Ready jobs')
plot2.stripplot('Ready jobs','Overhead(ns)',samplenom=10000)
xticks=5
# yticks=200
plot2.boxplot('Ready jobs','Overhead(ns)',xticks=xticks)
plot2.boxplot('Imminent tasks','Overhead(ns)',xticks=xticks)
plot2.stripplot('Imminent tasks','Overhead(ns)',samplenom=10000)
plot2.heatmap('Imminent tasks','Overhead(ns)',samplenom=1000)
# plot2.scatterplot3D('Ready jobs',"Imminent tasks",'Overhead(ns)',samplenom=1000)
# plot2.surfaceplot3D('Ready jobs',"Imminent tasks",'Overhead(ns)',samplenom=10000)
# plot2.heatmapplotMean('Ready jobs','Imminent tasks','Overhead(ns)')
# plot2.surfaceplotMean3D('Ready jobs','Imminent tasks','Overhead(ns)')
# plot2.barplotMean3D('Ready jobs',"Imminent tasks",'Overhead(ns)')

plot2.show()

plot3=PlotColumns(data,titles2)
plot3.getCounts()