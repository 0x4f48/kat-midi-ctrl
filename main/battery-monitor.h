#ifndef __BATTERY_MONITOR_H__
#define __BATTERY_MONITOR_H__

#define BATTERY_TASK_STACK_SIZE     2048
//#define BATTERY_CHECK_INTERVAL_MS   60000  // Check battery every 60 seconds
#define BATTERY_CHECK_INTERVAL_MS   10000  // Check battery every 60 seconds


void battery_monitor_task(void * pvParameters);

/**
 * Register a callback function to be called when low battery is detected.
 */
void register_low_battery_callback(void (*callback)(void));


#endif // __BATTERY_MONITOR_H__
