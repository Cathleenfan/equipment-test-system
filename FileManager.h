#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>

#define DEVICE_FILE "devices.csv"
#define REPORT_FILE "test_report.csv"

int saveDevicesToCSV(const std::string &filename);
int loadDevicesFromCSV(const std::string &filename);
void saveDeviceMenu(void);
void loadDeviceMenu(void);
int exportTestReport(const std::string &filename);
void exportReportMenu(void);
void automaticTestWorkflow(void);

#endif
