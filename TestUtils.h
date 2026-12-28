#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#define STATUS_POWER_ON   (1u << 0)
#define STATUS_TEMP_ERROR (1u << 1)
#define STATUS_VOLT_ERROR (1u << 2)
#define STATUS_FAN_ERROR  (1u << 3)
#define STATUS_TEST_DONE  (1u << 4)

#define STATUS_ERROR_MASK \
    (STATUS_TEMP_ERROR | \
     STATUS_VOLT_ERROR | \
     STATUS_FAN_ERROR)

#define STATUS_RESULT_MASK \
    (STATUS_ERROR_MASK | STATUS_TEST_DONE)
    
int checkTemperature(float temp);
int checkVoltage(float voltage);
int checkFanSpeed(int speed);

int checkFinalResult(int temp_pass,
                     int voltage_pass,
                     int fan_pass);

float calculateAverage(float total, int count);
float calculateYield(int pass, int count);

float calculateArrayAverage(
    const float *arr, int count
);

float findArrayMax(
    const float *arr, int count
);

float findArrayMin(
    const float *arr, int count
);

int countAboveThreshold(
    const float *arr,
    int count,
    float threshold
);

void analyzeArray(
    const float *arr,
    int count,
    float *avg,
    float *max,
    float *min
);

void setFlag(unsigned int *status,
             unsigned int mask);

void clearFlag(unsigned int *status,
               unsigned int mask);

void toggleFlag(unsigned int *status,
                unsigned int mask);

int hasFlag(unsigned int status,
            unsigned int mask);


#endif
