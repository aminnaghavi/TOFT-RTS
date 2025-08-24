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

UVs=[0.9] # list of total utilizations\
corenom=3 # number of nodes
tasknum=100 # number of tasks\
samplenom=500 # number of task sets\
cores=range(corenom) # list of cores to analyse\
folder_name='Results_for_Paper/Computational_Overhead/R07102023-005741/U0.9' # the folder of the overhead results
filename='LPISchedulingO' # the name of the overhead result files to analyse
outname="LPIScheduling" # the name of the output of the script
# titles=['CritixRM','CritixAttackRM','RodriguezRM','WangRM','DelayWcetRM','CritixEDF','CritixAttackEDF','RodriguezEDF','WangEDF','DelayWcetEDF']
# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']

# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
extra=False
overheads_data=[]
imminenttasksnum_data=[]
queuetasks_data=[]
searchedchunks_data=[]
queuechunks_data=[]
readyhpjobs_data=[]
deletedjobs_data=[]
sum_data=[]

data=[[],[],[],[],[]]
titles=['Overhead(ns)','Imminent Tasks','Moved Jobs','Searched Chunks','Task Chunks','Deleted Jobs']
plottemp=PlotAxes(data=data,titles=titles)
vc=plottemp.getCounts(col='Imminent Tasks')

data2=[[],[],[],[],[]]
titles2=['Sum','Imminent Tasks','Moved Jobs','Task Chunks','Overhead(ns)']
plot2=PlotAxes(data=data2,titles=titles2)

if extra:
    events_ddata=[]
    event_end_ddata=[]
for s in range(samplenom):
    print(s)
    subfolder="S"+str(s)
    
    analysis=Analysis()

    overheads,imminenttasksnum,queuetasks,searchedchunks,queuechunks,readyhpjobs,deletedjobs=analysis.getOverheads(folder_name+"/"+subfolder+"/"+filename)
    data=[overheads,imminenttasksnum,queuetasks,searchedchunks,queuechunks,deletedjobs]
    plottemp=PlotAxes(data=data,titles=titles)
    plottemp = PlotAxes(df=plottemp.pda[(plottemp.pda['Task Chunks'] != 0) | (plottemp.pda['Imminent Tasks'] != 0) | (plottemp.pda['Moved Jobs'] != 0)])
    # plottemp.pda['Sum']=plottemp.pda['Imminent Tasks']+plottemp.pda['Moved Jobs']+plottemp.pda['Task Chunks']
    plottemp.pda['Sum']=plottemp.pda['Imminent Tasks']+plottemp.pda['Task Chunks']

    vc_add=plottemp.getCounts(col='Sum',normalize=False)
    vc=vc.add(vc_add, fill_value=0)

    # plottemp=PlotAxes(df=plottemp.findVals('Deleted Jobs',[0]))
    plot2.pda=pd.concat([plot2.pda,plottemp.pda[['Sum','Imminent Tasks','Moved Jobs','Task Chunks','Overhead(ns)']].copy()])
    

print(len(overheads_data))
# data=[overheads_data,imminenttasksnum_data,queuetasks_data,searchedchunks_data,queuechunks_data,readyhpjobs_data,deletedjobs_data]
# titles=['Overhead(ns)','Imminent Tasks','Moved Jobs','Searched Chunks','Moved Chunks','Ready HP Jobs','Deleted Jobs']
del(queuetasks_data)
del(imminenttasksnum_data)
del(overheads_data)
del(searchedchunks_data)
del(queuechunks_data)
del(readyhpjobs_data)
del(deletedjobs_data)
del(data)

# plot2.pda['Sum']=plot2.pda['Moved Jobs']+plot2.pda['Ready HP Jobs']
# precentileplot=PlotAxes(df=plot2.pda[plot2.pda['Overhead(ns)'] < plot2.pda['Overhead(ns)'].quantile(.995)])
if(filename=="LPISchedulingO"):
    vc.to_excel(folder_name+'/'+outname+'Counts'+'.xlsx')
    plot2.printPrecentile(folder_name+'/'+outname+'_Precentile','Sum','Overhead(ns)',0.99)
    plot2.printMean(folder_name+'/'+outname+'SUM_ITMean','Sum','Imminent Tasks')
    plot2.printMean(folder_name+'/'+outname+'SUM_MJMean','Sum','Moved Jobs')
    plot2.printMean(folder_name+'/'+outname+'SUM_TCMean','Sum','Task Chunks')
    plot2.printMean(folder_name+'/'+outname+'TC_MeanIT','Task Chunks','Imminent Tasks')
    plot2.printMean(folder_name+'/'+outname+'IT_MeanTC','Imminent Tasks','Task Chunks')
    plot2.printPrecentile(folder_name+'/'+outname+'IT_Precentile','Imminent Tasks','Overhead(ns)',0.99)
else:
    plot2.printCountPlot(folder_name+'/'+outname+'_Counts','Sum')
    plot2.printPrecentile(folder_name+'/'+outname+'_Precentile','Sum','Overhead(ns)',0.99)
