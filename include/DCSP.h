#ifndef DCSP_H
#define DCSP_H

#include <stdbool.h>
#include <windows.h>     
#include <math.h>        
#include "NIDAQmx.h"     

double get_pattern_output(int n, double Vstep);

double freq_swipe(int n, double Freq, double time);

double GetWindowTime(void);

double Motor_Linearlize(double Vcmd);

void SaveDataToFile(const char* OutFileName, double OutTime[], double OutVcmd[], double OutData[]);

#endif
