#include "common.h"

#if DM_DEBUG == 1
    int DM_count=0;
#endif

#if CALCULATE_OVERHEAD == 1
void printOverheads(Overhead *overheads,int overhead_size){
    cout <<"t_overhead,imminentsize,progress,readysize,aheadmax\n";
    for(int j=0;j<overhead_size;j++){
        cout <<overheads[j].t_overhead<<","<<overheads[j].imminentsize<<","<<overheads[j].readysize<<","<<overheads[j].aheadmax;
        cout <<"\n";
    }
}
void printOverheadsInFile(vector<Overhead> *overheads,string filename,bool append){
    std::ofstream myfile;
    if(append)
        myfile.open(filename+".csv", std::ios_base::app);
    else{
        myfile.open (filename+".csv",std::ofstream::out | std::ofstream::trunc);
        myfile <<"t_overhead,imminentsize,progress,readysize,aheadmax\n";
    }
    for(int j=0;j<(*overheads).size();j++){
        myfile <<(*overheads).at(j).t_overhead<<","<<(*overheads).at(j).imminentsize<<","<<(*overheads).at(j).progress<<","<<(*overheads).at(j).readysize<<","<<(*overheads).at(j).aheadmax<<",";
        myfile <<"\n";
    }
    myfile.close();
}
#endif