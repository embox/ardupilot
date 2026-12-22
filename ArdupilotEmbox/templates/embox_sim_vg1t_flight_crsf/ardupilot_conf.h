
/*===============> MATH <=============== */
// #undef HAL_WITH_EKF_DOUBLE
// #define HAL_WITH_EKF_DOUBLE 1

/*===============> INS <================ */
// #define HAL_INS_PROBE_LIST PROBE_IMU_SPI(Invensensev3, "ICM42688P", ROTATION_ROLL_180);

// #define AP_SIM_INS_ENABLED 0
// #define AP_SIM_INS_FILE_ENABLED 0

/*===============> BARO <=============== */
// #undef AP_BARO_ENABLED
// #define AP_BARO_ENABLED 1

// #undef AP_BARO_SPL06_ENABLED
// #define AP_BARO_SPL06_ENABLED 1

// #define AP_BARO_PROBE_EXT_PARAMETER_ENABLED 1
// #define HAL_BARO_PROBE_EXT_DEFAULT 0x802

// #define AP_SIM_BARO_ENABLED 0

/*===============> AHRS <=============== */
#undef AP_AHRS_ENABLED
#define AP_AHRS_ENABLED 1

// #undef AP_AHRS_BACKEND_DEFAULT_ENABLED
// #define AP_AHRS_BACKEND_DEFAULT_ENABLED 0

// #undef AP_AHRS_DCM_ENABLED
// #define AP_AHRS_DCM_ENABLED 1

/*============> RC_PROTOCOL <=========== */
#undef AP_RCPROTOCOL_ENABLED
#define AP_RCPROTOCOL_ENABLED 1

#undef AP_RCPROTOCOL_BACKEND_DEFAULT_ENABLED
#define AP_RCPROTOCOL_BACKEND_DEFAULT_ENABLED 0

// #undef AP_RCPROTOCOL_UDP_ENABLED
// #define AP_RCPROTOCOL_UDP_ENABLED 1

#undef AP_RCPROTOCOL_CRSF_ENABLED
#define AP_RCPROTOCOL_CRSF_ENABLED 1

/*=============> RC_TELEM <============ */
#undef HAL_CRSF_TELEM_ENABLED
#define HAL_CRSF_TELEM_ENABLED 1

/*===============> LEDs <=============== */
#undef AP_NOTIFY_GPIO_LED_3_ENABLED
#define AP_NOTIFY_GPIO_LED_3_ENABLED 1

/* GPIOF(GPIO5).10 */
#undef HAL_GPIO_A_LED_PIN
#define HAL_GPIO_A_LED_PIN (90)
/* GPIOF(GPIO5).11 */
#undef HAL_GPIO_B_LED_PIN
#define HAL_GPIO_B_LED_PIN (91)
/* GPIOF(GPIO5).12 */
#undef HAL_GPIO_C_LED_PIN
#define HAL_GPIO_C_LED_PIN (92)

#undef HAL_GPIO_LED_ON
#define HAL_GPIO_LED_ON 1
