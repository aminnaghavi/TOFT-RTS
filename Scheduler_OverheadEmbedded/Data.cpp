#include "Data.h"

int jobnum=0;
int tasknum=0;
int corenum=0;
int chunknum=0;

//Quick sort
void swap(Job* a, Job* b) 
{ 
    Job t = *a; 
    *a = *b; 
    *b = t; 
} 
   
long partition (Job arr[], long low, long high) 
{ 
    long pivot = arr[high].release;    // pivot 
    int i = (low - 1);   
   
    for (int j = low; j <= high- 1; j++) 
    { 
        //if current element is smaller than pivot, increment the low element
        //swap elements at i and j
        if (arr[j].release <= pivot) 
        { 
            i++;    // increment index of smaller element 
            swap(&arr[i], &arr[j]); 
        } 
    } 
    swap(&arr[i + 1], &arr[high]); 
    return (i + 1); 
} 
   
//quicksort algorithm
void quickSort(Job arr[], int low, int high) 
{ 
    if (low < high) 
    { 
        //partition the array 
        int pivot = partition(arr, low, high); 
   
        //sort the sub arrays independently 
        quickSort(arr, low, pivot - 1); 
        quickSort(arr, pivot + 1, high); 
    } 
} 
//end of Quick sort

void quickSortJobs(Job* jobs){
    quickSort(jobs,0,jobnum-1);
}


struct less_than_release
{
    inline bool operator() (const Job& job1, const Job& job2)
    {
        return (job1.release < job2.release);
    }
};


/* Reading tasks and api for tasks from a csv file*/
Task* getTasksFromCSV(string filename,int **apisRM,int **apisEDF){
    int nrow=0;
    int ncol=0;
    ifstream file(filename);
    string line;
    getline(file, line);
    stringstream ss(line); // Turn the string into a stream. 
    string tok; 

    while(getline(ss, tok, ',')){
        ncol++;
    }
    while (getline(file, line))
    {
        nrow++;   
    }

    tasknum=nrow;

    Task *tasks=new Task[nrow];
    *apisRM=new int[nrow];
    *apisEDF=new int[nrow];

    int row = 0;
    int column = 0;
    int dn=0;
    string value;
    string *titles=new string[ncol];
    file.clear();
    file.seekg(0,ios::beg);
    getline(file, line);
    ss.clear();
    ss.str(line);
    while (getline(ss, value, ',')) {
            titles[column]=value;
            // cout<<titles[column];
            column++;
    }
    while (getline(file, line)) {
        dn=0;
        column = 0;
        // To avoid printing of column
        // names in file can be changed
        // according to need

        ss.clear();
        ss.str(line);
        while (getline(ss, value, ',')) {
            if(value=="_"){
                dn++;
                getline(ss, value, ',');
                column++;
            }
            // Column 1
            if (column == 0) {
                // printf("\tid :");
                tasks[row].id=stol(value);
                // printf("\t%s:", titles[0]);

            }

            // Column 2
            if (column == 1) {
                // printf("\tperiod :");
                tasks[row].period=stol(value);
                // printf("\t%s:", titles[1]);
            }

            // Column 3
            if (column == 2) {
                // printf("\tdeadline :");
                tasks[row].deadline=stol(value);
                // printf("\t%s:", titles[2]);
            }

            if (column == 3) {
                // printf("\twcet :");
                tasks[row].wcet=stol(value);
                // printf("\t%s:", titles[3]);
            }

            if (column == 4) {
                // printf("\tbcet :");
                tasks[row].bcet=stol(value);
                // printf("\t%s:", titles[4]);
            }

            if (column == 5) {
                // printf("\tpriority :");
                tasks[row].priority=stol(value);
                // printf("\t%s:", titles[5]);
            }
            if (column == 6) {
                // printf("\tpriority :");
                (*apisRM)[row]=stol(value);
                // printf("\t%s:", titles[6]);
            }
            if (column == 7) {
                // printf("\tpriority :");
                (*apisEDF)[row]=stol(value);
                // printf("\t%s:", titles[7]);
            }
            if(column > 7 && dn==0){
                // cout<<"chunk_upper:\'"<<value<<"\'"<<endl;
                tasks[row].chunk_wcets.push_back(stol(value));
                chunknum++;
                if(tasks[row].chunk_starts.size()>0)
                    tasks[row].chunk_starts.push_back(tasks[row].chunk_starts[tasks[row].chunk_starts.size()-1]+tasks[row].chunk_wcets[tasks[row].chunk_starts.size()-1]);
                else
                    tasks[row].chunk_starts.push_back(0);  
                    
            }
            else{
                // cout<<"chunk_lower:'"<<value<<"\'"<<endl;
                tasks[row].chunk_bcets.push_back(stol(value));
            }
            // printf("%s", value);
            column++;

        }
        
        row++;
        // printf("\n");
    }
    // Close the file
    // printTasks(tasks,tasknum);
    cout<<chunknum<<endl;
    file.close();
    return tasks;
}

int* getOverheadFromCSV(string filename,int tasknum){
    ifstream file(filename);
    if(file.fail()){
        cerr << "Error: " << strerror(errno)<<" "<<filename<<endl;
    }
    string line;
    stringstream ss(line); // Turn the string into a stream. 
    string value;
    string *titles=new string[2];
    file.clear();
    file.seekg(0,ios::beg);
    getline(file, line);
    ss.clear();
    ss.str(line);
    int column=0;
    int index=0;
    int *overhead=new int[tasknum];
    for(int i=0;i<tasknum;i++)
        overhead[i]=0;
    while (getline(file, line)) {
        // To avoid printing of column
        // names in file can be changed
        // according to need
        column=0;
        ss.clear();
        ss.str(line);
        while (getline(ss, value, ',')) {
            // Column 1
            if (column == 0) {
                // printf("\tid :");
                index=stol(value);
                // printf("\t%s:", titles[0]);

            }

            // Column 2
            if (column == 1) {
                // printf("\tperiod :");
                overhead[index]=stol(value);
                // printf("\t%s:", titles[1]);
            }

            column++;

        }
        
    }
    file.close();
    return overhead;
}


/* Reading jobs from a csv file*/
Job* getJobsFromCSV(string filename,Task* tasks){
    int nrow=0;
    int ncol=0;
    
    ifstream file(filename);
    string line;
    getline(file, line);
    stringstream ss(line); // Turn the string into a stream. 
    string tok; 
    corenum=1;
    while(getline(ss, tok, ',')){
        ncol++;
    }
    getline(file, line);
    ss.clear();
    ss.str(line);
    while(getline(ss, tok, ',')){
        if(tok=="_")
            corenum++;
    }
    nrow=1;
    while (getline(file, line))
    {
        nrow++;   
    }
    jobnum=nrow;
    // cout<<"number of columns:"<<ncol<<endl<<"number of rows:"<<nrow<<endl;
    string *titles=new string[ncol];
    Job* jobs=new Job[nrow];
    
    // Here we have taken size of
    // array 1024 you can modify it
    int row = 0;
    int column = 0;
    int cn=0;
    int chunkid=0;
    string value;
    file.clear();
    file.seekg(0,ios::beg);
    getline(file, line);
    ss.clear();
    ss.str(line);
    // printf("\ntitles\n");
    while(getline(ss, value, ',')){
        titles[column]= value;
        // cout<<titles[column];
        column++;
    }
    while (getline(file, line)) {
        column = 0;
        // To avoid printing of column
        // names in file can be changed
        // according to need
        // Splitting the data
        cn=0;
        chunkid=0;
        ss.clear();
        ss.str(line);
        vector<ChunkData> *chunks=new vector<ChunkData>;
        while (getline(ss, value, ',')) {
            if(value=="_"){
                getline(ss, value, ',');
                column++;
                cn++;
                chunkid=0;
            }
            // Column 1
            if (column == 0) {
                // printf("\ttid :");
                jobs[row].tid=stol(value);
                // printf("%s:", titles[0]);
            }

            // Column 2
            if (column == 1) {
                // printf("\tjid :");
                jobs[row].jid=stol(value);
                // printf("\t%s:", titles[1]);
            }

            // Column 3
            if (column == 2) {
                // printf("\tpriority :");
                jobs[row].priority=stol(value);
                // printf("\t%s:", titles[2]);
            }

            if (column == 3) {
                // printf("\trelease :");
                jobs[row].release=stol(value);
                // printf("\t%s:", titles[3]);
            }

            if (column == 4) {
                // printf("\twcet :");
                jobs[row].wcet=stol(value);
                // printf("\t%s:", titles[4]);
            }

            if (column == 5) {
                // printf("\tdeadline :");
                jobs[row].deadline=stol(value);
                // printf("\t%s:", titles[5]);
            }
            if (column >= 6) {
                if(cn==0){
                    int *aets=new int[corenum];
                    (*chunks).push_back(ChunkData(NULL,chunkid,tasks[jobs[row].tid].chunk_wcets[chunkid],aets));
                }
                (*chunks).at(chunkid).aets[cn]=stol(value);
                chunkid++;
            }

            
            // printf("%s", value);
            column++;
        }
        jobs[row].chunksdata=chunks;
        jobs[row].chunksnum=chunkid;
        jobs[row].lastchunk=chunkid-1;
        jobs[row].setAETs();
        tasks[jobs[row].tid].jobs.push_back(jobs[row]);
        row++;
        // printf("\n");
    }
  
        // Close the file
    file.close();
    quickSortJobs(jobs);
    for(int i=0;i<jobnum;i++)
        for(auto & chunk : *(jobs[i].chunksdata))
            chunk.job=&(jobs[i]);
    for(int i=0;i<tasknum;i++)
        sort(tasks[i].jobs.begin(), tasks[i].jobs.end(),less_than_release());
    // printJobs(jobs,jobnum);
    return jobs;
}


void makeEDFPriorities(Job *jobs)
{
    for(int i=0;i<jobnum;i++){
        jobs[i].priority=jobs[i].deadline;
    }
}

Job *copyJobs(Job *jobs){
    Job *newjobs=new Job[jobnum];
    for(int i=0;i<jobnum;i++){
        newjobs[i]=jobs[i];
        for(auto & chunk : *(newjobs[i].chunksdata))
            chunk.job=&(newjobs[i]);
    }
    return newjobs;
}



void printJobs(Job *jobs,int num){
    for (int i=0;i<num;i++){
        jobs[i].print();
    }
}

void printTasks(Task *tasks,int num){
    for (int i=0;i<num;i++){
        tasks[i].print();
    }
}

void printTimeSlotsInFile(vector<Timeslot> *timelines,string filename){
    for(int i=0;i<corenum;i++){
        std::ofstream myfile;
        myfile.open (filename+to_string(i)+".csv",std::ofstream::out | std::ofstream::trunc);
        myfile <<"start_time,end_time,task_id,job_id,chunk_id,reason\n";
        for(int j=0;j<timelines[i].size();j++){
        myfile <<timelines[i].at(j).start<<","<<timelines[i].at(j).end<<","<<timelines[i].at(j).tid<<","<<timelines[i].at(j).jid<<","<<timelines[i].at(j).cid<<","<<timelines[i].at(j).reason<<","<<timelines[i].at(j).tlast<<"\n";
        }
        myfile.close();
    }
}