#include "TestUtils.h"
#include <stddef.h>

int checkTemperature(float temp)
{
    if (temp>=0 && temp<80){
        	return 1;
		}
		else{
			return 0;
		}
}

int checkVoltage(float voltage)
{
    if (voltage>=11.4f && voltage<=12.6f){
        	return 1;
		}
		else{
			return 0;
		}
}

int checkFanSpeed(int speed)
{
    if (speed>=1500){
        	return 1;
		}
		else{
			return 0;
		}
}

int checkFinalResult(int temp_pass,
                     int voltage_pass,
                     int fan_pass)
{
    int all_pass=temp_pass+voltage_pass+fan_pass;
        if (all_pass==3){
        	return 1;
		}
		else{
			return 0;
		}
}

float calculateAverage(float total, int count)
{
    return total/count;
}

float calculateYield(int pass, int count)
{
    if (count <= 0)
    {
        return 0.0f;
    }

    return (float)pass / count * 100.0f;
}

float calculateArrayAverage(
    const float *arr,
    int count
){
    int i;
    float total = 0.0f;

    if (count <= 0)
    {
        return 0.0f;
    }

    for (i=0;i<count;i++){
    	total+=*(arr+i);
	}
	return (float)total/count;
}

float findArrayMax(
    const float *arr,
    int count
){
    int i;

    if (count <= 0)
    {
        return 0.0f;
    }

    float max_value = *arr;

	for (i = 1; i < count; i++){
	    if (max_value < arr[i]){
	        max_value = arr[i];
	    }
	}
	
	return max_value;
}

float findArrayMin(
    const float *arr,
    int count
){
    int i;

    if (count <= 0)
    {
        return 0.0f;
    }

	float min_value = *arr;
	
	for (i = 1; i < count; i++){
	    if (min_value > arr[i]){
	        min_value = arr[i];
	    }
	}
	
	return min_value;
}

int countAboveThreshold(
    const float *arr,
    int count,
    float threshold
){
    int i;
    int result = 0;

    for (i=0;i<count;i++){
    	if (*(arr+i)>=threshold){
    		result+=1;
		}
	}

    return result;
}

void analyzeArray(
    const float *arr,
    int count,
    float *avg,
    float *max,
    float *min
){
    *avg=calculateArrayAverage(arr,count);
    *max=findArrayMax(arr,count);
    *min=findArrayMin(arr,count);
}

void setFlag(unsigned int *status,
             unsigned int mask)
{
    if (status == NULL)
    {
        return;
    }

    *status |= mask;
}

void clearFlag(unsigned int *status,
               unsigned int mask)
{
    if (status == NULL)
    {
        return;
    }

    *status &= ~mask;
}

void toggleFlag(unsigned int *status,
                unsigned int mask)
{
    if (status == NULL)
    {
        return;
    }

    *status ^= mask;
}

int hasFlag(unsigned int status,
            unsigned int mask)
{
    if ((status & mask) != 0)
	{
	    return 1;
	}
    else{
    	return 0;
	} 
}
