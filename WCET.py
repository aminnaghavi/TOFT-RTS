import csv
import numpy as np

def getWCETs(path,scalemult=1000000,regulator=1,Cmin=0,Cmax=np.inf):
    titles=[]
    wcets=[]
    file = open(path+".csv","r")
    if(file):
        csvreader = csv.reader(file)
        header = next(csvreader)
        for row in csvreader:
            try:
                titles.append(row[0])
                wcet=round(float(row[1])*scalemult*regulator)
                if(wcet>=0 and wcet>=Cmin and wcet<=Cmax):
                    wcets.append(wcet)
            except:
                continue
        file.close()
    else:
        print("File does not exist")
    return titles,wcets

def printWCETs(path,titles,wcets):
    file = open(path+".csv","w")
    if(file):
        writer = csv.writer(file)
        writer.writerow(["title","WCET"])
        for i in range(len(titles)):
            writer.writerow([titles[i],wcets[i]])
        file.close()
    else:
        print("Could not make the file")
