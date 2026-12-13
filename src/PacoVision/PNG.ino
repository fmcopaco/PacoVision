/*    PacoVision -- F. Cañada 2026 --  https://usuaris.tinet.cat/fmco/
*/

void *myOpen(const char *filename, int32_t *size) {
  //DEBUG_MSG("Attempting to open %s\n", filename);
  pngFile = SD.open(filename, "r");
  *size = pngFile.size();
  return &pngFile;
}


void myClose(void *handle) {
  if (pngFile)
    pngFile.close();
}


int32_t myRead(PNGFILE *handle, uint8_t *buffer, int32_t length) {
  if (!pngFile)
    return 0;
  return pngFile.read(buffer, length);
}


int32_t mySeek(PNGFILE *handle, int32_t position) {
  if (!pngFile)
    return 0;
  return pngFile.seek(position);
}


int PNGDraw(PNGDRAW *pDraw) {                // Function to draw pixels to the display
  uint16_t usPixels[320];
  uint8_t usMask[320];

  //DEBUG_MSG("Draw pos = 0,%d. size = %d x 1\n", pDraw->y, pDraw->iWidth);
  png.getLineAsRGB565(pDraw, usPixels, PNG_RGB565_LITTLE_ENDIAN, 0x00000000);
  png.getAlphaMask(pDraw, usMask, 1);
  gfx->draw16bitRGBBitmapWithMask(xOffset, yOffset + pDraw->y, usPixels, usMask, pDraw->iWidth, 1);
  return 1;
}


bool openFilePNG (const char *filename) {
  if (png.open(filename, myOpen, myClose, myRead, mySeek, PNGDraw) == PNG_SUCCESS) {
    int16_t pw = png.getWidth();
    int16_t ph = png.getHeight();
    xOffset = (gfx->width() - pw) / 2;
    yOffset = (gfx->height() - ph) / 2;
    png.decode(NULL, 0);
    png.close();
    return true;
  }
  return false;
}


void slideShow() {
  char fname[263];
  switch (currSlidePhase) {
    case NO_IMAGES:
      break;
    case SLIDE_INIT:
      filecount = 0;
      sprintf(currFolder, "/");
      slideDir = SD.open(currFolder);
      if (slideDir) {
        currSlidePhase = SLIDE_SHOW;
        slideDir.rewindDirectory();
        if (!slideDir.isDirectory()) {
          DEBUG_MSG("Root is not a directory!")
        }
        maxFrameSize = 0;
      }
      else {
        currSlidePhase = NO_IMAGES;
        aniNoImages();
        DEBUG_MSG("ERROR openning root")
      }
      setRotationTFT();
      break;
    case SLIDE_SHOW:
      entry = slideDir.openNextFile();
      if (entry) {
        DEBUG_MSG("Find file or directory")
        if (entry.isDirectory() == false) {
          snprintf(fname, 263, "/%s", entry.name());
          DEBUG_MSG("File: %s", fname);
          switch (checkFileType(fname)) {
            case FTYPE_PNG:
              gfx->fillScreen(RGB565_BLACK);
              openFilePNG(fname);
              filecount = filecount + 1;
              timeSlideIni = millis();
              currSlidePhase = SLIDE_WAIT;
              break;
            case FTYPE_JPG:
              gfx->fillScreen(RGB565_BLACK);
              openFileJPG(fname);
              filecount = filecount + 1;
              timeSlideIni = millis();
              currSlidePhase = SLIDE_WAIT;
              break;
            case FTYPE_MJPEG:
              frameBuf = (uint8_t *)malloc(FRAME_BUF_SIZE);
              DEBUG_MSG("HEAP %d", ESP.getFreeHeap())
              gfx->fillScreen(RGB565_BLACK);
              openFileMJPEG(fname);
              filecount = filecount + 1;
              free(frameBuf);
              DEBUG_MSG("FREE %d", ESP.getFreeHeap())
              break;
          }
        }
        else {
          DEBUG_MSG("DIR: %s", entry.name())
        }
        entry.close();
      }
      else {
        currSlidePhase = SLIDE_END;
        DEBUG_MSG("No more files")
      }
      break;
    case SLIDE_WAIT:
      if (slideTime > 0) {                    // slideTime: 0:Button
        if (millis() - timeSlideIni > ((unsigned long)slideTime * 1000UL)) {
          currSlidePhase = SLIDE_SHOW;
        }
      }
      break;
    case SLIDE_END:
      if (filecount == 0) {
        currSlidePhase = NO_IMAGES;
        aniNoImages();
        DEBUG_MSG("No .PNG .JPG or .MJPEG files found");
      }
      else {
        currSlidePhase = SLIDE_INIT;
        DEBUG_MSG("Max. frame size: %d", maxFrameSize)
      }
      if (slideDir)
        slideDir.close();
      break;
    case SERVER_INIT:
      startWiFiAP();
      break;
  }
}

uint8_t checkFileType(char *filename) {
  const int len = strlen(filename);
  if (len > 3 && strcmp(filename + len - 3, "png") == 0)
    return FTYPE_PNG;
  if (len > 3 && strcmp(filename + len - 3, "PNG") == 0)
    return FTYPE_PNG;
  if (len > 3 && strcmp(filename + len - 3, "jpg") == 0)
    return FTYPE_JPG;
  if (len > 3 && strcmp(filename + len - 3, "JPG") == 0)
    return FTYPE_JPG;
  if (len > 5 && strcmp(filename + len - 5, "mjpeg") == 0)
    return FTYPE_MJPEG;
  if (len > 5 && strcmp(filename + len - 5, "MJPEG") == 0)
    return FTYPE_MJPEG;
  return FTYPE_UNKNOW;
}
