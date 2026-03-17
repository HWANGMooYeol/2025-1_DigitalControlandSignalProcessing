
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include <time.h>
#include "../../include/NIDAQmx.h"

double get_pattern_output(int n, double Vstep) {
	if (n % 2 == 0) {
		return 0;
	}
	else {
		int k = (n / 4) + 1;
		int sign = (n % 4 == 1) ? 1 : -1;
		return sign * k * Vstep;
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
#define   FINAL_TIME		(double)(			180.0 )
#define   SAMPLING_FREQ		(double)(            200 )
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

	char key = "";

	double		Freq = 1.0;

	int			idx = 0;
	int			count = 0;

	unsigned	i = 0;
	double		OutData[N_STEP] = { 0.0, };
	double		OutDeg[N_STEP] = { 0.0, };
	double		OutTime[N_STEP] = { 0.0, };
	double		OutVcmd[N_STEP] = { 0.0, };

	double		Vcmd = 0.0;
	double		Vs = 0.0;
	double		Vin = 0.0;
	int32		READ = 1;

	double Vstep = 0.05;
	int n = 1;
	double last_update_time = 0.0;

	double     gyro2degsec = 1000 / 0.67;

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
			key = getchar();
			if (key == 's' || key == 'S') {
				DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 0, NULL);
				DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, 2.5, NULL);
				break;
			}
		}


		//[ms] --> [s]
		time = (time_curr - time_init) * 0.001;

		time_prev = time_curr;

		if (time - last_update_time >= 1.0) {
			last_update_time += 1.0;
			n++;
		}


		Vcmd = get_pattern_output(n, Vstep);
		Vin = Vcmd + 2.5;
		//printf("Vcmd = %f \n",Vcmd);

		/* DAQ Writing : Analog Output */
		/*
		if (Vcmd >= 2.6) {
			//Vin = 0.1944* pow(Vcmd, 3) -1.7748* pow(Vcmd, 2) +5.9972*Vcmd -4.2617;
			//Vin = 0.03888 * pow(Vcmd, 3) - 0.48792 * pow(Vcmd, 2) + 2.88033 * Vcmd - 2.12382;
			Vin = 0.92105 * Vcmd + 0.35527;
		}
		else if (Vcmd <= 2.4) {
			//Vin = 0.1944 * pow(Vcmd, 3) - 1.1041 * pow(Vcmd, 2) + 2.7741 * Vcmd - 0.6353;;
			//Vin = 0.03888 * pow(Vcmd, 3) - 0.09525 * pow(Vcmd, 2) + 0.91697 * Vcmd + 0.11047;
			Vin = 0.92105 * Vcmd + 0.08948;
		}
		else if (4.5 < Vcmd || Vcmd < 0.5) {
			Vin = 2.5;
		}
		else if (2.55 >= Vcmd && Vcmd >= 2.45) {
			Vin = 2.5;
		}
		*/

		//if (Vcmd < 4 && Vcmd >= 2.6)
		//{
		//	//Vs = -0.01736111 * Vcmd * Vcmd + 0.65277778 * Vcmd + 1.17013889;
		//	Vin = 0.10204 * Vcmd * Vcmd + 0.18367 * Vcmd + 1.63265;
		//}
		//else if (Vcmd > 1 && Vcmd <= 2.4) {
		//	//Vs = 0.54166667 * Vcmd + 1.0;
		//	Vin = -0.15306 * Vcmd * Vcmd + 1.41327 * Vcmd - 0.26020;
		//}
		//else {
		//	Vin = 2.5;
		//}

		//printf("Vin = %f \n", Vin);

		//InData[count] = Vin[0];

		DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, Vin, NULL);


		/* DAQ Reading */

		DAQmxReadAnalogScalarF64(taskAI, 10.0, &Vs, NULL);


		/* Memory Write */
		OutTime[count] = time;
		OutVcmd[count] = Vcmd;
		//OutData[count] = (Vs-1.32);
		OutData[count] = (Vs - 1.32) * gyro2degsec;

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