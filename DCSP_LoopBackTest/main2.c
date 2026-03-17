//#define _CRT_SECURE_NO_WARNINGS
//
//#include <stdio.h>
//#include <stdlib.h>
//#include <math.h>
//#include <windows.h>
//#include <time.h>
//#include "../include/NIDAQmx.h"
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
//#define   N_STEP		    (int)   ( FINAL_TIME*SAMPLING_FREQ )
//#define   FINAL_TIME		(double)(			    30.0 )
//#define   SAMPLING_FREQ		(double)(               200 )
//#define   SAMPLING_TIME     (double)( 1.0/SAMPLING_FREQ )
//#define   UNIT_PI			(double)( 3.14159265358979  )
//
//// ------------------------------------------------------------------------------------------
//
//void main(void)
//{
//	FILE* pFile;
//
//	double		time_prev = 0.0;
//	double		time_curr = 0.0;
//	double		time;
//	double      time_init;
//	char		OutFileName[100] = { "" };
//
//	double		Freq = 1.0;
//
//	int			idx = 0;
//	int			count = 0;
//
//	unsigned	i = 0;
//	double		Standard = 2.5;
//	//double		Node_1[N_STEP] = { 0.0, };
//	double		Node_2[N_STEP] = { 0.0, };
//	//double		Node_3[N_STEP] = { 0.0, };
//	//double		Node_4[N_STEP] = { 0.0, };
//	double		OutTime[N_STEP] = { 0.0, };
//
//	double		Vcmd = 0.0;
//	float64		Vin[1] = { 0.0 };
//	int32		READ = 1;
//
//	TaskHandle	taskAI = 0;
//	TaskHandle	taskAO = 0;
//
//	DAQmxCreateTask("", &taskAI);
//	DAQmxCreateTask("", &taskAO);
//
//	DAQmxCreateAIVoltageChan(taskAI, "Dev5/ai0", "", DAQmx_Val_RSE, -10.0, 10.0, DAQmx_Val_Volts, "");
//	DAQmxCreateAOVoltageChan(taskAO, "Dev5/ao0", "", 0.0, 5.0, DAQmx_Val_Volts, "");
//
//	DAQmxStartTask(taskAI);
//	DAQmxStartTask(taskAO);
//
//	printf("Press any key to start the program.... \n");
//	getchar();
//
//	time_init = GetWindowTime();
//	time_curr = time_init;
//
//	do
//	{
//		//[ms] --> [s]
//		time = (time_curr - time_init) * 0.001;
//
//		time_prev = time_curr;
//
//
//
//		/* DAQ Reading */
//		DAQmxReadAnalogF64(taskAI, -1, 10.0, DAQmx_Val_GroupByChannel, Vin, 1, &READ, NULL);
//
//		//Node_1[count] = Vin[0];
//		Node_2[count] = Vin[0];
//		Vcmd = Standard + Vin[0];
//
//		DAQmxWriteAnalogScalarF64(taskAO, 1.0, 5.0, Vcmd, NULL);
//
//		//DAQmxReadAnalogF64(taskAI, -1, 10.0, DAQmx_Val_GroupByChannel, Vin, 1, &READ, NULL);
//
//		OutTime[count] = time;
//		//Node_3[count] = Vcmd;
//		//Node_4[count] = Vin[2];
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
//	DAQmxStopTask(taskAI);
//	DAQmxStopTask(taskAO);
//
//	/* Data Print */
//
//	sprintf(OutFileName, "%1.1f", SAMPLING_FREQ);
//
//	pFile = fopen(strcat(OutFileName, "_data.out"), "w+t");
//
//	for (idx = 0; idx < N_STEP; idx++)
//	{
//		//fprintf(pFile, "%20.10f %20.10f %20.10f %20.10f %20.10f\n", OutTime[idx], Node_1[idx], Node_2[idx], Node_3[idx], Node_4[idx]);
//		fprintf(pFile, "%20.10f %20.10f\n", OutTime[idx], Node_2[idx]);
//	}
//
//	//fcloseall();
//	fclose(pFile);
//
//}


#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include <time.h>
#include "../include/NIDAQmx.h"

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

double GetWindowTime(void)
{
	LARGE_INTEGER	liEndCounter, liFrequency;

	QueryPerformanceCounter(&liEndCounter);
	QueryPerformanceFrequency(&liFrequency);

	return(liEndCounter.QuadPart / (double)(liFrequency.QuadPart) * 1000.0);
}; //ms 단위로 읽어옴

#define   N_STEP		    (int)   ( FINAL_TIME*SAMPLING_FREQ )
#define   FINAL_TIME		(double)(			210.0 )
#define   SAMPLING_FREQ		(double)(               50 )
#define   SAMPLING_TIME     (double)( 1.0/SAMPLING_FREQ )
#define   UNIT_PI			(double)( 3.14159265358979  )

// ------------------------------------------------------------------------------------------

void main(void)
{
	FILE* pFile;

	double		time_prev = 0.0;
	double		time_curr = 0.0;
	double		time;
	double      time_init;
	char		OutFileName[100] = { "" };

	double		Freq = 1.0;

	int			idx = 0;
	int			count = 0;

	unsigned	i = 0;
	//double		Standard = 2.5;
	double		OutData[N_STEP] = { 0.0, };
	//double		InData[N_STEP] = { 0.0, };
	double		OutTime[N_STEP] = { 0.0, };
	double		OutVcmd[N_STEP] = { 0.0, };
	//double		Vs[N_STEP] = { 0.0, };

	double		Vcmd = 0.0;
	float64		Vs =  0.0 ;
	int32		READ = 1;

	double Vstep = 0.05;
	int n = 0;
	double last_update_time = 0.0;

	TaskHandle	taskAI = 0;
	TaskHandle	taskAO0 = 0;
	TaskHandle	taskAO1 = 0;

	DAQmxCreateTask("", &taskAI);
	DAQmxCreateTask("", &taskAO0);
	DAQmxCreateTask("", &taskAO1);

	DAQmxCreateAIVoltageChan(taskAI, "Dev6/ai2", "", DAQmx_Val_Diff, -10.0, 10.0, DAQmx_Val_Volts, "");
	DAQmxCreateAOVoltageChan(taskAO0, "Dev6/ao0", "", 0.0, 5.0, DAQmx_Val_Volts, "");
	DAQmxCreateAOVoltageChan(taskAO1, "Dev6/ao1", "", 0.0, 5.0, DAQmx_Val_Volts, "");

	DAQmxStartTask(taskAI);
	DAQmxStartTask(taskAO0);
	DAQmxStartTask(taskAO1);

	printf("Press any key to start the program.... \n");
	getchar();

	DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 5.0, NULL);

	time_init = GetWindowTime();
	time_curr = time_init;

	do
	{
		if (kbhit()) {
			if(getchar() == 's'||'S')
				DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 0, NULL);
				DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, 2.5, NULL);
			break;
		}

		//[ms] --> [s]
		time = (time_curr - time_init) * 0.001;

		time_prev = time_curr;

		if (time - last_update_time >= 1.0) {
			last_update_time += 1.0;
			n++;
		}



		/* DAQ Writing : Analog Output */
		Vcmd = get_pattern_output(n, Vstep);
		//InData[count] = Vin[0];

		DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, Vcmd, NULL);


		/* DAQ Reading */

		DAQmxReadAnalogScalarF64(taskAI, 10.0, &Vs, NULL);


		/* Memory Write */
		OutTime[count] = time;
		OutVcmd[count] = Vcmd;
		OutData[count] = Vs;

		/* check the simulation time and loop count */
		while (1)
		{
			time_curr = GetWindowTime();

			if (time_curr - time_prev >= (SAMPLING_TIME * 1000.0))	break;
		}

	} while (count++ < N_STEP - 1);

	DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 0, NULL);
	DAQmxStopTask(taskAI);
	DAQmxStopTask(taskAO0);
	DAQmxStopTask(taskAO1);


	/* Data Print */


	sprintf(OutFileName, "%1.1f", SAMPLING_FREQ);

	pFile = fopen(strcat(OutFileName, "_data.out"), "w+t");

	for (idx = 0; idx < N_STEP; idx++)
	{
		fprintf(pFile, "%20.10f %20.10f %20.10f\n", OutTime[idx], OutVcmd[idx], OutData[idx]);
	}

	//fcloseall();
	fclose(pFile);


}