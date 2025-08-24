from locale import normalize
from pydoc import describe
from random import sample
from matplotlib import projections
import pandas as pd
import seaborn as sns
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker 
import math
import numpy as np
from excel import *
from matplotlib.colors import BoundaryNorm, ListedColormap
from matplotlib.ticker import ScalarFormatter


        
class PlotColumns:
    def __init__(self,data=[],titles=[],pda=[],counts=[]) -> None:
        self.data=data
        self.titles=titles
        if(not len(pda)):
            datadict={}
            for i in range(len(data)):
                datadict[titles[i]]=data[i]
            self.pda=pd.DataFrame(datadict)
        else:
            self.pda=pda
        self.counts=counts
        self.bins=[]

    def getCountsFromFile(self,filename):
        self.counts=pd.read_csv(filename)
        return self.counts

    def getCounts(self,samplenom=None,binwidth=0.02,xmin=0,xmax=2,normalize=True):
        self.bins=np.arange(xmin,xmax,binwidth)
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda            
        self.counts = pd.DataFrame()
        for col in sampledata.columns:            
            self.counts[col]=sampledata[col].value_counts(bins=self.bins,normalize=normalize).sort_index()
        return self.counts

    def normalizeCounts(self):
        for title in self.titles:
            self.counts[title]=self.counts[title]/self.counts[title].sum()

    def convertCountProbToPercent(self):
        for title in self.titles:
            self.counts[title]=self.counts[title].mul(100)
    
    def printCounts(self,filename):
        self.counts.to_csv(filename+".csv")

    def boxplot(self,samplenom=None,xmin=None,xmax=None,yticks=None):
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        flierprops = dict(markerfacecolor='g', markersize=1,
                    linestyle='none', markeredgecolor='r')
        bp = sns.boxplot(x="variable", y="value",data=sampledata.melt(),sym='+',flierprops=flierprops)
        ax.set_xticks(range(len(self.titles)))
        ax.set_xticklabels(self.titles)
        ax.set_xticks(range(len(self.titles)))
        if(yticks!=None):
            ax.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(xmax):
            plt.ylim(xmin, xmax)
        



    def histplot(self,samplenom=None,binwidth=0.01,ymin=None,ymax=None,yticks=None,linewidth=2):
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        my_colors = ['#d4ffde','#99E600','#E4FF00','#FFF000', '#FFEA00','#FFD800', '#FFA200', '#F36802','#FF0000','#D60000','darkred']
        my_cmap = ListedColormap(my_colors)
        bounds = [0,0.01, 0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1]
        my_norm = BoundaryNorm(bounds, ncolors=len(my_colors))
        fig,ax = plt.subplots()
        df=sampledata.melt()
        fig=sns.histplot(df,
        x="variable",y="value",
        binwidth=binwidth,
        # ec='white',#Show borders between bins
        # linestyle='dashed',
        # linewidth=linewidth,
        cmap=my_cmap,
        hue_norm=my_norm,
        stat="probability",#
        cbar=True)
        # for i in range(sampledata.shape[1]+1):
        #     ax.axvline(i, color='white', lw=linewidth)
        if(yticks!=None):
            fig.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(ymax):
            plt.ylim(ymin, ymax)


    def heatmapplot(self,yticks_freq=4,linewidth=2,anot=True,percent=False,title="Ubound = 0.9"):
        fig,ax = plt.subplots() 
        cbar_ax = fig.add_axes([.91, .3, .01, .4])
        my_colors = ['white','#d4ffde','#99E600','#E4FF00','#FFF000', '#FFEA00','#FFD800', '#FFA200', '#F36802','#FF0000','#D60000','darkred']
        my_cmap = ListedColormap(my_colors)
        bounds = [0,0.0000000000001,0.01, 0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1]
        my_norm = BoundaryNorm(bounds, ncolors=len(my_colors))
        # yticks = np.linspace(0, len(bins) - 1, 20, dtype=np.int)
        grid_kws = {"height_ratios": (.9, .025), "hspace": .1}

        hm=sns.heatmap(data=self.counts,
                    ax=ax,
                    cbar_ax=cbar_ax,
                    cmap=my_cmap,
                    norm=my_norm,
                    annot=anot,
                    fmt='.1g',
                    yticklabels = yticks_freq,
                    annot_kws={"fontsize":4},
                    cbar=True)
        ax.set_xlabel('Methods', fontsize = 15) # x-axis label with fontsize 15
        ax.set_ylabel('Response Times', fontsize = 15) # y-axis label with fontsize 15
        cbar_ax.set_ylabel('Percentage of the executed jobs', rotation=270)
        ax.set_title(title)
        for i in range(self.counts.shape[1]+1):
            ax.axvline(i, color='white', lw=linewidth)

        colorbar = ax.collections[0].colorbar
        colorbar.set_ticks([(b0+b1)/2 for b0, b1 in zip(bounds[:-1], bounds[1:])])
        if(percent==True):
            ticklbl=['0%','(0%-'+str(int(bounds[2]*100))+'%]']
            for i in range(2,len(bounds)-1):
                ticklbl.append('('+str(int(bounds[i]*100))+"%-"+str(int(bounds[i+1]*100))+'%]')
        else:
            ticklbl=['0','(0-'+str(bounds[2])+']']
            for i in range(2,len(bounds)-1):
                ticklbl.append('('+str(bounds[i])+"-"+str(bounds[i+1])+']')
        colorbar.set_ticklabels(ticklbl)

        ax.invert_yaxis()


    def scatterplot(self,samplenom=None,ymin=None,ymax=None,yticks=None):
        i=0
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        for col in sampledata:
            fig = sns.scatterplot(x=i,y=sampledata[col],x_bins=self.titles, sizes=(20, 200), hue_norm=(0, 7), legend="full")
            i+=1
        fig.set_xticks(range(len(self.titles)))
        fig.set_xticklabels(self.titles)
        if(yticks!=None):
            fig.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(ymax):
            plt.ylim(ymin, ymax)

    def violinplot(self,samplenom=None,ymin=None,ymax=None,yticks=0.05):
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        ax=sns.violinplot(data=sampledata,cut=0)
        ax.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        # plt.scatter(pda)

        if(ymax):
            plt.ylim(ymin, ymax)
        # plt.legend(titles)
        # Creating plot
        # show plot

    def stripplot(self,samplenom=None,ymin=None,ymax=None,yticks=0.05):
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        sns.stripplot(data=sampledata,jitter=0.4)
        ax.yaxis.set_major_locator(ticker.MultipleLocator(yticks))

        if(ymax):
            plt.ylim(ymin, ymax)

    def densityplot(self,samplenom=None,xmin=None,xmax=None,xticks=0.05,fill=False):
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        sns.displot(sampledata, kind="kde", fill=fill,cut=0,common_norm=False)

        # ax.xaxis.set_major_locator(ticker.MultipleLocator(xticks))
    
    def stepplot(self,samplenom=None,type="step",xmin=None,xmax=None,binwidth=0.01,fill=False,kde=False):
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        sns.histplot(
        sampledata, binwidth=binwidth,element=type, fill=fill,common_norm=False,kde=kde,
        stat="probability"
        )
        if(xmax):
            plt.xlim(xmin, xmax)

    def countplot(self,samplenom=None,binwidth=0.02,ymin=0,ymax=2,normalize=True,xticks=None,xlabel='Response Time',ylabel='Percentage',titles=[],colors=None,zorders=None,markers=None,markeverys=None,legendloc=None,size=None):
        # if(isempty(self.counts)):
        #     self.getCounts(samplenom=None,binwidth=binwidth,ymin=ymin,ymax=ymax,normalize=normalize)
        fig = plt.figure()
        ax = plt.axes()
        for i in range(len(self.titles)):
            if(colors!=None):
                color=colors[i]
            else:
                color=None
            if(zorders!=None):
                zorder=zorders[i]
            else:
                zorder=None
            if(markers!=None):
                marker=markers[i]
            else:
                marker=None
            if(markeverys!=None):
                markevery=markeverys[i]
            else:
                markevery=None
          
            plt.plot(self.bins[:-1],self.counts[self.titles[i]],label=titles[i],zorder=zorder,color=color,marker=marker,markevery=markevery)
        plt.rcParams.update({'font.size': 12})
        if(xticks!=None):
            ax.xaxis.set_major_locator(ticker.MultipleLocator(xticks))
        plt.xticks(fontsize=12)
        plt.yticks(fontsize=12)
        plt.xlabel(xlabel, fontsize=15)
        plt.ylabel(ylabel, fontsize=15)
        formatter = ScalarFormatter()
        formatter.set_scientific(False)
        ax.yaxis.set_major_formatter(formatter)
        ax.xaxis.set_major_formatter(formatter)
        if(size!=None):
            fig.set_figwidth(size[0])
            fig.set_figheight(size[1])
        if(legendloc!=None):
            plt.rcParams.update({'legend.loc': legendloc})
        ax.legend()

    def scatterplot(self,samplenom=None,ymin=None,ymax=None,yticks=None):
        i=0
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        for col in sampledata:
            fig = sns.scatterplot(x=i,y=sampledata[col],x_bins=self.titles, sizes=(20, 200), hue_norm=(0, 7), legend="full")
            i+=1
        fig.set_xticks(range(len(self.titles)))
        fig.set_xticklabels(self.titles)
        if(yticks!=None):
            fig.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(ymax):
            plt.ylim(ymin, ymax)

    def show(self):
        plt.show()
class PlotAxes:
    def __init__(self,data=[],titles=[],df=pd.DataFrame()) -> None:
        if(not df.empty):
            print(df)
            self.pda=df
        else:
            self.data=data
            self.titles=titles
            datadict={}
            for i in range(len(data)):
                datadict[titles[i]]=data[i]
            self.pda=pd.DataFrame(datadict)
    def removeVals(self,column_name,vals):
        newpda=self.pda[~self.pda[column_name].isin(vals)]
        return newpda

    def findVals(self,column_name,vals):
        newpda=self.pda[self.pda[column_name].isin(vals)]
        return newpda

    def removeDataFrame(self,dfr):
        pdn=self.pda[~self.pda.isin(dfr)].dropna()
        return pdn

    def printToFile(self,filename):
        self.pda.to_csv(filename+".csv")

    def getConfidenceInterval(self,column,value,pivot='mean'):
        ci95_hi = []
        ci95_lo = []
        stats = self.pda.groupby([column])[value].agg([pivot, 'count', 'std'])
        for i in stats.index:
            m, c, s = stats.loc[i]
            ci95_hi.append(m + (np.float64(1.96*s)/math.sqrt(c)))
            ci95_lo.append(m - (np.float64(1.96*s)/math.sqrt(c)))
        return stats.index.tolist(),ci95_lo,stats[pivot].tolist(),ci95_hi

    def plotConfidenceInterval(self,column,value,label='',pivot='mean',new=True):
        indexes,lowconf,mean,highconf=self.getConfidenceInterval('Imminent tasks','Overhead(ns)',pivot)
        if(new):
            fig, ax = plt.subplots()
        plt.plot(indexes,lowconf,label=label+' Lower bound')
        plt.plot(indexes,mean,label=label+' '+pivot)
        plt.plot(indexes,highconf,label=label+' Higher bound')
        plt.xlabel(column, fontsize=25)
        plt.ylabel(value, fontsize=25)
    
    def printConfidenceInterval(self,path,column='Imminent tasks',value='Overhead(ns)',label='',pivot='mean',notes=""):
        indexes,lowconf,mean,highconf=self.getConfidenceInterval(column,value,pivot)
        writeExelByRow(path,[column,"lower bound","mean","upper bound"],[indexes,lowconf,mean,highconf],notes=notes)

    def getMinAveMax(self,column,value,func):
        stats = self.pda.groupby([column])[value].agg([func])
        return stats.index.tolist(),stats[func].tolist()

    def plotMinAveMax(self,column,value,funcs=['min','mean','max'],labels=None,new=True):
        if(new):
            fig, ax = plt.subplots()
        if(labels==None):
            labels=funcs
        for i in range(len(funcs)):
            indexes,vals=self.getMinAveMax(column,value,funcs[i])
            plt.plot(indexes,vals,label=labels[i])
            plt.legend()
        plt.xlabel(column, fontsize=25)
        plt.ylabel(value, fontsize=25)

    # def getValueCount(self,x_col,val_col,vals):
    #     counts=[0]*(max(self.pda[x_col].unique())+1)
    #     for val in self.pda[x_col].unique():
    #         counts[val]=len(self.pda.loc[(self.pda[x_col]==val) & (self.pda[val_col].isin(vals))])
    #     return counts

    # def plotValueCount(self,x_col,val_col,vals,label=None,new=True):
    #     counts=self.getValueCount(x_col,val_col,vals)
    #     if(new):
    #         fig, ax = plt.subplots()
    #     plt.plot(range(len(counts)),counts,label=label)
    #     plt.legend()


    def getPrecentile(self,columns,value,precentile):
        stats = self.pda.groupby(columns)[value].quantile(precentile).reset_index()
        return stats

    def printPrecentile(self,path,columns=['Imminent tasks'],value='Overhead(ns)',precentile=0.95,notes=""):
        stats=self.getPrecentile(columns,value,precentile)
        stats.to_excel(path+".xlsx",index=False)
    def filterByMAD(self, path, column, value,n=10000):
        max_overhead_per_sum = self.pda.groupby(column)[value].apply(lambda x: x.sample(n=min(n, len(x)),replace=False).quantile(0.99))

        max_overhead_df = max_overhead_per_sum.reset_index()

        # Save the DataFrame to an Excel file
        max_overhead_df.to_excel(path+".xlsx", index=False)
        # stats = self.pda.groupby(column)[value].apply(lambda x: x.nlargest(n).iloc[-1]).reset_index()
        # stats.to_excel(path+".xlsx",index=False)
    # def filterByMAD(self, path, column, value):
    #     grouped_median = self.pda.groupby(column)[value].median().reset_index()
    #     grouped_mad = self.pda.groupby(column)[value].apply(lambda x: (x - x.median()).abs().median()).reset_index()

    #     # Define the threshold multiplier (e.g., 10 times MAD)
    #     threshold_multiplier = 10

    #     # Calculate the threshold value
    #     threshold_values = grouped_median[value] + threshold_multiplier * grouped_mad[value]
    #     print(grouped_median[column])
    #     # Create a DataFrame
    #     threshold_df = pd.DataFrame({column: grouped_median[column], 'Threshold_Value': threshold_values})

    #     # Set 'column' as index
    #     threshold_df.set_index(column, inplace=True)

    #     # Merge threshold_value with self.pda
    #     merged_pda = pd.merge(self.pda, threshold_value, on=column, how='left')

    #     print (threshold_value)
    #     # Apply the filter to remove outliers
    #     self.pda = self.pda.merge(threshold_value, on=column)
    #     self.pda = self.pda[self.pda[value + '_x'] <= self.pda[value + '_y']]

    #     # Calculate the maximum value of the filtered DataFrame
    #     stats = self.pda.groupby(column)[value + '_x'].quantile(0.99).reset_index()
    #     stats.to_excel(path + ".xlsx", index=False)
    
    def getMean(self,columns,value):
        stats = self.pda.groupby(columns)[value].mean().reset_index()
        return stats

    def printMean(self,path,columns,value):
        stats=self.getMean(columns,value)
        stats.to_excel(path+".xlsx",index=False)

    def printPrecentileBunch(self,path,columns=[],value='',precentile=0.95,notes=""):
        stats = self.pda.groupby(columns)[value].quantile(precentile)
        return stats.index.tolist(),list(stats.iloc[:])

    def plotValueCountBar(self,x_col,val_col,vals,new=True,shift=0,width=1):
        counts=self.getValueCount(x_col,val_col,vals)
        if(new):
            fig, ax = plt.subplots()
        x=np.arange(len(counts))
        plt.bar(x+shift,counts,width)

    def getCounts(self,col,samplenom=None,normalize=True):
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        counts=sampledata[col].value_counts(normalize=normalize).sort_index()
        return counts

    def countplot(self,col,samplenom=None,xlabel=None,ylable="counts",normalize=False,new=True,kind='bar',label='',right=False,mixlegends=False):
        
        if(new):
            fig, ax2 = plt.subplots()
        else:
            ax1=plt.gca()
            if(right):
                ax2 = ax1.twinx()
            else:
                ax2=ax1
        counts=self.getCounts(col,samplenom,normalize)
        if(xlabel==None):
            xlabel=col
        counts.plot(kind=kind,xlabel=col,ylabel=ylable,label=label)
        formatter = ScalarFormatter()
        formatter.set_scientific(False)
        ax2.yaxis.set_major_formatter(formatter)
        if(mixlegends==True):
            lines=[]
            for ax in plt.gcf().axes:
                lines+=ax.get_lines()
            ind=0
            for line in lines:
                line.set_color("C"+str(ind))
                ind+=1
            lines_labels = [l.get_label() for l in lines]
            ax2.legend(lines, lines_labels, loc='right')
        
        # plt.legend(loc=0)
        # plt.hist(x=counts.iloc[:, 0], y=counts.iloc[:])

    def printCountPlot(self,path,col,samplenom=None,normalize=False):
        counts=self.getCounts(col,samplenom,normalize)
        counts.to_excel(path+'.xlsx')

    def getMean3cols(self,col1,col2,col3,samplenom=None):
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda   
        groupeddata=sampledata.groupby([col1,col2],as_index=False)[col3].mean()
        return groupeddata

    def heatmapplotMean(self,col1,col2,col3,smaplenom=None):
        groupeddata=self.getMean3cols(col1,col2,col3,smaplenom)
        fig,ax = plt.subplots()
        heatmap_data = pd.pivot_table(groupeddata, values=col3, index=[col1], columns=col2)
        hm=sns.heatmap(heatmap_data)
        hm.invert_yaxis()

    def scatterplot(self,x_col,y_col,samplenom=None,ymin=None,ymax=None,yticks=None):
        i=0
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        fig = sns.scatterplot(x=sampledata[x_col],y=sampledata[y_col], sizes=(20, 200), hue_norm=(0, 7), legend="full")
        if(yticks!=None):
            fig.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(ymax):
            plt.ylim(ymin, ymax)


    def stripplot(self,x_col,y_col,samplenom=None,ymin=None,ymax=None,yticks=None):
        i=0
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        fig = sns.stripplot(x=sampledata[x_col],y=sampledata[y_col], jitter=0.4)
        if(yticks!=None):
            fig.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(ymax):
            plt.ylim(ymin, ymax)

    def surfaceplot3D(self,x_col,y_col,z_col,samplenom=None,ymin=None,ymax=None,yticks=None):
        i=0
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        axes=plt.axes(projection="3d")
        fig = axes.plot_trisurf(sampledata[x_col],sampledata[y_col], sampledata[z_col],linewidth=0,antialiased=False)
        axes.set_xlabel(x_col)
        axes.set_ylabel(y_col)
        axes.set_zlabel(z_col)
        if(yticks!=None):
            fig.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(ymax):
            plt.ylim(ymin, ymax)

    def surfaceplotMean3D(self,x_col,y_col,z_col,samplenom=None,ymin=None,ymax=None,yticks=None):
        grouped_data=self.getMean3cols(x_col,y_col,z_col)
        fig,ax = plt.subplots()
        axes=plt.axes(projection="3d")
        fig = axes.plot_trisurf(grouped_data[x_col],grouped_data[y_col], grouped_data[z_col],linewidth=0,antialiased=False)
        axes.set_xlabel(x_col)
        axes.set_ylabel(y_col)
        axes.set_zlabel(z_col)
        if(yticks!=None):
            fig.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(ymax):
            plt.ylim(ymin, ymax)

    def barplotMean3D(self,x_col,y_col,z_col,samplenom=None,ymin=None,ymax=None,yticks=None):
        grouped_data=self.getMean3cols(x_col,y_col,z_col)
        fig,ax = plt.subplots()
        axes=plt.axes(projection="3d")
        zpos = np.zeros(len(grouped_data))
        dx = 0.25*np.ones_like(zpos)
        dy = dx.copy()
        dz= grouped_data[z_col]
        fig = axes.bar3d(grouped_data[x_col],grouped_data[y_col],zpos,dx,dy,dz)
        axes.set_xlabel(x_col)
        axes.set_ylabel(y_col)
        axes.set_zlabel(z_col)
        if(yticks!=None):
            fig.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(ymax):
            plt.ylim(ymin, ymax)

    def scatterplot3D(self,x_col,y_col,z_col,samplenom=None,ymin=None,ymax=None,yticks=None):
        i=0
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        axes=plt.axes(projection="3d")
        fig = axes.scatter3D(xs=sampledata[x_col],ys=sampledata[y_col], zs=sampledata[z_col])
        axes.set_xlabel(x_col)
        axes.set_ylabel(y_col)
        axes.set_zlabel(z_col)
        if(yticks!=None):
            fig.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(ymax):
            plt.ylim(ymin, ymax)

    def heatmap(self,x_col,y_col,bins=[100,100],normalize=False,samplenom=None):
        i=0
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        fig,ax = plt.subplots()
        p=ax.hist2d(sampledata[x_col],sampledata[y_col],bins=bins,density=normalize)
        fig.colorbar(p[3])

    def boxplot(self,x_col,y_col,x_range=None,samplenom=None,ymin=None,ymax=None,xticks=None,yticks=None,fliers=False,x_title=None,y_title=None):
        if(samplenom):
            sampledata=self.pda.sample(samplenom)
        else:
            sampledata=self.pda
        if(x_range!=None):
            dummy_cat=pd.CategoricalDtype(range(100))
            sampledata[x_col] = sampledata[x_col].astype(dummy_cat)
        fig,ax = plt.subplots()
        # plt.xticks(range(100))
        flierprops = dict(markerfacecolor='g', markersize=1,
                    linestyle='none', markeredgecolor='r')
        bp = sns.boxplot(data=sampledata,x=x_col,y=y_col,sym='.',flierprops=flierprops,showfliers=fliers)
        if(yticks!=None):
            ax.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
        if(xticks!=None):
            ax.xaxis.set_major_locator(ticker.MultipleLocator(xticks))
        plt.xticks(fontsize=18)
        plt.yticks(fontsize=18)
        plt.rcParams.update({'font.size': 15})
        if(x_title==None):
            x_title=x_col
        if(y_title==None):
            y_title=y_col
        plt.xlabel(x_title, fontsize=25)
        plt.ylabel(y_title, fontsize=25)
        if(ymax):
            plt.ylim(ymin, ymax)

    def boxplotrow(self,x_col,samplenom=None,ymin=None,ymax=None,xticks=None,yticks=None,fliers=False):
            if(samplenom):
                sampledata=self.pda.sample(samplenom)
            else:
                sampledata=self.pda
            fig,ax = plt.subplots()
            flierprops = dict(markerfacecolor='g', markersize=1,
                        linestyle='none', markeredgecolor='r')
            bp = sns.boxplot(data=sampledata,x=x_col,sym='.',flierprops=flierprops,showfliers=fliers)
            # ax.set_xticks(range(len(self.titles)))
            # ax.set_xticklabels(self.titles)
            # ax.set_xticks(range(len(self.titles)))
            if(yticks!=None):
                ax.yaxis.set_major_locator(ticker.MultipleLocator(yticks))
            if(xticks!=None):
                ax.xaxis.set_major_locator(ticker.MultipleLocator(xticks))
            plt.xticks(fontsize=18)
            plt.yticks(fontsize=18)
            plt.rcParams.update({'font.size': 15})
            # plt.xlabel(x_col, fontsize=25)
            plt.xlabel(x_col, fontsize=25)
            if(ymax):
                plt.ylim(ymin, ymax)
    
    def show(self):
        plt.show()


class MultiPlot():
    def __init__(self,data=[],xtitles=[],plottitles=[],counts=[],pdas=[]) -> None:
        self.plottitles=plottitles
        self.data=data
        self.xtitles=xtitles
        if(pdas==[]):
            self.pdas=[]
            for d in data:
                datadict={}
                for i in range(len(d)):
                    datadict[xtitles[i]]=d[i]
                self.pdas.append(pd.DataFrame(datadict))
        else:
            self.pdas=pdas
        self.counts=counts

    def getCounts(self,binwidth=0.02,ymin=0,ymax=2,samplenom=None):
        self.counts=[]
        for pda in self.pdas:
            plot=PlotColumns(pda=pda)
            plot.getCounts(samplenom=samplenom,binwidth=binwidth,ymin=ymin,ymax=ymax)
            self.counts.append(plot.counts)
        return self.counts
    
    def getCountsFromFile(self,filename):
        self.counts=[]
        for title in self.plottitles:
            self.counts.append(pd.read_csv(filename+str(title)+".csv",index_col=0))

    def printCounts(self,filename):
        i=0
        for count in self.counts:
            count.to_csv(filename+str(self.plottitles[i])+".csv")
            i+=1
                
    def heatmapplot(self,yticks_freq=1,linewidth=2,anot=True,percent=False,plottitle="title"):
        fig,plts = plt.subplots(ncols=len(self.counts),sharex=True, sharey=True)
        if(len(self.counts)==1):
            plts=[plts]
        cbar_ax = fig.add_axes([.91, .3, .01, .4])
        my_colors = ['white','#d4ffde','#99E600','#E4FF00','#FFF000', '#FFEA00','#FFD800', '#FFA200', '#F36802','#FF0000','#D60000','darkred']
        my_cmap = ListedColormap(my_colors)
        bounds = [0,0.0000000000001,0.01, 0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1]
        my_norm = BoundaryNorm(bounds, ncolors=len(my_colors))
        # yticks = np.linspace(0, len(bins) - 1, 20, dtype=np.int)
        grid_kws = {"height_ratios": (.9, .025), "hspace": .1}

        i=0
        for count in self.counts:
            hm=sns.heatmap(data=count,
                ax=plts[i],
                cmap=my_cmap,
                norm=my_norm,
                annot=True,
                fmt='.1g',
                yticklabels=yticks_freq,
                xticklabels=self.xtitles,
                annot_kws={"fontsize":4},
                cbar=True if i==len(self.counts)-1 else False,
                cbar_ax=cbar_ax)
            if(i==0):
                hm.set_ylabel('Response Times', fontsize = 15) # y-axis label with fontsize 15
            hm.axes.set_title("U="+str(self.plottitles[i]),fontsize=8)
            hm.tick_params(axis='y', which='major', labelsize=4)
            hm.invert_yaxis()
            i+=1
        sns.set(font_scale=0.3)
        hm.set_xlabel('Methods', fontsize = 15) # x-axis label with fontsize 15
        cbar_ax.set_ylabel('Percentage of the executed jobs', rotation=270)
        # ax.set_xlabel('Methods', fontsize = 15) # x-axis label with fontsize 15
        # ax.set_ylabel('Response Times', fontsize = 15) # y-axis label with fontsize 15
        # cbar_ax.set_ylabel('Percentage of the executed jobs', rotation=270)
        # ax.set_title(title)
        # for i in range(df.shape[1]+1):
        #     ax.axvline(i, color='white', lw=linewidth)
        colorbar = hm.collections[0].colorbar
        colorbar.set_ticks([(b0+b1)/2 for b0, b1 in zip(bounds[:-1], bounds[1:])])
        if(percent==True):
            ticklbl=['0%','(0%-'+str(int(bounds[2]*100))+'%]']
            for i in range(2,len(bounds)-1):
                ticklbl.append('('+str(int(bounds[i]*100))+"%-"+str(int(bounds[i+1]*100))+'%]')
        else:
            ticklbl=['0','(0-'+str(bounds[2])+']']
            for i in range(2,len(bounds)-1):
                ticklbl.append('('+str(bounds[i])+"-"+str(bounds[i+1])+']')
        colorbar.set_ticklabels(ticklbl)


    def show(self):
        plt.show()

class PlotRow():
    def __init__(self,df=[],filename=None) -> None:
        self.df=df
        if(filename):
            self.df=self.readFromCsv(filename)

    def readFromCsv(self,filename):
        data=pd.read_excel(filename,engine='openpyxl',dtype=object,header=None)
        return data 
    
    def plot(self,plts=None,pltlbls=None,xlabel=None,ylabel=None,legendloc=None,colors=None,markers=None,markevery=None,legend=True,ticksfont=12,labelsfont=18,paramsfont=15):
        fig = plt.figure()
        ax = plt.axes()
        Ubounds=self.df.iloc[0][1:]
        if(plts==None):
            data=[d[1:] for d in self.df.iloc[1:]]
        else:
            data=[]
            for d in self.df.iloc:
                if(d[0] in plts):
                    data.append(d[1:])
        if(pltlbls==None):
            pltlbls=self.df.iloc[:][0]
        print(pltlbls)
        for i in range(len(data)):
            if(colors==None):
                color=None
            else:
                color=colors[i]
            if(markers==None):
                marker=None
            else:
                marker=markers[i]
            ax.plot(Ubounds, data[i],label=pltlbls[i],color=color,marker=marker,markevery=markevery)
        plt.xticks(fontsize=ticksfont)
        plt.yticks(fontsize=ticksfont)
        plt.rcParams.update({'font.size': paramsfont})
        if(legendloc!=None):
            plt.rcParams.update({'legend.loc': legendloc})
        plt.xlabel(xlabel, fontsize=labelsfont)
        plt.ylabel(ylabel, fontsize=labelsfont)
        # plt.legend(loc=(100, 20))
        if(legend):
            ax.legend()
    
    def show(self):
        plt.show()