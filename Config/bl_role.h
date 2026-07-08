#ifndef BL_ROLE_H
#define BL_ROLE_H

/**
 * Build role: Boot keeps IAP/download; App uses diag_profile_app (10 03/14/28/85).
 * App Keil: C/C++ Define add BL_BUILD_ROLE=BL_ROLE_APP
 */
#define BL_ROLE_BOOT  1u
#define BL_ROLE_APP   2u

#ifndef BL_BUILD_ROLE
#define BL_BUILD_ROLE  BL_ROLE_BOOT
#endif

#define BL_IS_BOOT()  (BL_BUILD_ROLE == BL_ROLE_BOOT)
#define BL_IS_APP()   (BL_BUILD_ROLE == BL_ROLE_APP)

#endif /* BL_ROLE_H */
