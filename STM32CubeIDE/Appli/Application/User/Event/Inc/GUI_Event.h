#ifndef TNC_GUI_EVENT_H
#define TNC_GUI_EVENT_H

#include <stdint.h>
#include "cmsis_os2.h"
#include "Cluster.h"

typedef enum{
    NO_EVENT,
    UPDATE_COUNT,
    RESET_COUNT,
} GUI_EVENT_ID_t;

typedef struct{
    COUNT_Summary_t Count_tigger;
} GUI_Event_Data_t;

typedef struct{
    GUI_EVENT_ID_t ID;
    GUI_Event_Data_t Data;
} GUI_EVENT_t;

typedef enum{
	NO_EVENT_UI,
	READ_STATE_RESET_UI,
}GUI_EVENT_RESET_t;

#ifdef __cplusplus
extern "C" {
#endif

extern osMessageQueueId_t myQueue01Handle;
extern osMessageQueueId_t myQueue02Handle;

void Cluster_Init(void);

#ifdef __cplusplus
}
#endif

#endif
