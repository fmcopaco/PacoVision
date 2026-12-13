/*    PacoVision -- F. Cañada 2026 --  https://usuaris.tinet.cat/fmco/

      This software and associated files are a DIY project that is not intended for commercial use.
      This software uses libraries with different licenses, follow all their different terms included.

      THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED.

      Sources are only provided for building and uploading to the device.
      You are not allowed to modify the source code or fork/publish this project.
      COMMERCIAL USE IS FORBIDDEN.

      Libraries:
      Arduino_GFX_Library.h                                   // https://github.com/moononournation/Arduino_GFX  v1.6.9
      JPEGDEC.h                                               // https://github.com/bitbank2/JPEGDEC v1.8.4
      PNGdec.h                                                // https://github.com/bitbank2/PNGdec v1.1.6

      --------------------------------------------------------------------------------------------------

       v0.1     11oct26   Start writting code
       v0.2     17oct26   PNG and JPG files viewer works. WiFi AP for configuration (orientation, backlight, time slide) and SD files uploading.
       v0.3     23oct26   Added simple FTP server for SD remote access. MJPEG file viewer. Reduces WiFi power to lower consumption. Update from SD.

*/

// PacoVision program version
#define VER_H "0"
#define VER_L "3"
#define VER_R "a"

//#define DEBUG                                                 // Descomentar para mensajes de depuracion


// Libraries

//#include <SPI.h>
#include "config.h"                                           // PacoVision config file            
#include "icon.h"                                             // PacoVision icons  
#include "FreeSansBold8pt7b.h"
#include "FreeSansBold9pt7b.h"
#include <SD.h>
#include <PNGdec.h>
#include <JPEGDEC.h>
#include <EEPROM.h>
#include <WiFi.h>
#include <esp_mac.h>
#include <esp_wifi.h>
#include "ftpServerPV.h"                                      // PacoVision FTP 
#include "html.h"
#include <WebServer.h>
#include <Update.h>

#ifdef DEBUG
char output[120];

#define DEBUG_MSG(...)  snprintf(output, 120, __VA_ARGS__ );   \
  Serial.println(output);
#else
#define DEBUG_MSG(...)
#endif


////////////////////////////////////////////////////////////
// ***** TFT *****
////////////////////////////////////////////////////////////

// backlight
#define LEDC_CHANNEL_0     0                                // use first channel of 16 channels (started from zero)
#define LEDC_RESOLUTION    8                                // use 8 (12) bit precission for LEDC timer
#define LEDC_BASE_FREQ     5000                             // 5000 Hz as a LEDC base frequency

#define USER_MIN_BL        10
uint8_t backlight;
uint8_t currBacklight;
uint8_t rotation;

////////////////////////////////////////////////////////////
// ***** SD CARD *****
////////////////////////////////////////////////////////////

bool sdDetected;
bool root;
char currFolder[263];                                       // 255 + 8

File pngFile;
File jpgFile;
File mjpegFile;
File dir;
File slideDir;
File entry;
File fsUploadFile;

////////////////////////////////////////////////////////////
// ***** BUTTON *****
////////////////////////////////////////////////////////////

uint8_t statusSwitch;
const unsigned long timeoutButton = 50;                     // debounce time
const unsigned long longPressTime = 1500;
unsigned long timeButton;
unsigned long startButton;

////////////////////////////////////////////////////////////
// ***** EEPROM *****
////////////////////////////////////////////////////////////

#define EEPROM_SIZE         1024

enum Settings {
  EE_BACKLIGHT,
  EE_ROTATION,
  EE_SLIDE_TIME,
  EE_FPS,
  EE_SIGNATURE,
};                                                          // EEPROM settings

bool eepromChanged;

////////////////////////////////////////////////////////////
// ***** PACOVISION *****
////////////////////////////////////////////////////////////

#define DEF_BACKLIGHT       77                              // Backlight 30%
#define DEF_SLIDE_TIME      5                               // Slide time in seconds: 0..255 
#define DEF_ROTATION        0                               // Rotation. 0:Horizontal, 1:Vertical
#define DEF_FPS             20                              // MJPEG frames per second:  15..50

const char prjStr[] = {"PacoVision"};

enum modes {NO_CARD, SLIDE, SCRIPT, SERVER};
enum slidemodes {NO_IMAGES, SLIDE_INIT, SLIDE_SHOW, SLIDE_WAIT, SLIDE_END, SERVER_INIT};
enum ftypes {FTYPE_UNKNOW, FTYPE_PNG, FTYPE_JPG, FTYPE_MJPEG};

uint8_t currMode;
uint8_t currSlidePhase;
uint8_t slideTime;
uint16_t filecount;

unsigned long timeSlideIni;

////////////////////////////////////////////////////////////
// ***** PNG / JPG *****
////////////////////////////////////////////////////////////

PNG png;
JPEGDEC jpeg;
int16_t xOffset, yOffset;

////////////////////////////////////////////////////////////
// ***** MJPEG *****
////////////////////////////////////////////////////////////

static uint8_t *frameBuf = nullptr;
#define FRAME_BUF_SIZE (60 * 1024)                          // Estimated buffer size: width * height * 2 / 5. Increase if your frames are larger than this; watch ESP32 RAM limits.
uint16_t maxFrameSize;

bool playingVideo;
uint8_t vfps;                                               // Desired MJPEG FPS
uint32_t msFPS;                                             // Desired MJPEG frames per second interval

////////////////////////////////////////////////////////////
// ***** WiFi *****
////////////////////////////////////////////////////////////

char AP_ssid[32];                                           // This are the WiFi access point settings.
char AP_password[] = "12345678";
IPAddress   apIP(192, 168, 0, 100);                         // Defining a static IP address: local & gateway for AP

WebServer server(80);                                       // Web server at port 80 for HTTP
FtpServer ftpSrv;                                           // FTP server
bool runServerHTTP;
bool runServerFTP;
bool showFTP;

//  Reducing WiFi power, reduces power consumption but a lower WiFi range. ESP32 default is about 80. Max. 82
// 78: 19.5dBm, 76: 19dBm, 74: 18.5dBm, 68: 17dBm, 60: 15dBm, 52: 13dBm, 44: 11dBm, 34: 8.5dBm, 28: 7dBm, 20: 5dBm, 8: 2dBm, -4: -1dBm
#define PACOVISION_WIFI_POWER  52

////////////////////////////////////////////////////////////
// ***** MAIN PROGRAM *****
////////////////////////////////////////////////////////////

void setup() {
  initPins();
  delay(500);
#ifdef DEBUG
  Serial.begin(115200);                                     // Debug messages, serial at 115200b
  while (!Serial);
  DEBUG_MSG("\n\n%s v%s.%s", prjStr, VER_H, VER_L);
#endif
  initVariables();
#ifdef SPI_SHARED
  SPI.begin(SPI_SCK /* CLK */, SPI_MISO /* D0/MISO */, SPI_MOSI /* CMD/MOSI */, SD_CS /* CS */);
  sdDetected = SD.begin(SD_CS, SPI, SD_SPEED)  ? true : false;
#else
  sd_spi.begin(SPI_SCK /* CLK */, SPI_MISO /* D0/MISO */, SPI_MOSI /* CMD/MOSI */, SD_CS /* CS */);
  sdDetected = SD.begin(SD_CS, sd_spi, SD_SPEED)  ? true : false;
#endif
  DEBUG_MSG("SD Card %s", sdDetected ? "found" : "begin failed")

  if (!gfx->begin()) {                                      // Init Display
    DEBUG_MSG("gfx->begin() failed!");
  }
  // Setting up the LEDC and configuring the Back light pin
  // NOTE: this needs to be done after tft.init()
#if (ESP_ARDUINO_VERSION_MAJOR > 2)
  DEBUG_MSG("PWM LED code for version 3.x")
  ledcAttach(GFX_BL, LEDC_BASE_FREQ, LEDC_RESOLUTION);
#else
  DEBUG_MSG("PWM LED code for version 2.x")
  ledcSetup(LEDC_CHANNEL_0, LEDC_BASE_FREQ, LEDC_RESOLUTION); // backlight PWM
  ledcAttachPin(GFX_BL, LEDC_CHANNEL_0);
#endif
  setBacklight (backlight);
  showLogo();
  if (sdDetected) {
    while (millis() - timeButton < 3000) {                    // Pressing button on logo screen tries to update the firmware
      if (digitalRead(BTN_A) == LOW) {
        updateFirmware();
        delay(1000);
      }
    }
    currMode = SLIDE;
    currSlidePhase = SLIDE_INIT;
    DEBUG_MSG("%d", ESP.getFreeHeap())
  }
  else {
    currMode = NO_CARD;
    aniNoCard();
    DEBUG_MSG("No card detected")
  }
}

void loop() {
  checkButton();
  if (runServerHTTP) {
    server.handleClient();
    delay(1);
    if (runServerFTP)
      ftpSrv.handleFTP();
  }
  else {
    switch (currMode) {
      case NO_CARD:
        break;
      case SLIDE:
        slideShow();
        break;
      case SCRIPT:
        break;
      case SERVER:
        break;
    }
  }
}

////////////////////////////////////////////////////////////
// ***** SUPPORT *****
////////////////////////////////////////////////////////////

void   initPins() {
#ifdef DEV_DEVICE_INIT
  DEV_DEVICE_INIT();
#endif
  pinMode(BTN_A, INPUT);                                    // BOOT button
}

void initVariables() {
  EEPROM.begin(EEPROM_SIZE);
  if (EEPROM.read(EE_SIGNATURE) != 0xFC) {                  // EEPROM
    EEPROM.write(EE_BACKLIGHT, DEF_BACKLIGHT);
    EEPROM.write(EE_ROTATION, DEF_ROTATION);                // horizontal
    EEPROM.write(EE_SLIDE_TIME, DEF_SLIDE_TIME);
    EEPROM.write(EE_FPS, DEF_FPS);
    EEPROM.write(EE_SIGNATURE, 0xFC);
    EEPROM.commit();
    DEBUG_MSG("Setting default values");
  }
  eepromChanged = false;
  rotation  = EEPROM.read(EE_ROTATION);                     // Rotation. 0:Horizontal, 1:Vertical
  backlight = EEPROM.read(EE_BACKLIGHT);                    // Backlight 0..255
  if (backlight < USER_MIN_BL)
    backlight = USER_MIN_BL;
  statusSwitch = HIGH;
  timeButton = millis();
  runServerFTP = false;                                     // WiFi servers
  runServerHTTP = false;
  slideTime = EEPROM.read(EE_SLIDE_TIME);                   // slide mode
  playingVideo = false;
  vfps = EEPROM.read(EE_FPS);
  msFPS = 1000UL / (uint32_t)vfps;                          // Desired MPJEG frames per second interval
}

void setBacklight (uint8_t value) {                         // set PWM backlight
#if (ESP_ARDUINO_VERSION_MAJOR > 2)
  // Code for version 3.x
  ledcWrite(GFX_BL, value);
#else
  // Code for version 2.x
  ledcWrite(LEDC_CHANNEL_0, value);
#endif
  currBacklight = value;
}

void aliveAndKicking() {
  if (currBacklight != backlight) {
    setBacklight(backlight);
  }
  DEBUG_MSG("I'm alive: %d", backlight)
}

void checkButton() {
  uint8_t currSwitch;
  if (millis() - timeButton > timeoutButton) {
    timeButton = millis();
    currSwitch = digitalRead(BTN_A);
    if (statusSwitch != currSwitch) {
      if (currSwitch == LOW)
        startButton = millis();
      else {
        if ((millis() - startButton) > longPressTime) {
          playingVideo = false;
          currMode = SLIDE;
          currSlidePhase = SERVER_INIT;
        }
        else
          buttonPressed();
      }
      statusSwitch = currSwitch;
    }
  }
}
