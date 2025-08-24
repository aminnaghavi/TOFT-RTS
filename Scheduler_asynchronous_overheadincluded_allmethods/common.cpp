#include "common.h"

#if DM_DEBUG == 1
    int DM_count=0;
#endif

#if CALCULATE_OVERHEAD == 1
void printOverheads(Overhead *overheads,int overhead_size){
    cout <<"t_overhead,numExploredImminent,numMovedJobs,numLastJobChunks,numMovedChunks,numReadyHPJobs,numDeletedJobs\n";
    for(int j=0;j<overhead_size;j++){
        cout <<overheads[j].t_overhead<<","<<overheads[j].numExploredImminent<<","<<overheads[j].numMovedJobs<<","<<overheads[j].numLastJobChunks<<","<<overheads[j].numMovedChunks<<","<<overheads[j].numReadyHPJobs<<","<<overheads[j].numDeletedJobs;
        cout <<"\n";
    }
}
void printOverheadsInFile(vector<Overhead> *overheads,string filename,bool append){
    std::ofstream myfile;
    if(append)
        myfile.open(filename+".csv", std::ios_base::app);
    else{
        myfile.open (filename+".csv",std::ofstream::out | std::ofstream::trunc);
        myfile <<"t_overhead,numExploredImminent,numMovedJobs,numLastJobChunks,numMovedChunks,numReadyHPJobs,numDeletedJobs\n";
    }
    for(int j=0;j<(*overheads).size();j++){
        myfile <<(*overheads).at(j).t_overhead<<","<<(*overheads).at(j).numExploredImminent<<","<<(*overheads).at(j).numMovedJobs<<","<<(*overheads).at(j).numLastJobChunks<<","<<(*overheads).at(j).numMovedChunks<<","<<(*overheads).at(j).numReadyHPJobs<<","<<(*overheads).at(j).numDeletedJobs;
        myfile <<"\n";
    }
    myfile.close();
}
#endif