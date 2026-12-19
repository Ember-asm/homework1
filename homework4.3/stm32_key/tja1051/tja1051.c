#include "can.h"
#include "tja1051.h"

void CAN_TxHeaderConfig(CAN_TxHeaderTypeDef *TxHeader)
{
	TxHeader -> StdId = 0x001;
	TxHeader -> IDE = CAN_ID_STD;
	TxHeader -> RTR = CAN_RTR_DATA;
	TxHeader -> DLC = 1;
	TxHeader -> TransmitGlobalTime = DISABLE;
}