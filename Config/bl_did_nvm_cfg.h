#ifndef BL_DID_NVM_CFG_H
#define BL_DID_NVM_CFG_H

/**
 * @file bl_did_nvm_cfg.h
 * @brief Factory-fixed DID defaults (edit before production build).
 */

#include <stdint.h>

/* F180 BootSoftwareIdentification (12B HEX) */
#define BL_DID_FACTORY_F180          { 0x42u, 0x4Fu, 0x4Fu, 0x54u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u }

/* F18A / F17A Supplier IDs (7B ASCII) */
#define BL_DID_FACTORY_F18A          "SUPPLR1"
#define BL_DID_FACTORY_F17A          "SUPPLR2"

/* F193 HW version (5B BCD) */
#define BL_DID_FACTORY_F193            { 0x01u, 0x00u, 0x00u, 0x00u, 0x00u }

/* F1CB part number (4B USN ASCII) */
#define BL_DID_FACTORY_F1CB            "PN01"

/* F1C1 SGMW ECU App SW version string (18B ASCII) */
#define BL_DID_FACTORY_F1C1            "SGMW_APP_BOOT_DID  "

/** F195 SW version (5B BCD), applied after 31 02 02 verify success. */
#define BL_DID_BUILD_F195              { 0x01u, 0x00u, 0x00u, 0x00u, 0x00u }

#define BL_DID_DEFAULT_F1B2            { 0x00u, 0x00u, 0x00u, 0x00u }
#define BL_DID_DEFAULT_F189_PAD        0x20u
#define BL_DID_DEFAULT_F0FA            "SW1"

#define BL_DID_DEFAULT_F184_YEAR       0x19u
#define BL_DID_DEFAULT_F184_MONTH      0x01u
#define BL_DID_DEFAULT_F184_DAY        0x01u

#endif /* BL_DID_NVM_CFG_H */
