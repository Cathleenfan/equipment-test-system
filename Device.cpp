#include "Device.h"
#include "TestUtils.h"
#include <stdio.h>

Device::Device()
{

    id = 0;
    name= "";
    temperature = 0.0f;
    voltage = 0.0f;
    fan_speed = 0;
    status = STATUS_POWER_ON;
}

Device::Device(
    int new_id,
    const std::string &new_name,
    float new_temp,
    float new_volt,
    int new_speed
)
{

    id = new_id;
    temperature = new_temp;
    voltage = new_volt;
    fan_speed = new_speed;
    name = new_name;
	
	status = STATUS_POWER_ON;
}

int Device::getId() const
{

    return id;
}

const std::string &Device::getName() const
{

    return name;
}

float Device::getTemperature() const
{

    return temperature;
}

float Device::getVoltage() const
{
    return voltage;
}

int Device::getFanSpeed() const
{

    return fan_speed;
}

unsigned int Device::getStatus() const
{
    return status;
}

void Device::showInfo() const
{

    printf("Device ID:%d\n",id);
    printf("Device Name:%s\n",name.c_str());
    printf("Temperature:%.1f\n",temperature);
    printf("Voltage:%.1f\n",voltage);
    printf("Fan Speed:%d\n",fan_speed);
}

void Device::update(
    float new_temp,
    float new_volt,
    int new_speed
)
{

    temperature=new_temp;
    voltage=new_volt;
    fan_speed=new_speed;

    clearFlag(&status, STATUS_RESULT_MASK);
}

int Device::test()
{
    int temp_pass;
    int voltage_pass;
    int fan_pass;

    clearFlag(&status, STATUS_RESULT_MASK);

	temp_pass = checkTemperature(temperature);
	voltage_pass = checkVoltage(voltage);
	fan_pass = checkFanSpeed(fan_speed);

	if (temp_pass == 0)
	{
	    setFlag(&status, STATUS_TEMP_ERROR);
	}
	
	if (voltage_pass == 0)
	{
	    setFlag(&status, STATUS_VOLT_ERROR);
	}
	
	if (fan_pass == 0)
	{
	    setFlag(&status, STATUS_FAN_ERROR);
	}

    setFlag(&status, STATUS_TEST_DONE);

    if (hasFlag(status, STATUS_ERROR_MASK)){
    	return 0;
	}
	else{
		return 1;
	}
}
