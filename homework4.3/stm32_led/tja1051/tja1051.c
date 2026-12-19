#include "tja1051.h"
#include "can.h"

void CAN_FilterConfig(CAN_FilterTypeDef CAN_Filter)
{
	CAN_Filter.FilterBank = 0;
	CAN_Filter.FilterMode = CAN_FILTERMODE_IDMASK;
	CAN_Filter.FilterScale = CAN_FILTERSCALE_32BIT;
	
	CAN_Filter.FilterIdHigh = 0x001 << 5;
	CAN_Filter.FilterIdLow = 0;
	
	CAN_Filter.FilterMaskIdHigh = 0x7FF << 5;
	CAN_Filter.FilterMaskIdLow = 0x0006;
	
	CAN_Filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
	CAN_Filter.FilterActivation = ENABLE;
	
	HAL_CAN_ConfigFilter(&hcan, &CAN_Filter);
}