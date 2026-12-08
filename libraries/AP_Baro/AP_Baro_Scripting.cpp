#include "AP_Baro_Scripting.h"

#if AP_SCRIPTING_ENABLED

#include <AP_HAL/AP_HAL.h>

AP_Baro_Scripting::AP_Baro_Scripting(AP_Baro &baro) :
    AP_Baro_Backend(baro)
{
    instance = _frontend.register_sensor();
    _frontend.set_type(instance, AP_Baro::BARO_TYPE_WATER);
    set_bus_id(instance, AP_HAL::Device::make_bus_id(
        AP_HAL::Device::BUS_TYPE_UAVCAN, 0, 1, DEVTYPE_BARO_MS5837_02BA));
}

bool AP_Baro_Scripting::handle_external_water(float pressure_pa, float temperature_c)
{
    WITH_SEMAPHORE(_sem);
    sum_pressure += pressure_pa;
    sum_temp += temperature_c;
    count++;
    return true;
}

void AP_Baro_Scripting::update(void)
{
    WITH_SEMAPHORE(_sem);
    if (count == 0) {
        return;
    }
    const float pressure = sum_pressure / count;
    const float temp = sum_temp / count;
    sum_pressure = 0.0f;
    sum_temp = 0.0f;
    count = 0;
    _copy_to_frontend(instance, pressure, temp);
    _set_calibrated_if_needed(instance, pressure);
}

#endif  // AP_SCRIPTING_ENABLED
