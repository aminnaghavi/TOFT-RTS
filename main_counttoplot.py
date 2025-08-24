from matplotlib.pyplot import plot


from Plot import *

UVs=[0.9]
xtitles=['CritixRM','CritixFaultyRM','RodriguesRM','WangRM','WCETRM','WCRTRM','CritixEDF','CritixFaultyEDF','RodriguesEDF','WangEDF','WCETEDF','WCRTEDF']
plot=MultiPlot(plottitles=UVs,xtitles=xtitles)
plot.getCountsFromFile(filename="Results_For_Paper/ResponseTime/0.2_RPI_5_5n/"+"Counts")
print(plot.counts)
plot.heatmapplot()
plot.show()