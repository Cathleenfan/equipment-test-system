#include "Equipment.h"
#include "TestUtils.h"
#include "SystemState.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmath>

std::vector<Device> devices;

int pass_count = 0;
int fail_count = 0;
int tested = 0;

float avg_temp = 0.0f;
float max_temp = 0.0f;
float yield_rate = 0.0f;

int initializeDevices(void)
{
    const Device initial_data[INITIAL_DEVICE_COUNT] =
	{
	    Device(1001, "FAN-A01", 65.5f, 12.1f, 2500),
	    Device(1002, "FAN-A02", 82.0f, 12.0f, 2300),
	    Device(1003, "FAN-A03", 71.5f, 11.8f, 1800),
	    Device(1004, "FAN-A04", 90.0f, 13.2f, 1200),
	    Device(1005, "FAN-A05", 68.0f, 12.2f, 2000)
	};

    
    devices.clear();
    
    for (int i=0;i< INITIAL_DEVICE_COUNT;i++){
    	devices.push_back(initial_data[i]);
	}
    return 1;
}

void releaseDevices(void)
{
    devices.clear();
}

int getDeviceCount(void)
{
	return static_cast<int>(devices.size());
}

Device *findDeviceByName(const std::string &target)
{
    int i;

    for(i = 0; i < getDeviceCount(); i++)
    {
        if(target==devices[i].getName())
        {
            return &devices[i];
        }
    }

    return nullptr;
}

int findDeviceIndexByName(const std::string &target)
{
    int i;

    for(i=0;i<getDeviceCount();i++)
    {

        if(target==devices[i].getName()){
        	return i;
		}
    }

    return -1;
}

void searchDevice(void)
{
    char target[100];

    Device *found;

    printf("Enter device name: ");

    if (readLine(target, sizeof(target)) == 0)
    {
        return;
    }

    found=findDeviceByName(target);

    if (found ==NULL){
    	printf("Device not found.\n");
	}
	else{
		showDeviceInfo(found);
	}

}

void addDeviceMenu(void)
{
    char input[100];
    char extra;
    int new_id;
    std::string new_name;
    float new_temp;
    float new_volt;
    int new_speed;
    int i;

    if (getDeviceCount() >= MAX_DEVICE_COUNT)
    {
        printf("Device limit reached.\n");
        return;
    }

    printf("Enter device ID: ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }

    if (sscanf(input, "%d %c",
               &new_id, &extra) != 1
        || new_id <= 0)
    {
        printf("Invalid ID.\n");
        return;
    }

    for (i = 0; i < getDeviceCount(); i++)
    {

        if (devices[i].getId() == new_id)
        {
            printf("Device ID already exists.\n");
            return;
        }
    }

    printf("Enter Device Name: ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }
    new_name=input;
	
    if (new_name.empty() ||
        new_name.size() > 19 ||
		new_name.find(',') != std::string::npos ||
		new_name.find('"') != std::string::npos )
    {
        printf("Invalid device name.\n");
        return;
    }

    if (findDeviceByName(new_name) != nullptr)
    {
        printf("Device name already exists.\n");
        return;
    }


    printf("Enter temperature: ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }

    if (sscanf(input, "%f %c",
               &new_temp, &extra) != 1
        || !std::isfinite(new_temp)
        || new_temp < 0)
    {
        printf("Invalid temperature.\n");
        return;
    }

    printf("Enter voltage: ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }

    if (sscanf(input, "%f %c",
               &new_volt, &extra) != 1
        || !std::isfinite(new_volt)
        || new_volt < 0)
    {
        printf("Invalid voltage.\n");
        return;
    }

    printf("Enter fan speed: ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }

    if (sscanf(input, "%d %c",
               &new_speed, &extra) != 1
        || new_speed < 0)
    {
        printf("Invalid fan speed.\n");
        return;
    }

	Device new_device(new_id,
	                  new_name,
	                  new_temp,
	                  new_volt,
	                  new_speed);

	devices.push_back(new_device);

    tested = 0;

    if (system_state == STATE_COMPLETED)
    {
        changeState(STATE_IDLE);
    }

    printf("Device added successfully.\n");

    printf("Total Devices: %d\n", getDeviceCount());
}

int deleteDeviceAt(int index)
{
    if (index < 0 || index >= getDeviceCount()){
    	return 0;
	}
	
    devices.erase(devices.begin() + index);
    tested = 0;
	
	if(system_state==STATE_COMPLETED){
		changeState(STATE_IDLE);
	}
    return 1;
}

void deleteDeviceMenu(void)
{
    char target[100];
    char input[100];
    int index;

    if (getDeviceCount() == 0)
    {
        printf("No devices available.\n");
        return;
    }

    printf("Enter device name: ");

    if (readLine(target, sizeof(target)) == 0)
    {
        return;
    }

    index= findDeviceIndexByName(target);

    if (index == -1)
    {
        printf("Device not found.\n");
        return;
    }

    showDeviceInfo(&devices[index]);


    printf("Delete this device? (y/n): ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }

    if (strcmp(input, "y") != 0 &&
        strcmp(input, "Y") != 0)
    {
        printf("Deletion cancelled.\n");
        return;
    }

    if(deleteDeviceAt(index)==0){	
    	printf("Deletion failed.\n");
    	return;
	}


    printf("Device deleted successfully.\n");
    printf("Total Devices: %d\n", getDeviceCount());
}

void updateDevice(
    Device *d,
    float new_temp,
    float new_volt,
    int new_speed
)
{
    if (d == nullptr)
    {
        return;
    }
    d->update(new_temp, new_volt, new_speed);
}
void updateDeviceMenu(void)
{
    char target[100];
    char input[100];

    Device *found;

    float new_temp;
    float new_volt;
    int new_speed;

    char extra;

    printf("Enter device name: ");

    if (readLine(target, sizeof(target)) == 0)
    {
        return;
    }

    found=findDeviceByName(target);


    if (found == NULL)
    {
        printf("Device not found.\n");
        return;
    }

    showDeviceInfo(found);

    printf("Enter new temperature: ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }

    if (sscanf(input, "%f %c",
               &new_temp, &extra) != 1
        || !std::isfinite(new_temp)
        || new_temp < 0)
    {
        printf("Invalid temperature.\n");
        return;
    }

    printf("Enter new voltage: ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }

    if (sscanf(input, "%f %c",
               &new_volt, &extra) != 1
        || !std::isfinite(new_volt)
        || new_volt < 0)
    {
        printf("Invalid voltage.\n");
        return;
    }


    printf("Enter new fan speed: ");

    if (readLine(input, sizeof(input)) == 0)
    {
        return;
    }

    if (sscanf(input, "%d %c",
               &new_speed, &extra) != 1
        || new_speed < 0)
    {
        printf("Invalid fan speed.\n");
        return;
    }

    updateDevice(found,new_temp,new_volt,new_speed);

    tested = 0;
    
    if (system_state==STATE_COMPLETED){
    	changeState(STATE_IDLE);
	}
    
    
    printf("Device updated. ");
    printf("Please run equipment test again.\n");
}

void showDeviceInfo(const Device *d)
{
	if (d == nullptr)
    {
        return;
    }
    d->showInfo();
}

void runTest(void)
{
    int i;
    int result;
    int running = 1;
    float *temp_data = NULL;
    Device *ptr = devices.data();

    if (system_state == STATE_ERROR){
    	printf("Please reset system state first.\n");
    	return;
	}

    if (system_state != STATE_IDLE &&
        system_state != STATE_COMPLETED)
    {
        printf("System is busy.\n");
        return;
    }
    tested = 0;
    
    if(changeState(STATE_INITIALIZING)==0){
    	return;
	}

    while (running)
    {
        switch (system_state)
        {
            case STATE_INITIALIZING:

                if (getDeviceCount() <= 0)
                {
                    printf("No devices available.\n");

                    changeState(STATE_ERROR);
                    break;
                }

                temp_data = static_cast<float *>(
				    malloc(getDeviceCount() * sizeof(float))
				);

                if (temp_data == NULL)
                {
                    printf("Allocation failed.\n");

                    changeState(STATE_ERROR);

                    break;
                }
                pass_count = 0;
                fail_count = 0;
                changeState(STATE_TESTING);
                break;

            case STATE_TESTING:

                for (i = 0; i < getDeviceCount(); i++)
                {
                    result = testDevice(ptr + i);
                    printf("\nDevice: %s\n",
                           (ptr + i)->getName().c_str());
                    printf("Final Result: %s\n",
                           result ? "PASS" : "FAIL");
                    if (result == 1)
                    {
                        pass_count++;
                    }
                    else
                    {
                        fail_count++;
                    }

                    temp_data[i] =
                        (ptr + i)->getTemperature();
                }

                avg_temp = calculateArrayAverage(
                    temp_data,
                    getDeviceCount()
                );

                max_temp = findArrayMax(
                    temp_data,
                    getDeviceCount()
                );
                yield_rate = calculateYield(
                    pass_count,
                    getDeviceCount()
                );
                tested = 1;
                changeState(STATE_COMPLETED);
                break;
            case STATE_COMPLETED:
                printf("\nTesting completed.\n");
                running = 0;
                break;
            case STATE_ERROR:
                tested = 0;
                printf("Testing aborted.\n");
                running = 0;
                break;
            default:
                tested = 0;
                running = 0;
                break;
        }
    }

    free(temp_data);
}

int testDevice(Device *d)
{
    if (d == nullptr)
    {
        return 0;
    }
    return d->test();
}

void showReport(void)
{
    if (tested==0){
    	printf("Please run equipment test first.\n");
	}
	else{
		printf("===== Summary Report =====\n");
    	printf("Total Devices: %d\n",getDeviceCount());
    	printf("PASS: %d\n",pass_count);
    	printf("FAIL: %d\n",fail_count);
    	printf("Average Temperature: %.1f\n",avg_temp);
    	printf("Max Temperature: %.1f\n",max_temp);
    	printf("Yield Rate: %.2f%%\n",yield_rate);
	}
}

void showDataAnalysis(void)
{
    int i;
    float average, maximum, minimum;
    int count;
    int total = getDeviceCount();
    
    if (total <= 0)
    {
        printf("No devices available.\n");
        return;
    }

    std::vector<float> temp_data(total);
    std::vector<float> volt_data(total);
    for (i = 0; i < total; i++)
    {
        temp_data[i] = devices[i].getTemperature();
        volt_data[i] = devices[i].getVoltage();
    }

    printf("\n===== Equipment Data Analysis =====\n");

    analyzeArray(
        temp_data.data(),
        total,
        &average,
        &maximum,
        &minimum
    );

    printf("\n--- Temperature ---\n");
    printf("Average: %.1f C\n", average);
    printf("Maximum: %.1f C\n", maximum);
    printf("Minimum: %.1f C\n", minimum);

    count = countAboveThreshold(
        temp_data.data(),
        getDeviceCount(),
        80.0f
    );

    printf("Temperature >= 80 C: %d\n", count);

    analyzeArray(
        volt_data.data(),
        total,
        &average,
        &maximum,
        &minimum
    );

    printf("\n--- Voltage ---\n");
    printf("Average: %.1f V\n", average);
    printf("Maximum: %.1f V\n", maximum);
    printf("Minimum: %.1f V\n", minimum);

    count = countAboveThreshold(
        volt_data.data(),
        getDeviceCount(),
        12.6f
    );

    printf("Voltage >= 12.6 V: %d\n", count);


}

void showDeviceStatus(const Device *d)
{
    if (d == nullptr)
    {
        return;
    }

    unsigned int status = d->getStatus();

    printf("\nDevice: %s\n", d->getName().c_str());

    printf("Status Code: 0x%02X\n", status);

    printf("Power: %s\n",
           hasFlag(status, STATUS_POWER_ON)
           ? "ON" : "OFF");

    printf("Test: %s\n",
           hasFlag(status, STATUS_TEST_DONE)
           ? "DONE" : "NOT TESTED");

    if (!hasFlag(status, STATUS_TEST_DONE))
    {
        printf("Temperature: NOT TESTED\n");
        printf("Voltage: NOT TESTED\n");
        printf("Fan Speed: NOT TESTED\n");
        printf("Final Result: NOT TESTED\n");

        return;
    }

    printf("Temperature: %s\n",
           hasFlag(status, STATUS_TEMP_ERROR)
           ? "ERROR" : "OK");

    printf("Voltage: %s\n",
           hasFlag(status, STATUS_VOLT_ERROR)
           ? "ERROR" : "OK");

    printf("Fan Speed: %s\n",
           hasFlag(status, STATUS_FAN_ERROR)
           ? "ERROR" : "OK");

    printf("Final Result: %s\n",
           hasFlag(status, STATUS_ERROR_MASK)
           ? "FAIL" : "PASS");
}

void showAllDeviceStatus(void)
{
    int i;

    if (getDeviceCount() == 0)
    {
        printf("No devices available.\n");
        return;
    }

    printf("\n===== Device Status =====\n");

    for (i=0;i<getDeviceCount();i++){
    	showDeviceStatus(&devices[i]);
	}
}

int readLine(char input[], int size)
{
    int ch;

    if (fgets(input, size, stdin) == NULL)
    {
        return 0;
    }

    if (strchr(input, '\n') == NULL)
    {
        // Clear remaining input characters
        while ((ch = getchar()) != '\n'
               && ch != EOF)
        {
        }

        // Mark oversized input as invalid
        input[0] = '\0';
    }
    else
    {
        input[strcspn(input, "\n")] = '\0';
    }

    return 1;
}
