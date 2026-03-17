/*----------------------------------------------------------------\
@ Digital Control and Signal Processing by Wonsang Ra - Handong Global University
Author           : HWANG MooYeol
Modified         : 33-05-2025
Language/ver     : C++ in MSVS2019

Description      : DCSP_HWANG.h
----------------------------------------------------------------*/


#ifndef		_DSCP_HWANG_H		// use either (#pragma once) or  (#ifndef ...#endif)
#define		_DSCP_HWANG_H


	double get_pattern_output(int n, double Vstep);

	double freq_swipe(int n, double Freq, double time);

	double GetWindowTime(void);

	double Motor_Linearlize(double Vcmd);



#endif