**PREEMTIVE COMMUNICATION INDEPENDENT METHOD:**

**1. Acceptance ratio:**

In order to get the acceptance ratio, you can run the python script in file main_acceptanceratio_benchmark.py. This function is completely written in python using the schedulability tests mentioned in the journal paper. This script does not utilize the scheduler; however, it uses the maximum overhead of the release algorithm, which is in LPIagreementoverhead.csv and is measured by running the scheduler on Raspberry pi. It generates 1000 tasksets per utilization each containing 100 tasks each that are splitted into chunks. The algorithm measures the number of task sets that have been schedulable in each total utilization.

This scripts contains of following parameters:

```
taskset_nom=1000 #number of task sets
tasknom=100 #number of tasks per task set
uwritetofile=0.1 #the difference between two utilization that are written in a file
Ubounds=np.arange(0.0,1.2,0.02) #the utilization bounds for which the acceptance ratio is measured
Prmin=Cmin #The minimum period
Prmax=np.inf #The maximum period
bcetratio=0.2 #the ratio of BCET to WCET
prmincmaxratio=None #The ratio of the minimum period to the maximum WCET
prmaxcmaxratio=None #The ratio of the maximum period to the maximum WCET
UtilMinGranularity=10 #The ratio of the minimum task utiliztion to total_utilization/num_of_tasks
UtilMaxGranularity=10 #The ratio of the maximum task utiliztion to total_utilization/num_of_tasks
Preemption=True #it set to True to consider preemption
MinChunk=100 #the WCET of the smallest chunk
MaxChunk=120 #the WCET of the biggest chunk
```

To get the acceptance ratio you can simply run the following:

'''
python3 main_acceptanceratio_benchmark.py
'''

The results of the acceptance ratio is saved in excel files along with their experiments specification in the "AcceptanceRatio" folder.

**2. Getting Response times:**

In order to get the response times, you can run the script main_average_responsetime_benchmark.py. This file for each total utilization, generates 100 tasksets each contains a file tasks.csv which contains 100 tasks and a file jobs.csv which contains 100000 jobs made out of these tasks. The file tasks.csv also contains the WCET of chunks and jobs.csv contains the execution time of each chunk. The scheduler which is written based on C++ and placed in the folder Scheduler_asynchronous_overheadincluded_allmethods, uses these two file to schedule chunks. This scheduler considers the communication overhead as well as the computation overhead of our method. The scheduler generate some timelines for executing chunks using each method on cores. We analysis these timelines using python and generate files containing the average response time of tasks.

This script contains the following parameters:

```
UVs=[0.9,0.8,0.7,0.6,0.5,0.4,0.3,0.2,0.1] #list of total utilizations that we want to measure the response times for
AETdist='random' #or 'Normal'
regulator=10 #to increase the precision (if set to 10, every microsecond will be considered as 10, therefore the overall precision increases)
timeout_us=12 #communication timeout
corenom=5 #number of the cores
samplenom=100 #number of the task sets
tasknom=100 #number of tasks per task set
numjobs=100000 #number of jobs per task set
release_probability=1 #The probablity of a job releases (if set to 1, it tries to put at least on job between T and 2T)
Cmin=100 #the minimum WCET
Cmax=100000 #the maximum WCET
Prmin=1000 #the minimum period
Prmax=10000000 #the maximum period
Preemption=True #it set to True to consider preemption
MinChunk=100 #the WCET of the smallest chunk
MaxChunk=120 #the WCET of the biggest chunk
UtilMinGranularity=10 #The ratio of the minimum task utiliztion to total_utilization/num_of_tasks
UtilMaxGranularity=10 #The ratio of the maximum task utiliztion to total_utilization/num_of_tasks
LPIInsertionOverheadfile="LPIagreementoverhead" #file where the overheads of the release of our method is stored (for schedulability test)
Overheadfns=["LPIschedulingoverhead","LPIagreementoverhead","DWCETschedulingoverhead","DWCETagreementoverhead"] #files where the scheduling and release overheads of different methods are stored
minaet=[0.2,0.2,0.2,0.2,0.2] #The minimum execution time of each task divided by its WCET on each node
maxaet=[1,1,1,1,1] #The maximum execution time of each task divided by its WCET on each node 
```

Using the parameters minaet and maxaet, we can emulate the normal and worst-case scenario. The abovementioned assignment of these two parameters emulates a normal scenario where the execution time of tasks are between 20% of their WCETs and their WCETs. In order to emulate a worst-case scenario where tasks on the 3 fast nodes execute with their BCETs (20% of their WCETs) and on the 2 slow nodes with their WCETs, we can use the following:

```
minaet=[0.2,0.2,0.2,1,1]
maxaet=[0.2,0.2,0.2,1,1]
```

In order to get the response time results we only need to run the following script:

```
cd Scheduler_asynchronous_overheadincluded_allmethods
make
cd ..
python3 main_average_responsetime_benchmark.py
```

In this case, a folder will be generated in the Scheduler_asynchronous_overheadincluded_allmethods folder. This folder contains the response time of jobs on each node for each taskset for different methods. 
For the normal scenario, this folder also contains the average and worst case response time of each taskset averaged over all task sets in each total utilization. The average and worst response time results are stored in normalized and not normalized way in "AverageAverageRTs", "AverageAverageNormalizedRTs", "AverageWorstRTs", and "AverageWorstNormalizedRTs". In addition, executing the abovementioned script give the number jobs that missed their deadlines in "DeadlineMisses" and the number of taskset which at least one task missed deadline in "FailedSamples". 

**3. Analysing Response times:**

For the extreme scenario, after extracting the response of jobs on each node, using the abovementioned script, we should extract the average and worst response time for the front-runner and the back-runner nodes separately. This can be done using the script main_rtplot_NbD_bycounting.py. This script goes through the folder of the response time results and extract the average and worst response time for a node or a group of nodes and also the number of jobs that missed their deadline on each of such nodes. There are following parameters in this file:

```
UVs=[0.9,0.8,0.7,0.6,0.5,0.4,0.3,0.2,0.1] # list of utilizations
regulator=10 # should be set to the same regulator that is assigned during the measurments
tasknom=100 # number of tasks
corenom=5 # number of nodes
samplenom=100 # number of tasksets
cats=[[0],[4]] # set of nodes that we want to get their response time separately
cat_titles=["fast","slow"] # title for the sets of nodes
folder_name='./Scheduler_asynchronous_overheadincluded_allmethods/R16022024-121839' # the folder of the response time results
```

You must change the folder name (specified in "folder_name") based on the folder of the response time results on your computer.

In order to run this script, you can use the following command:

```
python3 main_rtplot_NbD_bycounting.py
```

Running the script with the following parameters gives the average and worst response time (normalized and not normalized) and the number of tasks and tasksets that missed their deadlines. This gives you this results for the mentioned nodes in 'cats' with different suffixes (for example "_slow" and "_fast" here).

**4. Measuring overheads:**

In order to measure overhead, you should use the optimized version of the algorithm in the folder Scheduler_RPISetting. You have to put this file on Raspberry pi and build it using an appropriate compiler. Before running this scheduler you have to isolate the core with the id of 1 from the operating system (you can find the instructions on the internet). After isolating this core, and copying the required library to the RPi, you can use the main_overheadplot_mulisample_benchmark.py to run the scheduler for 500 tasksets and get the overhead results. These overheads are stored for each tasksets in the files LPIAgreementO[core] and LPISchedulingO[core] for our method and DWCETAgreementO[core] and DWCETSchedulingO[core] for the Simple method. The parameters in this file are similar to main_responsetime_benchmark.py; the only difference is that in the overhead experiments 3 nodes have been used and the overheads are not included.

Therefore in order to get the overhead of the scheduling and release algorithms in a folder that is generated in Scheduler_RPISetting, we can run the following codes on RPi:

```
cd Scheduler_RPISetting
make
cd ..
python3 main_overheadplot_mulisample_benchmark.py
```

**5. Analysing overhead results:**

In order to analyse the overhead of agreement algorithm and scheduling algorithm, you should run main_overheadplot_fromfolder_largedata.py with appropriate parameters.

The parameters in this file are the following:

```
UVs=[0.9] # list of total utilizations
corenom=3 # number of nodes
tasknum=100 # number of tasks
samplenom=500 # number of task sets
cores=range(corenom) # list of cores to analyse
folder_name='Results_for_Paper/Computational_Overhead/R07102023-005741/U0.9' # the folder of the overhead results
filename='LPISchedulingO' # the name of the overhead result files to analyse
outname="LPIScheduling" # the name of the output of the script
```

You must run the script for the folder your overhead results (specified in "folder_name"). Running main_overheadplot_fromfolder_largedata.py for the abovementioned parameters would give the scheduling overhead in the files LPIScheduling_Precentile.xlsx. It also stores the number of occurrences of each data point in the file LPIScheduling_Counts.xlsx. Each data point is the summation of the number of imminent tasks, number of jobs that are moved from the ready queue, and number of chunks of the last job that moved partially to the chunks queue. This script also make other excel files to give information about how each of these factors are playing role in this summation.

In order to get the same overhead results for the release algorithm we should just change the following parameters as specified:

```
filename='LPIAgreementO' # the name of the overhead result files to analyse
outname="LPIAgreement" # the name of the output of the script
```

The results will be stored in LPIAgreement_Precentile.xlsx and LPIAgreement_Counts.xlsx.

Therefore, to analyse the overhead results for scheduling and release algorithm we should adjust the folder, filename and outname in the script and run the following:

```
python main_agreement_overheadplot_fromfolder.py
python main_scheduling_overheadplot_fromfolder.py
```