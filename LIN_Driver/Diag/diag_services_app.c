/**
 * @file diag_services_app.c
 * @brief App UDS services 0x14 / 0x19 / 0x28 / 0x3E / 0x85
 */

#include "diag_services_app.h"
#include "diag_runtime.h"
#include "diag_cfg.h"
#include "lin_app_if.h"
#include "tp_core.h"

#define DIAG_RDTI_STATUS_AVAIL_MASK      0xFFu
#define DIAG_RDTI_DTC_FORMAT_ISO14229    0x00u

/* ======================== 0x14 ClearDTC ======================== */

void diag_clear_dtc(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 3u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_CLEAR_DTC, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if (!diag_var_is_default_session() && !diag_var_is_extended_session())
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_CLEAR_DTC, BL_DIAG_NRC_SNSIAS);
    return;
  }

  (void)pu8Data;
  lin_app_on_14_clear_diagnostic_info();
  tp_response_process(psProcessor, BL_DIAG_RSID_CLEAR_DTC, 0, 0u);
}

/* ======================== 0x19 ReadDTCInformation ======================== */

#define DIAG_RDTI_RESP_MAX  64u

void diag_read_dtc_info(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t  u8Sub;
  uint8_t  au8Resp[DIAG_RDTI_RESP_MAX];
  uint16_t u16Len;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DTC_INFO, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if (!diag_var_is_default_session() && !diag_var_is_extended_session())
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DTC_INFO, BL_DIAG_NRC_SNSIAS);
    return;
  }

  u8Sub  = pu8Data[0];
  u16Len = 0u;

  switch (u8Sub)
  {
    case 0x01u:
      if (u32Length < 2u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DTC_INFO, BL_DIAG_NRC_IMLOIF);
        return;
      }
      u16Len = lin_app_on_19_01_number_of_dtc_by_status_mask(pu8Data[1], au8Resp, DIAG_RDTI_RESP_MAX);
      if (u16Len == 0u)
      {
        au8Resp[0] = 0x01u;
        au8Resp[1] = DIAG_RDTI_STATUS_AVAIL_MASK;
        au8Resp[2] = DIAG_RDTI_DTC_FORMAT_ISO14229;
        au8Resp[3] = 0x00u;
        au8Resp[4] = 0x00u;
        u16Len = 5u;
      }
      break;

    case 0x02u:
      if (u32Length < 2u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DTC_INFO, BL_DIAG_NRC_IMLOIF);
        return;
      }
      u16Len = lin_app_on_19_02_dtc_by_status_mask(pu8Data[1], au8Resp, DIAG_RDTI_RESP_MAX);
      if (u16Len == 0u)
      {
        au8Resp[0] = 0x02u;
        au8Resp[1] = DIAG_RDTI_STATUS_AVAIL_MASK;
        u16Len = 2u;
      }
      break;

    case 0x04u:
      if (u32Length < 5u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DTC_INFO, BL_DIAG_NRC_IMLOIF);
        return;
      }
      u16Len = lin_app_on_19_04_snapshot_record_by_dtc(pu8Data[1], pu8Data[2], pu8Data[3], pu8Data[4],
                                 au8Resp, DIAG_RDTI_RESP_MAX);
      if (u16Len == 0u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DTC_INFO, BL_DIAG_NRC_ROOR);
        return;
      }
      break;

    case 0x06u:
      if (u32Length < 5u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DTC_INFO, BL_DIAG_NRC_IMLOIF);
        return;
      }
      u16Len = lin_app_on_19_06_extended_data_by_dtc(pu8Data[1], pu8Data[2], pu8Data[3], pu8Data[4],
                                 au8Resp, DIAG_RDTI_RESP_MAX);
      if (u16Len == 0u)
      {
        au8Resp[0] = 0x06u;
        au8Resp[1] = pu8Data[1];
        au8Resp[2] = pu8Data[2];
        au8Resp[3] = pu8Data[3];
        au8Resp[4] = pu8Data[4];
        u16Len = 5u;
      }
      break;

    case 0x0Au:
      u16Len = lin_app_on_19_0A_supported_dtc(au8Resp, DIAG_RDTI_RESP_MAX);
      if (u16Len == 0u)
      {
        au8Resp[0] = 0x0Au;
        au8Resp[1] = DIAG_RDTI_STATUS_AVAIL_MASK;
        u16Len = 2u;
      }
      break;

    default:
      diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DTC_INFO, BL_DIAG_NRC_SFNS);
      return;
  }

  tp_response_process(psProcessor, BL_DIAG_RSID_READ_DTC_INFO, au8Resp, (uint32_t)u16Len);
}

/* ======================== 0x28 CommunicationControl ======================== */

void diag_communication_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;
  uint8_t u8Sf;
  uint8_t u8Resp;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 2u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_COMM_CONTROL, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if ((diag_var_is_extended_session() == 0u) &&
      (diag_var_is_programming_session() == 0u))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_COMM_CONTROL, BL_DIAG_NRC_SNSIAS);
    return;
  }

  u8SubFunc = pu8Data[0];
  u8Sf      = (uint8_t)(u8SubFunc & 0x7Fu);

  switch (u8Sf)
  {
    case 0x00u:
      lin_app_on_28_00_enable_rx_tx();
      break;
    case 0x03u:
      lin_app_on_28_03_disable_rx_tx();
      break;
    default:
      diag_send_nrc(psProcessor, BL_DIAG_SID_COMM_CONTROL, BL_DIAG_NRC_SFNS);
      return;
  }

  if ((u8SubFunc & 0x80u) != 0u)
    return;

  u8Resp = u8Sf;
  tp_response_process(psProcessor, BL_DIAG_RSID_COMM_CONTROL, &u8Resp, 1u);
}

/* ======================== 0x3E TesterPresent ======================== */

void diag_tester_present(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;
  uint8_t u8Resp;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length != 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_TESTER_PRESENT, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8SubFunc = pu8Data[0];

  if ((u8SubFunc & 0x7Fu) != 0x00u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TESTER_PRESENT, BL_DIAG_NRC_SFNS);
    return;
  }

  diag_timer_refresh_s3();

  if ((u8SubFunc & 0x80u) != 0u)
    return;

  u8Resp = 0x00u;
  tp_response_process(psProcessor, BL_DIAG_RSID_TESTER_PRESENT, &u8Resp, 1u);
}

/* ======================== 0x85 ControlDTCSetting ======================== */

void diag_control_dtc_setting(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;
  uint8_t u8Sf;
  uint8_t u8Resp;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_CONTROL_DTC, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if (!diag_var_is_extended_session())
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_CONTROL_DTC, BL_DIAG_NRC_SNSIAS);
    return;
  }

  u8SubFunc = pu8Data[0];
  u8Sf      = (uint8_t)(u8SubFunc & 0x7Fu);

  if ((u8Sf != 0x01u) && (u8Sf != 0x02u))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_CONTROL_DTC, BL_DIAG_NRC_SFNS);
    return;
  }

  lin_app_on_85_control_dtc_setting(u8Sf);

  if ((u8SubFunc & 0x80u) != 0u)
    return;

  u8Resp = u8Sf;
  tp_response_process(psProcessor, BL_DIAG_RSID_CONTROL_DTC, &u8Resp, 1u);
}

/* ======================== 0x2F InputOutputControlByIdentifier ======================== */

void diag_io_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint16_t u16Did;
  uint8_t  u8SubFunc;
  uint8_t  u8State;
  uint8_t  au8Resp[4];

  if ((psProcessor == 0) || (pu8Data == 0))
    return;

  if (!diag_var_is_extended_session())
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_IO_CONTROL, BL_DIAG_NRC_SNSIAS);
    return;
  }

  if (tp_req_is_functional(psProcessor) != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_IO_CONTROL, BL_DIAG_NRC_SFNSIAS);
    return;
  }

  if (u32Length < 3u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_IO_CONTROL, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u16Did    = (uint16_t)(((uint16_t)pu8Data[0] << 8) | pu8Data[1]);
  u8SubFunc = pu8Data[2];

  if (u16Did != BL_DIAG_IO_DID_FAN_RUN)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_IO_CONTROL, BL_DIAG_NRC_ROOR);
    return;
  }

  if (u8SubFunc != BL_DIAG_IO_SUBFUNC_SHORT_TERM)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_IO_CONTROL, BL_DIAG_NRC_ROOR);
    return;
  }

  if (u32Length != BL_DIAG_IO_0200_03_REQ_LEN)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_IO_CONTROL, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8State = pu8Data[3];
  if (u8State > 100u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_IO_CONTROL, BL_DIAG_NRC_ROOR);
    return;
  }

  lin_app_on_2f_0200_short_term_adjust(u8State);

  au8Resp[0] = pu8Data[0];
  au8Resp[1] = pu8Data[1];
  au8Resp[2] = pu8Data[2];
  au8Resp[3] = u8State;
  tp_response_process(psProcessor, BL_DIAG_RSID_IO_CONTROL, au8Resp, 4u);
}
