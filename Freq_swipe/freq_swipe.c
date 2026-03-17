//
//#define _CRT_SECURE_NO_WARNINGS
//
//
//#include <stdbool.h>
//#include <windows.h>     
//#include <math.h>        
//#include <stdio.h>
//#include <stdlib.h>
//#include "../include/NIDAQmx.h"
////#include "../include/DCSP.h"
//
//double get_pattern_output(int n, double Vstep) {
//	if (n % 2 == 0) {
//		return 0;
//	}
//	else {
//		int k = (n / 4) + 1;
//		int sign = (n % 4 == 1) ? 1 : -1;
//		return sign * k * Vstep;
//	}
//};
//
//double get_pattern_output2(int n, double k) {
//	if (n % 2 == 0) {
//		return 0;
//	}
//	else {
//		int sign = (n % 4 == 1) ? 1 : -1;
//		return sign * k;
//	}
//};
//
//double freq_swipe(int n, double Freq, double time, double Vstep, int m) {
//	if (n % 3 == 0) {
//		return 0;
//	}
//	else {
//		return (1 * sin(2.0 * 3.14159265358979 * ((Freq + (Vstep * m)) * time)));
//	}
//};
//
//double GetWindowTime(void)
//{
//	LARGE_INTEGER	liEndCounter, liFrequency;
//
//	QueryPerformanceCounter(&liEndCounter);
//	QueryPerformanceFrequency(&liFrequency);
//
//	return(liEndCounter.QuadPart / (double)(liFrequency.QuadPart) * 1000.0);
//}; //ms 단위로 읽어옴
//
//double Motor_Linearlize(double Vcmd) {
//
//	if (Vcmd < 1.5 && Vcmd >= 0.1) {
//		return 0.2041 * Vcmd * Vcmd + 0.6020 * Vcmd + 0.2878;
//	}
//	else if (Vcmd > -1.5 && Vcmd <= -0.1) {
//		return -0.1531 * Vcmd * Vcmd + 0.7194 * Vcmd - 0.1765;
//	}
//	else {
//		return 0;
//	}
//
//};
//
//
//#define   N_STEP		    (int)   ( FINAL_TIME*SAMPLING_FREQ )
//#define   FINAL_TIME		(double)(			100.0 )
//#define   SAMPLING_FREQ		(double)(             200)
//#define   SAMPLING_TIME     (double)( 1.0/SAMPLING_FREQ )
//#define   UNIT_PI			(double)( 3.14159265358979  )
//
//// ------------------------------------------------------------------------------------------
//
//void main(void)
//{
//	FILE* pFile;
//
//	/*==========================================================================*/
//	/*					Variables declaration & initialization					*/
//	/*==========================================================================*/
//	double		time_prev = 0.0;
//	double		time_curr = 0.0;
//	double		time;
//	double      time_init;
//	char		OutFileName[100] = { "" };
//
//	char		key = "";
//
//	double		Freq = 0.321;
//	double		Vstep = 0.0535;
//	int			n	= 0;
//	int			m   = 0;
//
//	int			idx = 0;
//	int			count = 0;
//
//	unsigned	i = 0;
//	double		OutData[N_STEP] = { 0.0, };
//	double		OutTime[N_STEP] = { 0.0, };
//	double		OutVcmd[N_STEP] = { 0.0, };
//	double      InVcmd[N_STEP] = { 0.0, };
//	double      OutDeg[N_STEP] = { 0.0, };
//
//	double		Vcmd = 0.0;
//	double		Vin = 0.0;
//	float64		Vs = 0.0;
//	int32		READ = 1;
//
//
//	double last_update_time = 0.0;
//	double last_update_time2 = 0.0;
//
//	double     gyro2degsec = 1000 / 0.67;
//
//	/*==========================================================================*/
//	/*					Task declaration & initialization					    */
//	/*==========================================================================*/
//	TaskHandle	taskAI = 0;
//	//TaskHandle	taskAI2 = 0;
//
//	TaskHandle	taskAO0 = 0;
//	TaskHandle	taskAO1 = 0;
//
//	/*==========================================================================*/
//	/*					Task Start                       					    */
//	/*==========================================================================*/
//	DAQmxCreateTask("", &taskAI);
//	DAQmxCreateTask("", &taskAO0);
//	DAQmxCreateTask("", &taskAO1);
//
//	DAQmxCreateAIVoltageChan(taskAI, "Dev6/ai2", "", DAQmx_Val_Diff, -10.0, 10.0, DAQmx_Val_Volts, "");
//	DAQmxCreateAOVoltageChan(taskAO0, "Dev6/ao0", "", 0.0, 5.0, DAQmx_Val_Volts, "");
//	DAQmxCreateAOVoltageChan(taskAO1, "Dev6/ao1", "", 0.0, 5.0, DAQmx_Val_Volts, "");
//
//	DAQmxStartTask(taskAI);
//	DAQmxStartTask(taskAO0);
//	DAQmxStartTask(taskAO1);
//
//	printf("Press any key to start the program.... \n");
//	getchar();
//
//	DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 5.0, NULL);
//
//	time_init = GetWindowTime();
//	time_curr = time_init;
//
//	do
//	{
//		/*	Emergency STOP  */
//		if (kbhit()) {
//			key = getchar();
//			if (key == 's' || key == 'S') {
//				DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 0, NULL);
//				DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, 2.5, NULL);
//				break;
//			}
//		}
//
//
//		//[ms] --> [s]
//		time = (time_curr - time_init) * 0.001;
//
//		time_prev = time_curr;
//
//		if (time - last_update_time >= 5.0) {
//			last_update_time += 5.0;
//			n++;
//		}
//
//		if (time - last_update_time2 >= 6.0) {
//			last_update_time2 += 6.0;
//			m++;
//		}
//
//
//
//		/* DAQ Writing : Analog Output */
//		Vcmd = get_pattern_output2(n, 1);
//		//Vcmd = freq_swipe(n, Freq,time, Vstep, m);
//		//Vcmd = 2.5 + 1.22 * sin(2.0 * 3.14159265358979 * ((Freq + (Vstep * n)) * time));
//
//		Vin = Motor_Linearlize(Vcmd)+2.5;
//
//		DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, Vin, NULL);
//
//		/* DAQ Reading */
//		DAQmxReadAnalogScalarF64(taskAI, 10.0, &Vs, NULL);
//
//
//		/* Memory Write */
//		OutTime[count] = time;
//		OutVcmd[count] = Vcmd;
//		OutDeg[count] = (Vs-1.32);
//		OutData[count] = (Vs - 1.32) * gyro2degsec;
//
//		/* check the simulation time and loop count */
//		while (1)
//		{
//			time_curr = GetWindowTime();
//
//			if (time_curr - time_prev >= (SAMPLING_TIME * 1000.0))	break;
//		}
//
//	} while (count++ < N_STEP - 1);
//
//	DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 0, NULL);
//	DAQmxStopTask(taskAI);
//	DAQmxStopTask(taskAO0);
//	DAQmxStopTask(taskAO1);
//
//
//	/* Data Print */
//
//
//	sprintf(OutFileName, "%1.1f", SAMPLING_FREQ);
//
//	pFile = fopen(strcat(OutFileName, "_data.out"), "w+t");
//
//	for (idx = 0; idx < N_STEP; idx++)
//	{
//		fprintf(pFile, "%20.10f %20.10f %20.10f %20.10f\n", OutTime[idx], OutVcmd[idx], OutData[idx], OutDeg[idx]);
//	}
//
//	//fcloseall();
//	fclose(pFile);
//
//
//}


#define _CRT_SECURE_NO_WARNINGS


#include <stdbool.h>
#include <windows.h>     
#include <math.h>        
#include <stdio.h>
#include <stdlib.h>
#include "../include/NIDAQmx.h"
//#include "../include/DCSP.h"

double GetWindowTime(void)
{
	LARGE_INTEGER	liEndCounter, liFrequency;

	QueryPerformanceCounter(&liEndCounter);
	QueryPerformanceFrequency(&liFrequency);

	return(liEndCounter.QuadPart / (double)(liFrequency.QuadPart) * 1000.0);
}; //ms 단위로 읽어옴

double get_pattern_output(int n, double Vstep) {
	if (n % 2 == 0) {
		return 0;
	}
	else {
		int k = (n / 4) + 1;
		int sign = (n % 4 == 1) ? 1 : -1;
		return sign * k * Vstep;
	}
};

double get_pattern_output2(int n, double k) {
	if (n % 2 == 0) {
		return 0;
	}
	else {
		int sign = (n % 4 == 1) ? 1 : -1;
		return sign * k;
	}
};

double freq_swipe(int n, double Freq, double time, double Vstep, int m) {
	if (n % 2 == 0) {
		return 0;
	}
	else {
		return (1 * sin(2.0 * 3.14159265358979 * ((Freq + (Vstep * m)) * time)));
	}
};

double Motor_Linearlize(double Vcmd) {

	if (Vcmd <= 3.0 && Vcmd >= 0.1) {
		//return 0.2041 * Vcmd * Vcmd + 0.6020 * Vcmd + 0.2878;
		return 0.0642 * Vcmd * Vcmd + 0.3392 * Vcmd + 0.2134;
	}
	else if (Vcmd >= -3.0 && Vcmd <= -0.1) {
		//return -0.1531 * Vcmd * Vcmd + 0.7194 * Vcmd - 0.1765;
		return -0.061981 * Vcmd * Vcmd + 0.354515 * Vcmd - 0.131329;
	}
	else {
		return 0;
	}

};

double PD_Controller(double DEGcmd, double gyro, double potentiometer, double Kp, double Kd) {
	return (Kp * (DEGcmd - potentiometer) + Kd * (-gyro));
}

double PI_Controller(double Wref, double gyro, double Kp, double Ki, double dt) {
	static double integral = 0;
	static double prev_error = 0;

	double error = Wref - gyro;

	integral += (error + prev_error) * dt * 0.5;

	double output = Kp * error + Ki * integral;

	prev_error = error;

	return output;
}

double notch_filter(double input, double notch_Hz, double fs) {
	static double x1 = 0.0, x2 = 0.0;  // 이전 입력
	static double y1 = 0.0, y2 = 0.0;  // 이전 출력

	// 고정된 노치 폭 값 (원하는 값으로 바꿀 수 있음)
	double r = 0.93;

	// 필터 계수 계산
	double omega = 2.0 * 3.14159265358979 * notch_Hz / fs;
	double cos_omega = cos(omega);
	double b0 = 1.0;
	double b1 = -2.0 * cos_omega;
	double b2 = 1.0;
	double a1 = -2.0 * r * cos_omega;
	double a2 = r * r;

	// 필터 적용
	double output = b0 * input + b1 * x1 + b2 * x2
		- a1 * y1 - a2 * y2;

	// 상태 업데이트
	x2 = x1;
	x1 = input;
	y2 = y1;
	y1 = output;

	return output;
}

double lowpass_filter(double input, double cutoff_freq, double fs) {
	static double prev_output = 0.0;  // y[n-1], 필터 상태 유지

	// 계산: alpha
	double dt = 1.0 / fs;
	double rc = 1.0 / (2.0 * 3.14159265358979 * cutoff_freq);
	double alpha = dt / (rc + dt);

	// LPF difference equation
	double output = alpha * input + (1.0 - alpha) * prev_output;

	// 상태 업데이트
	prev_output = output;

	return output;
}


#define   N_STEP		    (int)   ( FINAL_TIME*SAMPLING_FREQ )
#define   FINAL_TIME		(double)(			121.0 )
#define   SAMPLING_FREQ		(double)(             200)
#define   SAMPLING_TIME     (double)( 1.0/SAMPLING_FREQ )
#define   UNIT_PI			(double)( 3.14159265358979  )

// ------------------------------------------------------------------------------------------

void main(void)
{
	FILE* pFile;

	/*==========================================================================*/
	/*					Variables declaration & initialization					*/
	/*==========================================================================*/
	double		time_curr = 0.0;
	double		time;
	double      time_init;

	char		OutFileName[100] = { "" };
	char		key = "";

	double		Freq = 0.5;
	double		Freq2 = 0.265898;
	double		Vstep = 0.5;
	double		Vstep2 = 0.0689;
	int			n = 0;
	int			m = 0;

	int			idx = 0;
	int			count = 0;

	double		gyro2degsec = 1000 / 0.67;
	double		potentio2deg = 68.0872;

	unsigned	i = 0;
	double		OutData[N_STEP] = { 0.0, };
	double		OutP[N_STEP] = { 0.0, };
	double		OutTime[N_STEP] = { 0.0, };
	double		OutVcmd[N_STEP] = { 0.0, };
	double      InVcmd[N_STEP] = { 0.0, };

	double		Degcmd = 0.0;
	double		Vcmd = 0.0;
	double      U = 0.0;
	double		Vin = 0.0;
	double		V = 0.0;
	double		gyro = 0.0;

	double		GyroOffset = 0.0;
	float64		Vs[2] = { 0.0 };
	int32		READ = 1;


	double last_update_time = 0.0;
	double last_update_time2 = 0.0;

	/*==========================================================================*/
	/*					Task declaration & initialization					    */
	/*==========================================================================*/
	TaskHandle	taskAI = 0;

	TaskHandle	taskAO0 = 0;
	TaskHandle	taskAO1 = 0;

	/*==========================================================================*/
	/*					Task Start                       					    */
	/*==========================================================================*/
	DAQmxCreateTask("", &taskAI);

	DAQmxCreateTask("", &taskAO0);
	DAQmxCreateTask("", &taskAO1);

	DAQmxCreateAIVoltageChan(taskAI, "Dev6/ai2:3", "", DAQmx_Val_Diff, -10.0, 10.0, DAQmx_Val_Volts, "");
	DAQmxCreateAOVoltageChan(taskAO0, "Dev6/ao0", "", 0.0, 5.0, DAQmx_Val_Volts, "");
	DAQmxCreateAOVoltageChan(taskAO1, "Dev6/ao1", "", 0.0, 5.0, DAQmx_Val_Volts, "");

	DAQmxStartTask(taskAI);
	DAQmxStartTask(taskAO0);
	DAQmxStartTask(taskAO1);

	printf("Press any key to start the program.... \n");
	getchar();

	DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 5.0, NULL);
	DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, 2.5, NULL);


	for (int j = 0; j < 1000; j++) {
		DAQmxReadAnalogF64(taskAI, -1, 10.0, DAQmx_Val_GroupByChannel, Vs, 2, &READ, NULL);
		GyroOffset += Vs[0];
	}
	GyroOffset = GyroOffset / 1000;
	printf("Gyro Offset = %20.10f\n", GyroOffset);


	time_init = GetWindowTime();
	time_curr = time_init;


	do
	{

		//[ms] --> [s]
		time = (time_curr - time_init) * 0.001;


		if (time - last_update_time >= 5.0) {
					last_update_time += 5.0;
					n++;
			}
		
		if (time - last_update_time2 >= 10.0) {
			last_update_time2 += 10.0;
			m++;
		}

		/*	Emergency STOP  */
		if (kbhit()) {
			Vcmd = 0;
			key = getchar();
			if (key == 's' || key == 'S') {
				DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 0, NULL);
				DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, 2.5, NULL);
				break;
			}
			else if (key == 'd' || key == 'D') {
				printf("Enter new DEGcmd value (in degrees): ");
				scanf("%lf", &Degcmd);
				printf("Updated DEGcmd = %.2f\n", Degcmd);
			}
		}


		Vcmd = get_pattern_output2(n, 1);
		//Vcmd = freq_swipe(n, Freq2,time, Vstep2, m);
		Vin = Motor_Linearlize(Vcmd) + 2.5;

		/*
		if (Vcmd > 1.5) {
			Vcmd = 1.5;
		}
		else if (Vcmd < -1.5) {
			Vcmd = -1.5;
		} */

		//Vin = Motor_Linearlize(Vcmd) + 2.5;
		DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, Vin, NULL);

		/* DAQ Reading */
		DAQmxReadAnalogF64(taskAI, -1, 10.0, DAQmx_Val_GroupByChannel, Vs, 2, &READ, NULL);

		//printf("%20.10f\n", (Vs[0] - GyroOffset) * gyro2degsec);

		//printf("%20.10f\n", (Vs[1] - 2.5) * potentio2deg);

		/* Memory Write */
		OutTime[count] = time;
		OutVcmd[count] = Vcmd;
		OutData[count] = (Vs[0] - GyroOffset) * gyro2degsec;
		OutP[count] = (Vs[1] - 2.5) * potentio2deg;
		InVcmd[count] = U;


		/* check the simulation time and loop count */
		while (1)
		{
			time_curr = GetWindowTime();

			if (time_curr - time_init - count * SAMPLING_TIME * 1000 >= (SAMPLING_TIME * 1000.0))	break;
		}

	} while (count++ < N_STEP - 1);

	DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 0, NULL);
	DAQmxStopTask(taskAI);
	DAQmxStopTask(taskAO0);
	DAQmxStopTask(taskAO1);


	/* Data Print */


	sprintf(OutFileName, "%1.1f", SAMPLING_FREQ);

	pFile = fopen(strcat(OutFileName, "_data.txt"), "w+t");

	for (idx = 0; idx < N_STEP; idx++)
	{
		fprintf(pFile, "%20.10f %20.10f %20.10f %20.10f %20.10f\n", OutTime[idx], OutVcmd[idx], OutData[idx], OutP[idx], InVcmd[idx]);
	}

	//fcloseall();
	fclose(pFile);


}