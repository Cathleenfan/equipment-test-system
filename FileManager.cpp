#include "FileManager.h"
#include "Equipment.h"
#include "SystemState.h"
#include "TestUtils.h"

#include <stdio.h>
#include <string.h>
#include <fstream>
#include <sstream>
#include <exception>
#include <cmath>

int saveDevicesToCSV(const std::string &filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        printf("Open failed.\n");
        return 0;
    }

    file << "ID,Name,Temperature,Voltage,FanSpeed\n";

    for (int i = 0; i < getDeviceCount(); i++)
    {
        file << devices[i].getId() << ","
             << devices[i].getName() << ","
             << devices[i].getTemperature() << ","
             << devices[i].getVoltage() << ","
             << devices[i].getFanSpeed() << "\n";
    }

    file.close();

    if (file.fail())
    {
        printf("File write failed.\n");
        return 0;
    }

    return 1;
}

int loadDevicesFromCSV(const std::string &filename)
{
    std::ifstream file(filename);

    if (!file.is_open())
    {
        printf("Open failed.\n");
        return 0;
    }

    std::vector<Device> loaded_devices;

    std::string line;

    if (!std::getline(file, line))
    {
        printf("Empty file.\n");
        return 0;
    }

    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }

    if (line != "ID,Name,Temperature,Voltage,FanSpeed")
    {
        printf("Invalid CSV header.\n");
        return 0;
    }

    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (line.empty())
        {
            continue;
        }

        std::stringstream ss(line);

        std::string id_text;
        std::string name_text;
        std::string temp_text;
        std::string volt_text;
        std::string speed_text;

		if (!std::getline(ss, id_text, ',') ||
		    !std::getline(ss, name_text, ',') ||
		    !std::getline(ss, temp_text, ',') ||
		    !std::getline(ss, volt_text, ',') ||
		    !std::getline(ss, speed_text))
		{
		    printf("Invalid CSV data.\n");
		    return 0;
		}
		
		if (speed_text.find(',') != std::string::npos)
		{
		    printf("Invalid CSV columns.\n");
		    return 0;
		}
		
		int id;
		float temp;
		float volt;
		int speed;
		
		try
		{
		    size_t pos;
		
		    id = std::stoi(id_text, &pos);
		    if (pos != id_text.size())
		    {
		        return 0;
		    }
		
		    temp = std::stof(temp_text, &pos);
		    if (pos != temp_text.size())
		    {
		        return 0;
		    }
		
		    volt = std::stof(volt_text, &pos);
		    if (pos != volt_text.size())
		    {
		        return 0;
		    }
		
		    speed = std::stoi(speed_text, &pos);
		    if (pos != speed_text.size())
		    {
		        return 0;
		    }
		}
		catch (const std::exception &e)
		{
		    printf("Invalid CSV number.\n");
		    return 0;
		}
		
		if (id <= 0 ||
		    name_text.empty() ||
		    name_text.size() > 19 ||
		    name_text.find('"') != std::string::npos ||
		    !std::isfinite(temp) ||
		    !std::isfinite(volt) ||
		    temp < 0 ||
		    volt < 0 ||
		    speed < 0)
		{
		    printf("Invalid device data.\n");
		    return 0;
		}
		
		if (loaded_devices.size() >= MAX_DEVICE_COUNT)
		{
		    printf("Device limit reached.\n");
		    return 0;
		}

		for (size_t i = 0; i < loaded_devices.size(); i++)
		{
			if (loaded_devices[i].getId()==id || loaded_devices[i].getName()==name_text)
		    {
		        printf("Duplicate device ID or name.\n");
		        return 0;
		    }
		}
        Device new_device(id,name_text,temp,volt,speed);
        loaded_devices.push_back(new_device);
    } 

    if (file.bad() || !file.eof())
    {
        printf("File read failed.\n");
        return 0;
    }

    devices = loaded_devices;

    tested=0;

    if (system_state==STATE_COMPLETED){
    	changeState(STATE_IDLE);
	}

    return 1;
}

void saveDeviceMenu(void)
{
    if (saveDevicesToCSV(DEVICE_FILE))
    {
        printf("Devices saved successfully.\n");
        printf("Total Devices: %d\n", getDeviceCount());
    }
    else
    {
        printf("Save failed.\n");
    }
}

void loadDeviceMenu(void)
{
    char input[100];

    printf("Replace current devices? (y/n): ");

    if (!readLine(input, sizeof(input)))
        return;

    if (strcmp(input, "y") != 0 &&
        strcmp(input, "Y") != 0)
    {
        printf("Load cancelled.\n");
        return;
    }

    if (loadDevicesFromCSV(DEVICE_FILE))
    {
        printf("Devices loaded successfully.\n");
        printf("Total Devices: %d\n", getDeviceCount());
    }
    else
    {
        printf("Load failed.\n");
    }
}

int exportTestReport(const std::string &filename)
{
	if(tested==0){
	return 0;	
	}
    std::ofstream file(filename);
    if (!file.is_open())
    {
        printf("Open failed.\n");
        return 0;
    }

    file << "ID,Name,Temperature,Voltage,FanSpeed,Result\n";
	

    for (int i = 0; i < getDeviceCount(); i++)
    {
    	unsigned int status = devices[i].getStatus();
		std::string result;
		result= hasFlag(status, STATUS_ERROR_MASK)==0?"PASS":"FAIL";
		
        file << devices[i].getId() << ","
             << devices[i].getName() << ","
             << devices[i].getTemperature() << ","
             << devices[i].getVoltage() << ","
             << devices[i].getFanSpeed() << ","
             << result << "\n";
    }

    file.close();

    if (file.fail())
    {
        printf("File write failed.\n");
        return 0;
    }

    return 1;
}

void exportReportMenu(void)
{
    if(exportTestReport(REPORT_FILE)){
    	printf("Test report exported successfully.\n");
    }
    else
    {
        printf("Export failed.\n");
    }
}

void automaticTestWorkflow(void)
{
    char input[100];

    printf("\n===== Automatic Test Workflow =====\n");

    if (system_state==STATE_ERROR){
    	printf("state ERROE!\n");
    	return;
	}
	
    printf("Replace current devices? (y/n): ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }

    if (strcmp(input, "y") != 0 &&
        strcmp(input, "Y") != 0)
    {
        printf("Automatic cancelled.\n");
        return;
    }

    if(loadDevicesFromCSV(DEVICE_FILE)==0){	
    	printf("Load failed.\n");
    	return;
	}
	
	if (getDeviceCount() == 0)
	{
	    printf("DeviceCount is empty.\n");
	    return;
	}

    runTest();
    if (tested == 0)
	{
	    return;
	}
	
	showReport();

    if(!exportTestReport(REPORT_FILE)){
    	printf("Report failed.\n");
    	return ;
	}

    printf("Automatic test completed.\n");
}
