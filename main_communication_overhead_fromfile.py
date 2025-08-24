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

corenom=3
folder_name='./Results_For_Paper/Overhead/Communication/RPI_V4_3c_100000s/'
file_name='overhead'
# Creating dataset
s=0
overheads_data=[]
imminenttasksnum_data=[]
readyjobsnum_data=[]

Amin=Analysis()

for i in range(corenom):
    overheads_data+=Amin.getCommunicationOverheads(folder_name+file_name+str(i))

data=[overheads_data]
print(len(overheads_data))
titles2=['Overhead(ns)']
plot2=PlotAxes(data,titles2)
# plot2.scatterplotXY('Ready jobs','Overhead')
# plot2.scatterplotXY('Imminent tasks','Overhead')

plot2.boxplotrow(x_col='Overhead(ns)')

plot2.show()

plot3=PlotColumns(data,titles2)
plot3.getCounts()