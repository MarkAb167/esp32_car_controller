#ifndef DEFINED
#define DEFINED
#ifndef STDINT
#define STDINT
#include <stdint.h>
#endif
typedef struct
{
    uint8_t left;
    uint8_t right;
    uint8_t button;
} motor_command_t;
#ifndef COMMAND_QUEUE
#define COMMAND_QUEUE
extern QueueHandle_t command_queue;
#endif
#endif
