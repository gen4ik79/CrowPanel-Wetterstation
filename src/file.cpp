#include "file.h"


void listDir(fs::FS &fs, const char *dirname, uint8_t levels) {
  Serial.printf("Verzeichnis: %s\n", dirname);

  File root = fs.open(dirname);
  if (!root) {
    Serial.println("  Fehler: Verzeichnis konnte nicht geoeffnet werden");
    return;
  }
  if (!root.isDirectory()) {
    Serial.println("  Hinweis: Kein Verzeichnis");
    return;
  }

  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {
      Serial.printf("  [DIR]  %s\n", file.name());
      if (levels > 0) {
        listDir(fs, file.path(), levels - 1);
      }
    } else {
      Serial.printf("  [FILE] %s  (%llu Bytes)\n",
                    file.name(), static_cast<unsigned long long>(file.size()));
    }
    file = root.openNextFile();
  }
}