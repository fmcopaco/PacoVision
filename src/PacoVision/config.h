/*    PacoVision -- F. Cañada 2026 --  https://usuaris.tinet.cat/fmco/
*/

#ifndef PACOVISION_CFG_H
#define PACOVISION_CFG_H

////////////////////////////////////////////////////////////
// ***** USER OPTIONS *****
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
// ***** DISPLAY SELECTION *****
////////////////////////////////////////////////////////////

#define TFT_C6_096          0                                     // ESP32-C6-LCD-0.96"  ST7789  80x160
#define TFT_S3_096          1                                     // ESP32-S3-LCD-0.96"  ST7789  80x160
#define TFT_C6_147          2                                     // ESP32-C6-LCD-1.47"  ST7789  172x320
#define TFT_CYD_28          3                                     // ESP32 CYD 2432S028R ILI9341 240x320
#define TFT_CYD_28_ST       4                                     // ESP32 CYD 2432S028R ST7789  240x320
#define TFT_CYD_24          5                                     // ESP32 CYD 2432S024R ILI9341 240x320
#define TFT_CYD_035         6                                     // ESP32 CYD 3248S035R ST7796  320x480
#define TFT_USER_DEFINED    99                                    // TFT Display other type. User defined: Define the pins in TFT_USER_DEFINED.h

// Seleccione la version hardware de la pantalla TFT de la lista   - Select the hardware version of the TFT display from the list

#define TFT_HW_VERSION                TFT_C6_096


                             





////////////////////////////////////////////////////////////
// ***** END OF USER OPTIONS *****
////////////////////////////////////////////////////////////








////////////////////////////////////////////////////////////
//         DON'T MODIFY ANY OF THE FOLLOWING LINES        //
//      NO MODIFICAR NINUNA DE LAS SIGUIENTES LINEAS      //
////////////////////////////////////////////////////////////

#if  (TFT_HW_VERSION == TFT_C6_096)
#include "boards/TFT_C6_096.h"
#endif
#if  (TFT_HW_VERSION == TFT_C6_147)
#include "boards/TFT_C6_147.h"
#endif
#if  (TFT_HW_VERSION == TFT_S3_096)
#include "boards/TFT_S3_096.h"
#endif
#if  (TFT_HW_VERSION == TFT_CYD_24)
#include "boards/TFT_CYD_24.h"
#endif
#if  (TFT_HW_VERSION == TFT_CYD_035)
#include "boards/TFT_CYD_035.h"
#endif
#if  (TFT_HW_VERSION == TFT_CYD_28)
#include "boards/TFT_CYD_28.h"
#endif
#if  (TFT_HW_VERSION == TFT_CYD_28_ST)
#include "boards/TFT_CYD_28_ST.h"
#endif
#if  (TFT_HW_VERSION == TFT_USER_DEFINED)
#include "CYD_USER_DEFINED.h"
#endif


#endif
