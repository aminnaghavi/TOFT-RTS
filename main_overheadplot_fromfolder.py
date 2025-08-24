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

UVs=[0.9]
corenom=3
tasknum=100
samplenom=500
extra=False
cores=range(corenom)
folder_name='Results_for_Paper/Computational_Overhead/R07102023-005741/U0.9'
# titles=['CritixRM','CritixAttackRM','RodriguezRM','WangRM','DelayWcetRM','CritixEDF','CritixAttackEDF','RodriguezEDF','WangEDF','DelayWcetEDF']
# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
filename='LPIAgreementO'
outname="LPIAgreement"
# filenames=['AminResponseTimes','AminAttackResponseTimes','RodriguezResponseTimes','WangResponseTimes','DelayWCETResponseTimes','AminEDFResponseTimes','AminAttackEDFResponseTimes','RodriguezEDFResponseTimes','WangEDFResponseTimes','DelayWCETEDFResponseTimes']
overheads_data=[]
imminenttasksnum_data=[]
queuetasks_data=[]
taskschunks_data=[]
queuechunks_data=[]
readyhpjobs_data=[]
deletedjobs_data=[]
if extra:
    events_ddata=[]
    event_end_ddata=[]
for s in range(samplenom):
    print(s)
    subfolder="S"+str(s)
    
    analysis=Analysis()

    overheads,imminenttasksnum,queuetasks,taskschunks,queuechunks,readyhpjobs,deletedjobs=analysis.getOverheads(folder_name+"/"+subfolder+"/"+filename)
    queuetasks_data+=queuetasks
    imminenttasksnum_data+=imminenttasksnum
    overheads_data+=overheads
    taskschunks_data+=taskschunks
    queuechunks_data+=queuechunks
    # readyhpjobs_data+=readyhpjobs
    deletedjobs_data+=deletedjobs

print(len(overheads_data))
# data=[overheads_data,imminenttasksnum_data,queuetasks_data,taskschunks_data,queuechunks_data,readyhpjobs_data,deletedjobs_data]
# titles=['Overhead(ns)','Imminent Tasks','Moved Jobs','Searched Chunks','Moved Chunks','Ready HP Jobs','Deleted Jobs']
data=[overheads_data,imminenttasksnum_data,queuetasks_data,taskschunks_data,queuechunks_data,deletedjobs_data]
del(queuetasks_data)
del(imminenttasksnum_data)
del(overheads_data)
del(taskschunks_data)
del(queuechunks_data)
del(readyhpjobs_data)
del(deletedjobs_data)
titles=['Overhead(ns)','Imminent Tasks','Moved Jobs','Searched Chunks','Task Chunks','Deleted Jobs']
plot2=PlotAxes(data=data,titles=titles)
del(data)

# plot2.pda['Sum']=plot2.pda['Moved Jobs']+plot2.pda['Ready HP Jobs']
# precentileplot=PlotAxes(df=plot2.pda[plot2.pda['Overhead(ns)'] < plot2.pda['Overhead(ns)'].quantile(.995)])
if(filename=="LPISchedulingO"):
    plot2.pda['Sum']=plot2.pda['Imminent Tasks']+plot2.pda['Searched Chunks']+plot2.pda['Moved Jobs']
    plot2.printCountPlot(folder_name+'/'+outname+'Counts','Sum')
    plotnonzero=PlotAxes(df=plot2.findVals('Deleted Jobs',[0]))
    plotnonzero.printPrecentile(folder_name+'/'+outname+'_Precentile','Sum','Overhead(ns)',0.99)
else:
    plot2.pda['Sum1']=plot2.pda['Imminent Tasks']+plot2.pda['Moved Jobs']+plot2.pda['Searched Chunks']
    plot2.pda['Sum2']=plot2.pda['Imminent Tasks']+plot2.pda['Moved Jobs']+plot2.pda['Task Chunks']
    plot2.pda['Sum3']=plot2.pda['Imminent Tasks']+plot2.pda['Moved Jobs']
    plot2.printCountPlot(folder_name+'/'+outname+'Counts1','Sum1')
    plot2.printPrecentile(folder_name+'/'+outname+'_Precentile1',['Sum1'],'Overhead(ns)',0.99)
    plot2.filterByMAD(folder_name+'/'+outname+'_CUT',['Sum2'],'Overhead(ns)')
    plot2.printConfidenceInterval(folder_name+'/'+outname+'_Confidence2','Sum2','Overhead(ns)')
    plot2.printCountPlot(folder_name+'/'+outname+'Counts2','Sum2')
    plot2.printPrecentile(folder_name+'/'+outname+'_Precentile2',['Sum2'],'Overhead(ns)',0.99)
    plot2.printCountPlot(folder_name+'/'+outname+'Counts3','Sum3')
    plot2.printPrecentile(folder_name+'/'+outname+'_Precentile3',['Sum3'],'Overhead(ns)',0.99)
    # plot2.printPrecentile(folder_name+'/'+outname+'IT_Precentile','Imminent Tasks','Overhead(ns)',0.993)
    # plot2.printPrecentile(folder_name+'/'+outname+'MJ_Precentile','Moved Jobs','Overhead(ns)',0.99)
    plot2.printMean(folder_name+'/'+outname+'SUM_ITMean',['Sum2'],'Imminent Tasks')
    plot2.printMean(folder_name+'/'+outname+'SUM_MJMean',['Sum2'],'Moved Jobs')
    plot2.printMean(folder_name+'/'+outname+'SUM_TCMean',['Sum2'],'Task Chunks')
    # plot2.printMean(folder_name+'/'+outname+'IT_SCMean',['Imminent Tasks'],'Searched Chunks')
    # plot2.printMean(folder_name+'/'+outname+'IT_TCMean',['Imminent Tasks'],'Task Chunks')
    # plot2.printMean(folder_name+'/'+outname+'IT_MJMean',['Imminent Tasks'],'Moved Jobs')
