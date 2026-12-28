#include "SelfTest.h"
#include "TestUtils.h"

#include <stdio.h>
#include <string>

struct FloatTestCase
{
    float input;
    int expected;
};

struct IntTestCase
{
    int input;
    int expected;
};

int checkTestResult(const std::string &test_name,
                    int actual, int expected);

void testTemperatureFunction(int *pass, int *fail);
void testVoltageFunction(int *pass, int *fail);
void testFanSpeedFunction(int *pass, int *fail);
void testStatusFlags(int *pass, int *fail);

void runSelfTest(void)
{
    int test_pass = 0;
    int test_fail = 0;

    printf("\n===== Software Self-Test =====\n");

    testTemperatureFunction(&test_pass,&test_fail);
	testVoltageFunction(&test_pass,&test_fail);
	testFanSpeedFunction(&test_pass,&test_fail);
	testStatusFlags(&test_pass,&test_fail);


    int total;
    float pass_rate;
	
	total = test_pass+test_fail;
    pass_rate=calculateYield(test_pass,total);
    printf("Total Cases: %d\n",total);
    printf("PASS: %d\n",test_pass);
    printf("FAIL: %d\n",test_fail);
    printf("Pass Rate: %.2f%% \n",pass_rate);

    if (test_fail==0)
	{
	    printf("Overall Result: PASS\n");
	}
	else
	{
	    printf("Overall Result: FAIL\n");
	}
}

void testTemperatureFunction(int *pass, int *fail)
{
    printf("\n===== Temperature Unit Test =====\n");

    FloatTestCase cases[] =
    {
        {-0.1f, 0},
        {0.0f, 1},
        {0.1f, 1},
        {65.5f, 1},
        {79.9f, 1},
        {80.0f, 0},
        {80.1f, 0}
    };

    int count = sizeof(cases) / sizeof(cases[0]);

    for (int i = 0; i < count; i++)
    {
        int actual;
        actual = checkTemperature(cases[i].input);
       
       std::string test_name =
        "Temperature Case " + std::to_string(i + 1);

    	int result=checkTestResult(test_name,actual,cases[i].expected);

        if(result == 1){
        	(*pass)++;
		}
		else{
			(*fail)++;
		}
    }
}

void testVoltageFunction(int *pass, int *fail)
{
    printf("\n===== Voltage Unit Test =====\n");

    FloatTestCase cases[] =
    {
        {11.3f, 0},
        {11.4f, 1},
        {11.5f, 1},
        {12.0f, 1},
        {12.5f, 1},
        {12.6f, 1},
        {12.7f, 0}
    };

	int count = sizeof(cases) / sizeof(cases[0]);

    for (int i = 0; i < count; i++)
    {
        int actual;
        actual = checkVoltage(cases[i].input);
       
       std::string test_name =
        "Voltage Case " + std::to_string(i + 1);

    	int result=checkTestResult(test_name,actual,cases[i].expected);

        if(result == 1){
        	(*pass)++;
		}
		else{
			(*fail)++;
		}
    }
}

void testFanSpeedFunction(int *pass, int *fail)
{
    printf("\n===== Fan Speed Unit Test =====\n");

    IntTestCase cases[] =
    {
        {0, 0},
        {1499, 0},
        {1500, 1},
        {1501, 1},
        {2500, 1}
    };

	int count = sizeof(cases) / sizeof(cases[0]);

    for (int i = 0; i < count; i++)
    {
        int actual;
        actual = checkFanSpeed(cases[i].input);
       
       std::string test_name =
        "Fan Speed  Case " + std::to_string(i + 1);

    	int result=checkTestResult(test_name,actual,cases[i].expected);

        if(result == 1){
        	(*pass)++;
		}
		else{
			(*fail)++;
		}
    }
}

void testStatusFlags(int *pass, int *fail)
{
    printf("\n===== Status Flag Unit Test =====\n");

    unsigned int status = STATUS_POWER_ON;

    int actual;
    int result;

    setFlag(&status, STATUS_TEMP_ERROR);
	actual = hasFlag(status, STATUS_TEMP_ERROR);
	result = checkTestResult("Flag Case 1", actual, 1);
	
	if(result==1){
		(*pass)++;
	}
	else{
		(*fail)++;
	}

    clearFlag(&status, STATUS_TEMP_ERROR);
	actual = hasFlag(status, STATUS_TEMP_ERROR);
	result = checkTestResult("Flag Case 2", actual, 0);
	
	if(result==1){
		(*pass)++;
	}
	else{
		(*fail)++;
	}
    toggleFlag(&status, STATUS_FAN_ERROR);
	actual = hasFlag(status, STATUS_FAN_ERROR);
	result = checkTestResult("Flag Case 3", actual, 1);
	
	if(result==1){
		(*pass)++;
	}
	else{
		(*fail)++;
	}
    toggleFlag(&status, STATUS_FAN_ERROR);
	actual = hasFlag(status, STATUS_FAN_ERROR);
	result = checkTestResult("Flag Case 4", actual, 0);
	
	if(result==1){
		(*pass)++;
	}
	else{
		(*fail)++;
	}
    actual = hasFlag(status, STATUS_VOLT_ERROR );
	result = checkTestResult("Flag Case 5", actual, 0);
	
	if(result==1){
		(*pass)++;
	}
	else{
		(*fail)++;
	}
}

int checkTestResult(
    const std::string &test_name,
    int actual,
    int expected)
{
    printf("%s: ", test_name.c_str());

    if(actual==expected){
    	printf("PASS\n");
    	return 1;
	}
	else{
		printf("FAIL\n");
		printf("Expected: %d, Actual: %d\n",expected,actual);
    	return 0;
	}
}

