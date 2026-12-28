#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include <vector>
#include <string>
#include "Device.h"

#define INITIAL_DEVICE_COUNT 5
#define MAX_DEVICE_COUNT 1000

extern std::vector<Device> devices;

extern int pass_count;
extern int fail_count;
extern int tested;

extern float avg_temp;
extern float max_temp;
extern float yield_rate;

int initializeDevices(void);
void releaseDevices(void);
int getDeviceCount(void);
Device *findDeviceByName(const std::string &target);
int findDeviceIndexByName(const std::string &target);
void searchDevice(void);
void addDeviceMenu(void);
int deleteDeviceAt(int index);
void deleteDeviceMenu(void);
void updateDevice(Device *d,float new_temp,float new_volt,int new_speed);
void updateDeviceMenu(void);
void showDeviceInfo(const Device *d);
void runTest(void);
int testDevice(Device *d);
void showReport(void);
void showDataAnalysis(void);
void showDeviceStatus(const Device *d);
void showAllDeviceStatus(void);
int readLine(char input[], int size);
#endif
