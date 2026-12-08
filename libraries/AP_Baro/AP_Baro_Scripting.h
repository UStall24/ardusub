#pragma once

#include "AP_Baro_Backend.h"

#if AP_SCRIPTING_ENABLED

// External water pressure/depth barometer fed from Lua scripting
// (e.g. MS5837-02BA01 read on Jetson over I2C and forwarded via CAN ID 185).
class AP_Baro_Scripting : public AP_Baro_Backend {
public:
    AP_Baro_Scripting(AP_Baro &baro);

    void update() override;
    bool handle_external_water(float pressure_pa, float temperature_c) override;

private:
    uint8_t instance;
    float sum_pressure = 0.0f;
    float sum_temp = 0.0f;
    uint32_t count = 0;
};

#endif  // AP_SCRIPTING_ENABLED
