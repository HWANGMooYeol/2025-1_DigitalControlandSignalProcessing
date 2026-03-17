#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN

#include <stdio.h>
#include <stdlib.h>
#include "DSCP.h"   


double get_pattern_output(int n, double Vstep) {
	if (n % 2 == 0) {
		return 2.5;
	}
	else {
		int k = (n / 4) + 1;
		int sign = (n % 4 == 1) ? 1 : -1;
		return 2.5 + sign * k * Vstep;
	}
}

double freq_swipe(int n, double Freq, double time) {
	return 2.5 + 0.8 * sin(2.0 * 3.14159265358979 * Freq * n * time);
}

double GetWindowTime(void)
{
	LARGE_INTEGER	liEndCounter, liFrequency;

	QueryPerformanceCounter(&liEndCounter);
	QueryPerformanceFrequency(&liFrequency);

	return(liEndCounter.QuadPart / (double)(liFrequency.QuadPart) * 1000.0);
}

double Motor_Linearlize(double Vcmd) {

	if (Vcmd < 4 && Vcmd >= 2.6)
	{
		return 0.10204 * Vcmd * Vcmd + 0.18367 * Vcmd + 1.63265;
	}
	else if (Vcmd > 1 && Vcmd <= 2.4) {
		//Vs = 0.54166667 * Vcmd + 1.0;
		return -0.15306 * Vcmd * Vcmd + 1.41327 * Vcmd - 0.26020;
	}
	else {
		return 2.5;
	}

}

void SaveDataToFile(const char* OutFileName, double OutTime[], double OutVcmd[], double OutData[]) {
	FILE* pFile;
	pFile = fopen(strcat(OutFileName, "_data.out"), "w+t");
	if (pFile == NULL) {
		printf("failed to open the file!\n");
		return;
	}

	for (idx = 0; idx < N_STEP; idx++)
	{
		fprintf(pFile, "%20.10f %20.10f %20.10f\n", OutTime[idx], OutVcmd[idx], OutData[idx]);
	}

	fclose(pFile);
	printf("Saved!\n");
}

