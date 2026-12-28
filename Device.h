#ifndef DEVICE_H
#define DEVICE_H

#include <string>

class Device
{
private:

    int id;
    std::string name;
    float temperature;
    float voltage;
    int fan_speed;
    unsigned int status;

public:

    Device();
	Device(int new_id,
	   const std::string &new_name,
       float new_temp,
       float new_volt,
       int new_speed);

	const std::string &getName() const;

    int getId() const;

    float getTemperature() const;

    float getVoltage() const;

    int getFanSpeed() const;

    unsigned int getStatus() const;


    void showInfo() const;

    void update(float new_temp,
                float new_volt,
                int new_speed);

    int test();
};

#endif
