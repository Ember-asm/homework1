#include "can.h"
#include "tja1051.h"

void CAN_HeaderConfig(CAN_TxHeaderTypeDef *TxHeader)
{
	TxHeader -> StdId = 0x001;
	TxHeader -> IDE = 0;
	TxHeader -> RTR = 0;
	TxHeader -> DLC = 2;
	TxHeader -> TransmitGlobalTime = HAL_MAX_DELAY;
}