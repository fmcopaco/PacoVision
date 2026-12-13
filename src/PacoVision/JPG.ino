/*    PacoVision -- F. Cañada 2026 --  https://usuaris.tinet.cat/fmco/
*/

void * myOpenJPG(const char *filename, int32_t *size) {
  jpgFile = SD.open(filename);
  *size = jpgFile.size();
  return &jpgFile;
}
void myCloseJPG(void *handle) {
  if (jpgFile) jpgFile.close();
}
int32_t myReadJPG(JPEGFILE *handle, uint8_t *buffer, int32_t length) {
  if (!jpgFile) return 0;
  return jpgFile.read(buffer, length);
}
int32_t mySeekJPG(JPEGFILE *handle, int32_t position) {
  if (!jpgFile) return 0;
  return jpgFile.seek(position);
}

// Function to draw pixels to the display
int JPEGDraw(JPEGDRAW *pDraw) {
  gfx->draw16bitBeRGBBitmap(pDraw->x, pDraw->y, pDraw->pPixels, pDraw->iWidth, pDraw->iHeight);
  return 1;
}

bool openFileJPG (const char *filename) {
  int _scale, iMaxMCUs;
  if (jpeg.open(filename, myOpenJPG, myCloseJPG, myReadJPG, mySeekJPG, JPEGDraw)) {
    int16_t pw = jpeg.getWidth();
    int16_t ph = jpeg.getHeight();

    float ratio = (float)ph / gfx->height();
    if (ratio <= 1) {
      _scale = 0;
      iMaxMCUs = gfx->width() / 16;
    } else if (ratio <= 2) {
      _scale = JPEG_SCALE_HALF;
      iMaxMCUs = gfx->width() / 8;
      pw /= 2;
      ph /= 2;
    } else if (ratio <= 4) {
      _scale = JPEG_SCALE_QUARTER;
      iMaxMCUs = gfx->width() / 4;
      pw /= 4;
      ph /= 4;
    } else {
      _scale = JPEG_SCALE_EIGHTH;
      iMaxMCUs = gfx->width() / 2;
      pw /= 8;
      ph /= 8;
    }
    jpeg.setMaxOutputSize(iMaxMCUs);
    
    xOffset = (gfx->width() - pw) / 2;
    yOffset = (gfx->height() - ph) / 2;
    jpeg.setPixelType(RGB565_BIG_ENDIAN);
    jpeg.decode(xOffset, yOffset, _scale);
    jpeg.close();
    return true;
  }
  else {
    DEBUG_MSG("JPEG open failed")
  }
  return false;
}
