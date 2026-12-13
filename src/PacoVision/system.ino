/*    PacoVision -- F. Cañada 2026 --  https://usuaris.tinet.cat/fmco/
*/

void setRotationTFT() {
  if (rotation > 0)
    gfx->setRotation(VERTICAL_ROTATION);
  else
    gfx->setRotation(GFX_ROTATION);

}

void startWiFiAP() {
  uint8_t mac_address[6];
  int8_t power;
  if (runServerHTTP) {                                                          // server already running
    if (runServerFTP) {
      showDataFTP();                                                            // if FTP server running show connecting data
    }
  }
  else {
    setBacklight(0);                                                            // reduce consumption temporary
    WiFi.mode(WIFI_AP);                                                         // start servers in AP mode
    esp_read_mac(mac_address, ESP_MAC_WIFI_SOFTAP);                             // get the mac address of this chip to make it unique in the building
    sprintf(AP_ssid, "%s-%02X%02X", prjStr, mac_address[4], mac_address[5]);    // Use the hex version of the MAC address as our SSID
    esp_ap_ssid_gateway(AP_ssid);                                               // set the gateway same as SSID
    WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));                 // subnet 255.255.255.0
    WiFi.softAP(AP_ssid, AP_password);
    esp_wifi_get_max_tx_power(&power);
    delay(100);
    DEBUG_MSG("WiFi power: %d", power);                                         // 78: 19.5dBm, 76: 19dBm, 74: 18.5dBm, 68: 17dBm, 60: 15dBm, 52: 13dBm, 44: 11dBm, 34: 8.5dBm, 28: 7dBm, 20: 5dBm, 8: 2dBm, -4: -1dBm
    esp_wifi_set_max_tx_power(PACOVISION_WIFI_POWER);                           // val is in units of 0.25 dBm (e.g., 28 = 7 dBm, max is 82 for 20.5 dBm)
    server.on("/", handleRoot);
    server.on("/setval", handleSetupValue);
    server.on("/sdcard", HTTP_GET, handleSD);                                   // if the client requests the SD page
    server.on("/sdcard", HTTP_POST, handleFileUploadFinsihed, handleFileUpload);
    server.onNotFound([]() {
      server.send(404, "text/plain", "Not found");
    });
    server.begin();
    esp_wifi_get_max_tx_power(&power);
    DEBUG_MSG("WiFi power: %d", power);                                         // 78: 19.5dBm, 76: 19dBm, 74: 18.5dBm, 68: 17dBm, 60: 15dBm, 52: 13dBm, 44: 11dBm, 34: 8.5dBm, 28: 7dBm, 20: 5dBm, 8: 2dBm, -4: -1dBm
    showFTP = false;
    currMode = SERVER;
    runServerHTTP = true;
    DEBUG_MSG("HTTP Server started")
    if (sdDetected) {
      ftpSrv.begin();
      runServerFTP = true;
    }
    aliveAndKicking();
    showDataFTP();
  }
}

void showDataFTP() {
  uint16_t xOff, yOff;
  IPAddress  myLocalIP;
  char credentialsBuf[100];

  gfx->setRotation(GFX_ROTATION);
  gfx->fillScreen(RGB565_WHITE);
  gfx->drawRect(0, 0, gfx->width(), gfx->height(), RGB565_BLUE);
  gfx->drawBitmap((gfx->width() / 2) - 16, 5, wifi, 32, 24, RGB565_BLACK, RGB565_WHITE);
  if (gfx->width() > 160) {
    gfx->setFont(&FreeSansBold9pt7b);
    xOff = 80;
    yOff = 20;
  }
  else {
    gfx->setFont(&FreeSansBold8pt7b);
    xOff = 0;
    yOff = 0;
  }
  if (showFTP) {
    sprintf(credentialsBuf, "ftp://paco:vision@%d.%d.%d.%d/", apIP[0], apIP[1], apIP[2], apIP[3]);
    gfx->setCursor(5, 45 + (yOff / 2));
    gfx->println(credentialsBuf);
  }
  else {
    gfx->setTextColor(RGB565_BLACK);
    gfx->setCursor(5 + xOff, 45 + (yOff / 2));
    gfx->println(AP_ssid);
    myLocalIP = WiFi.softAPIP();
    sprintf(credentialsBuf, "IP: %d.%d.%d.%d", myLocalIP[0], myLocalIP[1], myLocalIP[2], myLocalIP[3]);
    gfx->setCursor(5 + xOff, 65 + yOff);
    gfx->println(credentialsBuf);
  }
  showFTP = !showFTP;
  aliveAndKicking();
}

void showLogo() {
  gfx->setRotation(GFX_ROTATION);
  gfx->fillScreen(RGB565_WHITE);
  gfx->drawRect(0, 0, gfx->width(), gfx->height(), RGB565_BLUE);
  gfx->setTextColor(RGB565_BLACK);
  if (gfx->width() > 160)
    gfx->setFont(&FreeSansBold9pt7b);
  else
    gfx->setFont(&FreeSansBold8pt7b);
  gfx->setCursor(5, (gfx->height() / 2) + 20);
  gfx->print(prjStr);
  gfx->drawBitmap(40, (gfx->height() / 2) - 25, sdcard, 24, 24, RGB565_BLACK, RGB565_WHITE);
  gfx->drawBitmap(gfx->width() - 50, 10, cara_paco48x64, 48, 64, RGB565_BLACK, RGB565_WHITE);
}

void aniNoCard() {
  uint8_t yPos, n;
  for (n = 0; n < 32; n++) {
    yPos = (gfx->height() / 2) - 29 + ((n & 0x03) * 4);
    gfx->drawBitmap(70, yPos, insertsd, 16, 16, RGB565_RED, RGB565_WHITE);
    delay(300);
    gfx->fillRect(70, yPos, 16, 16, RGB565_WHITE);
  }
  gfx->fillScreen(RGB565_BLACK);
  setBacklight (0);                                                             // TFT black & no light
}

void aniNoImages() {
  uint8_t yPos, n;
  gfx->setRotation(GFX_ROTATION);
  yPos = (gfx->height() / 2) - 25;
  for (n = 0; n < 20; n++) {
    gfx->drawBitmap(70, yPos, no_image, 24, 24, RGB565_BLACK, RGB565_WHITE);
    delay(300);
    gfx->fillRect(70, yPos, 24, 24, RGB565_WHITE);
    delay(300);
  }
  gfx->fillScreen(RGB565_BLACK);
  setBacklight (0);                                                             // TFT black & no light
}

void buttonPressed() {                                                          // short press
  aliveAndKicking();
  switch (currMode) {
    case NO_CARD:
      showLogo();
      aniNoCard();
      break;
    case SLIDE:
      switch (currSlidePhase) {
        case SLIDE_WAIT:
          currSlidePhase = SLIDE_SHOW;
          break;
        case NO_IMAGES:
          showLogo();
          aniNoImages();
          break;
        case SLIDE_SHOW:
          playingVideo = false;
          break;
      }
      break;
    case SCRIPT:
      break;
    case SERVER:
      if (runServerFTP)
        showDataFTP();
      break;
  }
}

void saveEEPROM() {
  if (eepromChanged) {
    EEPROM.commit();
    eepromChanged = false;
  }
}

void updateFirmware() {
  char filename[64];;
  if (sdDetected) {
#if defined(CONFIG_IDF_TARGET_ESP32C6)
    strcpy(filename, "/PacoVision.ino.esp32c6.bin");
#endif
#if defined(CONFIG_IDF_TARGET_ESP32S3)
    strcpy(filename, "/PacoVision.ino.esp32s3.bin");
#endif
#if defined(CONFIG_IDF_TARGET_ESP32)
    strcpy(filename, "/PacoVision.ino.esp32.bin");
#endif
    File firmware =  SD.open(filename);
    if (firmware) {
      gfx->drawRect(2, (gfx->height() / 2) - 27, 102, 26, RGB565_NAVY);
      gfx->fillRect(3, (gfx->height() / 2) - 26,  100, 24, RGB565_CYAN);
      Update.onProgress(progressCallBack);
      Update.begin(firmware.size(), U_FLASH);
      Update.writeStream(firmware);
      if (Update.end()) {
        DEBUG_MSG("Update done!")
        gfx->fillRect(3, (gfx->height() / 2) - 26,  100, 24, RGB565_GREEN);
        gfx->drawBitmap(40, (gfx->height() / 2) - 26, updating, 24, 24, RGB565_YELLOW, RGB565_GREEN);
      }
      else {
        DEBUG_MSG("Update Error")
        gfx->fillRect(3, (gfx->height() / 2) - 26,  100, 24, RGB565_RED);
      }
      firmware.close();
      delay(2000);
      ESP.restart();
    }
  }
}


void progressCallBack(size_t currSize, size_t totalSize) {                              // Update progress status
  uint16_t done;
  done = (uint16_t)((currSize * 100) / totalSize);
  gfx->fillRect(3, (gfx->height() / 2) - 26,  done, 24, RGB565_DARKCYAN);
  gfx->fillRect(3 + done, (gfx->height() / 2) - 26,  100 - done, 24, RGB565_CYAN);
  //gfx->drawBitmap(40, (gfx->height() / 2) - 25, updating, 24, 24, RGB565_BLACK, RGB565_BLACK);
  DEBUG_MSG("CALLBACK:  Update process at %d of %d bytes...n", currSize, totalSize);
  DEBUG_MSG("%d updated", done)
}


String getVersion() {
  String msg = String("v") + String(VER_H) + String(".") + String(VER_L) + String(VER_R);
  return msg;
}
