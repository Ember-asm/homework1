#include "can.h"
#include "tja1051.h"

void CAN_FilterConfig(CAN_FilterTypeDef filter)
{
	filter.FilterBank = 0;
	filter.FilterMode = CAN_FILTERMODE_IDMASK;
	filter.FilterScale = CAN_FILTERSCALE_32BIT;
	
	filter.FilterIdHigh = 0x001 << 5;
	filter.FilterIdLow = 0x0000;
	
	filter.FilterMaskIdHigh = 0x7FF << 5;
	filter.FilterMaskIdLow = 0x0006;
	
	filter.FilterFIFOAssignment = CAN_FilterFIFO0;
	filter.FilterActivation = ENABLE;
	
	HAL_CAN_ConfigFilter(&hcan, &filter);
}