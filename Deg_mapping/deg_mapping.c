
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

double angle(int n)
{
	if (n == 1)       // CW (u 키)
		return 2.8;
	else if (n == 2)  // CCW (d 키)
		return 2.2;
	else
		return 2.5;    // 중립
}

double PD_Controller(double DEGcmd, double gyro, double potentiometer, double Kp, double Kd) {
	double potentio2deg = 68.0872;
	double gyro2degpersec = 1000 / 0.67;
	potentiometer = (potentio2deg * potentiometer)-2.5;
	gyro = gyro2degpersec * (gyro-1.32);
	return (Kp * (DEGcmd - potentiometer) + Kd * (-gyro));
}

double get_pattern_output(int n, double Vstep) {
	if (n % 2 == 0) {
		return 0;
	}
	else {
		int k = (n / 4) + 1;
		int sign = (n % 4 == 1) ? 1 : -1;
		return    Vstep+2.5;
	}
}


#define   N_STEP		    (int)   ( FINAL_TIME*SAMPLING_FREQ )
#define   FINAL_TIME		(double)(			60.0 )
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
	double		time_prev = 0.0;
	double		time_curr = 0.0;
	double		time;
	double      time_init;
	double command_set_time = 0.0; 
	char		OutFileName[100] = { "" };

	char		key = "";

	double		Freq = 0.5;
	double		Vstep = 0.2;
	int			n = 0;
	int			m = 0;

	int			idx = 0;
	int			count = 0;

	double potentio2deg = 68.0872;

	unsigned	i = 0;
	double		OutData[N_STEP] = { 0.0, };
	double		OutP[N_STEP] = { 0.0, };
	double		OutTime[N_STEP] = { 0.0, };
	double		OutVcmd[N_STEP] = { 0.0, };
	double      InVcmd[N_STEP] = { 0.0, };

	double		Vcmd = 0.0;
	double		Vin = 0.0;
	double		V = 0.0;
	float64		Vs[2] = { 0.0 };
	int32		READ = 1;

	double		Kp = 58.536;
	double		Kd = 2.331;


	double last_update_time = 0.0;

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



	time_init = GetWindowTime();
	time_curr = time_init;

	do
	{


		//[ms] --> [s]
		time = (time_curr - time_init) * 0.001;

		time_prev = time_curr;

		if (time - command_set_time >= 0.3) {
			n = 0;
		}

		if (time - last_update_time >= 0.5) {
			last_update_time += 0.5;
			m++;
		}

		/*	Emergency STOP  */
		if (kbhit()) {
			key = getchar();
			if (key == 's' || key == 'S') {
				DAQmxWriteAnalogScalarF64(taskAO0, 1.0, 5.0, 0, NULL);
				DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, 2.5, NULL);
				break;
			}
			else if (key == 'u' || key == 'U') {
				n = 1;
				command_set_time = time; 
			}
			else if (key == 'd' || key == 'D') {
				n = 2;
				command_set_time = time; 
			}
		}

		//Vcmd = PD_Controller(60, Vs[0], Vs[1], Kp, Kd);
		Vcmd = get_pattern_output(m, Vstep);
		Vin = Motor_Linearlize(Vcmd);
		DAQmxWriteAnalogScalarF64(taskAO1, 1.0, 5.0, Vin, NULL);

		/* DAQ Reading */
		DAQmxReadAnalogF64(taskAI, -1, 10.0, DAQmx_Val_GroupByChannel, Vs, 2, &READ, NULL);

		printf("%20.10f", Vcmd);

		/* Memory Write */
		OutTime[count] = time;
		OutVcmd[count] = Vcmd;
		OutData[count] = Vs[0];
		OutP[count] = Vs[1]*potentio2deg;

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
		fprintf(pFile, "%20.10f %20.10f %20.10f %20.10f\n", OutTime[idx], OutVcmd[idx], OutData[idx], OutP[idx]);
	}

	//fcloseall();
	fclose(pFile);


}