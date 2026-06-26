#include "lin_phy.h"

/**
 * @brief 帧uPid计算
 * @param[in] u8Id 帧ID
 * @return LIN_U_PID_UNION uPid
 */
LIN_U_PID_UNION LIN_uFramePidCalc(uint8_t u8Id)
{
  LIN_U_PID_UNION uPid;
  uPid.u8Byte    = u8Id;
  uPid.sBit.u8P0 = (uPid.sBit.u8Id0 ^ uPid.sBit.u8Id1 ^ uPid.sBit.u8Id2 ^ uPid.sBit.u8Id4);
  uPid.sBit.u8P1 = ~(uPid.sBit.u8Id1 ^ uPid.sBit.u8Id3 ^ uPid.sBit.u8Id4 ^ uPid.sBit.u8Id5);
  return uPid;
}

/**
 * @brief 校验和计算
 * @param[in] uPid     帧PID
 * @param[in] pu8Data  帧携带数据
 * @param[in] u8Length 数据长度
 * @param[in] eType    校验类型
 * @return uint8_t 校验和
 */
uint8_t LIN_u8DataChecksumCalc(uint8_t u8Pid, const uint8_t *pu8Data, uint8_t u8Length, LIN_E_CHECKSUM_TYPE_ENUM eType)
{
  uint8_t  i;
  uint16_t u16Checksum;

  u16Checksum = (eType == LIN_CHECKSUM_ENHANCE) ? u8Pid : 0;
  if (u8Pid == LIN_DIAGNOSTIC_REQUEST_PID || u8Pid == LIN_DIAGNOSTIC_RESPONSE_PID)
  {
    u16Checksum = 0;
  }
  for (i = 0; i < u8Length; i++)
  {
    u16Checksum += *(pu8Data++);
    if (u16Checksum > 0xFF)
      u16Checksum -= 0xFF;
  }
  return (uint8_t)((~u16Checksum) & 0xFF);
}

