#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include <time.h>
#include "../include/NIDAQmx.h"

double GetWindowTime(void)
{
	LARGE_INTEGER	liEndCounter, liFrequency;

	QueryPerformanceCounter(&liEndCounter);
	QueryPerformanceFrequency(&liFrequency);

	return(liEndCounter.QuadPart / (double)(liFrequency.QuadPart) * 1000.0);  
}; //ms 단위로 읽어옴

#define   N_STEP		    (int)   ( FINAL_TIME*SAMPLING_FREQ )
#define   FINAL_TIME		(double)(				10.0 )
#define   SAMPLING_FREQ		(double)(               200 )
#define   SAMPLING_TIME     (double)( 1.0/SAMPLING_FREQ )
#define   UNIT_PI			(double)( 3.14159265358979  )

// ------------------------------------------------------------------------------------------

void main(void)
{
	FILE*		pFile;

	double		time_prev = 0.0;
	double		time_curr = 0.0;
	double		time;
	double      time_init;
	char		OutFileName[100] = { "" };

	double		Freq = 1.0;

	int			idx = 0;
	int			count = 0;

	unsigned	i = 0;
	double		Standard = 2.5;
	double		OutData[N_STEP] = { 0.0, };
	double		InData[N_STEP] = { 0.0, };
	double		OutTime[N_STEP] = { 0.0, };
	double		OutVcmd[N_STEP] = { 0.0, };
	double		Node_1[N_STEP] = { 0.0, };

	double		Vcmd = 0.0;
	float64		Vin[3] = { 0.0 };
	int32		READ = 1;

	TaskHandle	taskAI = 0;
	TaskHandle	taskAO = 0;

	DAQmxCreateTask("", &taskAI);
	DAQmxCreateTask("", &taskAO);

	DAQmxCreateAIVoltageChan(taskAI, "Dev3/ai0:2", "", DAQmx_Val_RSE, -10.0, 10.0, DAQmx_Val_Volts, "");
	DAQmxCreateAOVoltageChan(taskAO, "Dev3/ao0", "", 0.0, 5.0, DAQmx_Val_Volts, "");

	DAQmxStartTask(taskAI);
	DAQmxStartTask(taskAO);

	printf("Press any key to start the program.... \n");
	getchar();

	time_init = GetWindowTime();
	time_curr = time_init;

	do
	{
		//[ms] --> [s]
		time = (time_curr - time_init) * 0.001;

		time_prev = time_curr;

		

		/* DAQ Reading */
		DAQmxReadAnalogF64(taskAI, -1, 10.0, DAQmx_Val_GroupByChannel,Vin, 2, &READ, NULL);

		/* DAQ Writing : Analog Output */
		Vcmd = Standard + Vin[0];
		InData[count] = Vin[0];

		DAQmxWriteAnalogScalarF64(taskAO, 1.0, 5.0, Vcmd, NULL);

		DAQmxReadAnalogF64(taskAI, -1, 10.0, DAQmx_Val_GroupByChannel, Vin, 2, &READ, NULL);






		/* Memory Write */
		OutTime[count] = time;
		OutVcmd[count] = Vcmd;
		OutData[count] = Vin[1];
		Node_1[count] = Vin[2];

		/* check the simulation time and loop count */
		while (1)
		{
			time_curr = GetWindowTime();

			if (time_curr - time_prev >= (SAMPLING_TIME * 1000.0))	break;
		}

	} while (count++ < N_STEP - 1);

	DAQmxStopTask(taskAI);
	DAQmxStopTask(taskAO);

	/* Data Print */

	sprintf(OutFileName, "%1.1f", SAMPLING_FREQ);

	pFile = fopen(strcat(OutFileName, "_data.out"), "w+t");

	for (idx = 0; idx < N_STEP; idx++)
	{
		fprintf(pFile, "%20.10f %20.10f %20.10f %20.10f %20.10f\n", OutTime[idx], OutVcmd[idx], InData[idx], OutData[idx]);
	}

	 //fcloseall();
	 fclose(pFile);

}