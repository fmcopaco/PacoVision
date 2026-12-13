/*    PacoVision -- F. Cañada 2026 --  https://usuaris.tinet.cat/fmco/
*/

void handleRoot() {
  server.send(200, "text/html", mainHTML());
}

void handleSetupValue() {
  char html[200];
  if (server.args() > 0) {                                    // with arguments: /setval?rotation=1&backlight=10&tslide=5&fps=20
    DEBUG_MSG("Set values. Arguments: %d", server.args())
    String argument  = server.arg ("rotation");
    rotation = argument.toInt();
    argument  = server.arg ("backlight");
    setBacklight(argument.toInt());
    argument  = server.arg ("tslide");
    slideTime = argument.toInt();
    argument  = server.arg ("fps");
    vfps = argument.toInt();
    msFPS = 1000UL / (uint32_t)vfps;
    //save to EEPROM. currBacklight, rotation, timeslide
    EEPROM.write(EE_BACKLIGHT, currBacklight);
    EEPROM.write(EE_ROTATION, rotation);                      // horizontal
    EEPROM.write(EE_SLIDE_TIME, slideTime);
    EEPROM.write(EE_FPS, vfps);
    eepromChanged = true;
  }
  snprintf(html, 200, "setval#rotation=%d#backlight=%d#tslide=%d#fps=%d", rotation, currBacklight, slideTime, vfps);
  server.send(200, "text/html", html );
  DEBUG_MSG("Setup values: %s", html);
  saveEEPROM();
}

void handleSD() {
  if (sdDetected)
    server.send(200, "text/html", sdHTML());
  else
    server.send(200, "text/html", nocardHTML());
}

void handleFileUpload() {
  String filename;
  HTTPUpload& upload = server.upload();
  if (upload.status == UPLOAD_FILE_START) {
    //filename = upload.filename;
    if (root)
      filename = "/" + upload.filename;
    else
      filename = String(currFolder) + "/" + upload.filename;
    if (!filename.startsWith("/"))
      filename = "/" + filename;
    DEBUG_MSG("Upload Name: %s", filename.c_str());
    if (SD.exists(filename))                                  // delete previous file if exist
      SD.remove(filename);
    fsUploadFile = SD.open(filename, "w");                    // Open the file for writing in SD (create if it doesn't exist)
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (fsUploadFile)
      fsUploadFile.write(upload.buf, upload.currentSize);     // Write the received bytes to the file
  } else if (upload.status == UPLOAD_FILE_END) {
    if (fsUploadFile)                                         // If the file was successfully created
      fsUploadFile.close();                                   // Close the file
  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    if (fsUploadFile) {                                       // If the file was successfully created
      fsUploadFile.close();                                   // Close the file again
      if (SD.exists(filename))                                // delete partially uploaded file
        SD.remove(filename);
    }
  }
}


void handleFileUploadFinsihed() {                             // Handler called after the upload is finished
  if (server.upload().status == UPLOAD_FILE_ABORTED)
    server.send(500, "text/plain", "Upload aborted");
  else if (server.upload().totalSize > 0) {
    server.sendHeader("Location", "/sdcard");                 // Redirect the client to the success page
    server.send(303);
  } else
    server.send(500, "text/plain", "Upload Failed/Empty");
}

String mainHTML() {
  root = true;
  String msg = FPSTR(HTTP_HEADER);
  msg += FPSTR(IMG_BRIGHT);
  msg += FPSTR(IMG_SLIDE_DUR);
  msg += FPSTR(IMG_FPS);
  msg += FPSTR(IMG_LANDSCAPE);
  msg += FPSTR(IMG_PORTRAIT);
  msg += FPSTR(HTTP_ENDHEAD);
  msg += FPSTR(MAIN_PAGE);
  msg += FPSTR(SCRIPT_START);
  msg += FPSTR(SCRIPT_MAIN);
  msg += FPSTR(SCRIPT_END);
  msg += FPSTR(HTTP_END);
  msg.replace("%BACKLIGHT%", String(backlight));
  msg.replace("%SLIDEDUR%", String(slideTime));
  msg.replace("%ROTATION%", String((rotation > 0) ? 1 : 0));
  msg.replace("%FPS%", String(vfps));
  msg.replace("%VERSION%", getVersion());
  return msg;
}

String sdHTML() {
  uint16_t row;
  String argument;
  char filename[263];
  if (server.args() > 0) {                                    // with arguments: /sdcard?dir=myFolder
    argument = server.arg("dir");
    if (argument.length() > 0) {
      if (root)
        sprintf(currFolder, "/%s", argument.c_str());
      else
        sprintf(currFolder, "%s/%s", currFolder, argument.c_str());
      root = false;
      DEBUG_MSG("Open Folder. Argument: %s", argument.c_str())
    }
    argument = server.arg("delete");
    if (argument.length() > 0) {
      DEBUG_MSG("Delete file. Argument: %s", argument.c_str())
      if (root)
        sprintf(filename, "/%s", argument.c_str());
      else
        sprintf(filename, "%s/%s", currFolder, argument.c_str());
      DEBUG_MSG("Delete file: %s", filename)
      if (SD.exists(filename)) {
        SD.remove(filename);
      }
    }
  }
  else
    root = true;
  String msg = FPSTR(HTTP_HEADER);
  msg += FPSTR(IMG_FOLDER);
  msg += FPSTR(IMG_TRASH);
  msg += FPSTR(HTTP_ENDHEAD);
  msg += FPSTR(SD_MANAGER_PAGE);
  if (root)
    sprintf(currFolder, "/");
  msg.replace("%FOLDER%", String(currFolder));
  dir = SD.open(currFolder);
  if (dir) {
    msg += "<div align=\"center\"><table id=\"filelist\">";
    entry = dir.openNextFile();
    row = 0;
    while (entry) {
      msg += "<tr><td>";
      msg += String(entry.name());
      msg += "</td><td>";
      if (entry.isDirectory() == true)
        msg += "<img class=\"folder\" onclick=\"openFolderSD(" + String(row) + ");\">";
      else
        msg += "<img class = \"trash\" onclick=\"deleteFileSD(" + String(row) + ");\">";
      msg += "</td></tr>";
      entry.close();
      entry = dir.openNextFile();
      row++;
    }
    msg += "</table><hr><br><br></div><a class = \"button\" href=\"";
  }
  if (root)
    msg += "/\">&#9664;</a>";
  else
    msg += "/sdcard\">&#9650;</a>";
  msg += FPSTR(SCRIPT_START);
  msg += FPSTR(SCRIPT_SD_MANAGER);
  msg += FPSTR(SCRIPT_END);
  msg += FPSTR(HTTP_END);
  msg.replace("%VERSION%", getVersion());
  return msg;
}

String nocardHTML() {
  String msg = FPSTR(HTTP_HEADER);
  msg += FPSTR(IMG_NO_SD);
  msg += FPSTR(HTTP_ENDHEAD);
  msg += FPSTR(NO_SD_PAGE);
  msg += FPSTR(HTTP_END);
  return msg;
}
