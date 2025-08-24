.SUFFIXES:
.SUFFIXES: .cpp .o

CC=g++
CPPFLAGS = -pthread -O3 --std=c++17
OBJDIR=obj
vpath %.c src
vpath %.h src

objects = $(addprefix $(OBJDIR)/, common.o LPIArray.o Data.o DelayWCET.o LPI.o\
LPINoCom.o LPIAsync.o release_common.o Rodrigues.o Wang.o WorstCase.o\
releaseNP_common.o RodriguesNP.o WangNP.o DelayWCETNP.o Scheduler.o)

Scheduler : $(objects)
	$(CC) $(CPPFLAGS) -o Scheduler $(objects)
	
$(objects) : $(OBJDIR)

$(OBJDIR)/%.o : %.cpp
	$(CC) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR):
	mkdir $(OBJDIR)
  
.PHONY : clean
clean :
	rm -f core $(objects)
