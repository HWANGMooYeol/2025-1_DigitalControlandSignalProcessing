/*----------------------------------------------------------------\
@ Digital Control and Signal Processing by Wonsang Ra - Handong Global University
Author           : HWANG MooYeol
Modified         : 33-05-2025
Language/ver     : C++ in MSVS2019

Description      : DCSP_HWANG.h
----------------------------------------------------------------*/


#include <windows.h>
#include <iostream>
#include <string>
#include <fstream>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "DCSP_HWANG.h"


double get_pattern_output(int n, double Vstep) {
	if (n % 2 == 0) {
		return 2.5;
	}
	else {
		int k = (n / 4) + 1;
		int sign = (n % 4 == 1) ? 1 : -1;
		return 2.5 + sign * k * Vstep;
	}
};

double freq_swipe(int n, double Freq, double time) {
	return 2.5 + 0.8 * sin(2.0 * 3.14159265358979 * Freq * n * time);
};

double GetWindowTime(void)
{
	LARGE_INTEGER	liEndCounter, liFrequency;

	QueryPerformanceCounter(&liEndCounter);
	QueryPerformanceFrequency(&liFrequency);

	return(liEndCounter.QuadPart / (double)(liFrequency.QuadPart) * 1000.0);
}; //ms 단위로 읽어옴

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

};