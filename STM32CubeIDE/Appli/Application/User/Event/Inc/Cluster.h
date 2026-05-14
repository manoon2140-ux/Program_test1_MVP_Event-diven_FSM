#ifndef INC_CLUSTER_H_
#define INC_CLUSTER_H_

#include <stdint.h>
#include <stdbool.h>


typedef struct
{
	uint16_t Count_data;

}COUNT_Summary_t;

#ifdef __cplusplus
extern "C" {
#endif

void Cluster_Init(void);

#ifdef __cplusplus
}
#endif

#endif
