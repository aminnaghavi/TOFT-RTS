import pandas as pd
import matplotlib.pyplot as plt
from Plot import *


plot=PlotRow(filename="Results_For_Paper/AcceptanceRatio/100_bench_fine_1m_100m/AcceptanceRatio.xlsx")
plts=["Amin","Rodriguez","Wang"]
pltlbls=["ThisworkRM","RodriguesRM","WangRM"]
colors=['b','g','r']
# plts=["AminEDF","RodriguezEDF","WangEDF"]
# pltlbls=["ThisworkEDF","RodriguesEDF","WangEDF"]
# colors=['c','y','m']
markers=['o','s','v']
markevery=10
linestyles=[]
plot.plot(plts=plts,pltlbls=pltlbls,xlabel="Ubound",ylabel=True,colors=colors,legend=True,ticksfont=15,labelsfont=25,paramsfont=15,markers=markers,markevery=markevery)
plot.show()