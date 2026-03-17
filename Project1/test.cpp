#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include <time.h>
#include "../include/NIDAQmx.h"
#include <conio.h>

double GetWindowTime(void)
{
    LARGE_INTEGER   liEndCounter, liFrequency;

    QueryPerformanceCounter(&liEndCounter);
    QueryPerformanceFrequency(&liFrequency);

    return(liEndCounter.QuadPart / (double)(liFrequency.QuadPart) * 1000.0);
};

#define   N_STEP          (int)   ( FINAL_TIME*SAMPLING_FREQ )
#define   FINAL_TIME      (double)(            20.0 )
#define   SAMPLING_FREQ      (double)(               200 )
#define   SAMPLING_TIME     (double)( 1.0/SAMPLING_FREQ )
#define   UNIT_PI         (double)( 3.14159265358979  )

// ------------------------------------------------------------------------------------------

void main(void)
{
    FILE* pFile;

    double      time_init = 0.0;
    double      time_curr = 0.0;
    double      time;
    char      OutFileName[100] = { "" };

    double      Freq = 5.0;      // [rad/s]

    int         idx = 0;
    int         count = 0;
    int         DIR = 0;

    unsigned   i = 0;

    double      Vcmd = 0.0;


    TaskHandle   DIR_PIN = 0;
    TaskHandle   PWM_PIN = 0;

    DAQmxCreateTask("", &DIR_PIN);
    DAQmxCreateTask("", &PWM_PIN);

    DAQmxCreateAOVoltageChan(DIR_PIN, "Dev7/ao1", "", 0.0, 5.0, DAQmx_Val_Volts, "");
    DAQmxCreateAOVoltageChan(PWM_PIN, "Dev7/ao0", "", 0.0, 5.0, DAQmx_Val_Volts, "");

    DAQmxStartTask(DIR_PIN);
    DAQmxStartTask(PWM_PIN);

    printf("Press any key to start the program.... \n");
    getchar();

    time_init = GetWindowTime();
    time_curr = time_init;

    do
    {
        if (!_kbhit()) {
            time = (time_curr - time_init) * 0.001;

            /* DAQ Writing : Analog Output */
            Vcmd = 1.0 * (sin(Freq * time));

            if (Vcmd >= 0.0)
                DIR = 5;
            else
            {
                DIR = 0;
                Vcmd = -Vcmd;
            }

            DAQmxWriteAnalogScalarF64(DIR_PIN, 1.0, 5.0, DIR, NULL);
            DAQmxWriteAnalogScalarF64(PWM_PIN, 1.0, 5.0, Vcmd, NULL);

            printf("For Debug\nVcmd: %.4f\tDIR: %d\n", Vcmd, DIR);


            /* check the simulation time and loop count */
            while (1)
            {
                time_curr = GetWindowTime();

                if (time_curr - time_init - count * SAMPLING_TIME * 1000.0 >= (SAMPLING_TIME * 1000.0))   break;
            }
        }
        else {

        }

    } while (count++ < N_STEP - 1);


    DAQmxWriteAnalogScalarF64(DIR_PIN, 1.0, 5.0, DIR, NULL);
    DAQmxWriteAnalogScalarF64(PWM_PIN, 1.0, 5.0, 0, NULL);

    DAQmxStopTask(DIR_PIN);
    DAQmxStopTask(PWM_PIN);

    /* Data Print */

    /*printf(OutFileName, "%1.1f", Freq);

    pFile = fopen(strcat(OutFileName, "_data.out"), "w+t");

    for (idx = 0; idx < N_STEP; idx++)
    {
       fprintf(pFile, "%20.10f %20.10f %20.10f\n", OutTime[idx], OutVcmd[idx], OutData[idx]);
    }*/

    // fcloseall();

}