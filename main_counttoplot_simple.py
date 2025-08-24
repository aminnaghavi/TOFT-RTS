from matplotlib.pyplot import plot


from Plot import *

u=0.9
binwidth=0.0001
xmin=0
xmax=2
# titles=['CritixRM','CritixAttackRM','RodriguezRM','WangRM','DelayWcetRM','CritixEDF','CritixAttackEDF','RodriguezEDF','WangEDF','DelayWcetEDF']

# colors=['b','orange','g','r']
# plts=['CritixRM','RodriguezRM','WangRM','DelayWcetRM']
# titles=['CritixRM','RodriguesRM','WangRM','DelayWcetRM']

plts=['CritixEDF','RodriguezEDF','WangEDF','DelayWcetEDF']
titles=['CritixEDF','RodriguesEDF','WangEDF','DelayWcetEDF']
colors=['dodgerblue','goldenrod','y','brown']

size=[8.5,6.5]
size=None

zorders=[4,2,1,3]
markers=['o','s','v','*']

markeverys=[133,175,154,50]
# markeverys=[20,35,26,33]
# markeverys=[3,3,1,3]
# titles=['RodriguesEDF','WangEDF','DelayWcetEDF','CritixEDF']

plot=PlotColumns(titles=plts)
plot.bins=np.arange(xmin,xmax,binwidth)
plot.getCountsFromFile(filename="Results_For_Paper/ResponseTime/Bench_5_3f2s_uniform/"+"Counts"+str(u)+".csv")
print(plot.counts)
plot.convertCountProbToPercent()
print(plot.counts)
plot.countplot(xlabel="Normalized Response Time",ylabel="Percentage of Executed Jobs",titles=titles,colors=colors,zorders=zorders,markers=markers,markeverys=markeverys,legendloc='upper right',size=size)
plot.show()
