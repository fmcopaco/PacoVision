/*    PacoVision -- F. Cañada 2026 --  https://usuaris.tinet.cat/fmco/
*/

size_t readNextFrame() {
  uint8_t prevByte, currByte;
  bool foundSOI;
  foundSOI = false;
  while (mjpegFile.available() > 1) {                 // 1. Find SOI marker (0xFF 0xD8) JPEG header
    prevByte = mjpegFile.read();
    if (prevByte == 0xFF) {
      currByte = mjpegFile.peek();
      if (currByte == 0xD8) {
        mjpegFile.read();                             // consume the 0xD8
        foundSOI = true;
        break;
      }
    }
  }
  if (!foundSOI)
    return 0;                                         // EOF reached without finding a new frame
  frameBuf[0] = 0xFF;
  frameBuf[1] = 0xD8;
  size_t idx = 2;
  prevByte = 0;                                       // 2. Read bytes until EOI marker (0xFF 0xD9) is found
  while (mjpegFile.available() && (idx < FRAME_BUF_SIZE)) {
    currByte = mjpegFile.read();
    frameBuf[idx++] = currByte;
    if ((prevByte == 0xFF) && (currByte == 0xD9)) {
      return idx;                                     // complete frame captured
    }
    prevByte = currByte;
  }
  DEBUG_MSG("WARN: frame incomplete or buffer too small");
  return 0;
}

bool openFileMJPEG(const char *filename) {
  int _scale, _x, _y, w, h, iMaxMCUs;
  unsigned long frameStart;
  mjpegFile = SD.open(filename, "r");
  if (!mjpegFile)
    return false;
  _scale = -1;
  playingVideo = true;
  frameStart = millis();
  size_t frameSize = readNextFrame();
  while ((frameSize != 0) && playingVideo) {
    if (jpeg.openRAM(frameBuf, frameSize, JPEGDraw)) {
      if (frameSize > maxFrameSize)
        maxFrameSize = frameSize;
      if (_scale == -1) {
        w = jpeg.getWidth();
        h = jpeg.getHeight();
        float ratio = (float)h / gfx->height();
        if (ratio <= 1) {
          _scale = 0;
          iMaxMCUs = gfx->width() / 16;
        } else if (ratio <= 2) {
          _scale = JPEG_SCALE_HALF;
          iMaxMCUs = gfx->width() / 8;
          w /= 2;
          h /= 2;
        } else if (ratio <= 4) {
          _scale = JPEG_SCALE_QUARTER;
          iMaxMCUs = gfx->width() / 4;
          w /= 4;
          h /= 4;
        } else {
          _scale = JPEG_SCALE_EIGHTH;
          iMaxMCUs = gfx->width() / 2;
          w /= 8;
          h /= 8;
        }
        jpeg.setMaxOutputSize(iMaxMCUs);
        _x = (w > gfx->width()) ? 0 : ((gfx->width() - w) / 2);
        _y = (gfx->height() - h) / 2;
      }
      jpeg.setPixelType(RGB565_BIG_ENDIAN);
      jpeg.decode(_x, _y, _scale);
      jpeg.close();
    }
    else {
      DEBUG_MSG("OpenRAM failed, frame size: %d", frameSize)
    }
    unsigned long elapsed = millis() - frameStart;    // Pace playback to target FPS
    if (elapsed < msFPS) {
      delay(msFPS - elapsed);
    }
    frameStart = millis();
    frameSize = readNextFrame();
    checkButton();
  }
  mjpegFile.close();
  playingVideo = false;
  return true;
}
