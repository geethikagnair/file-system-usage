#include "SPIFFS.h"

void checkFileSystemUsage() {
  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS Mount Failed!");
    return;
  }


  size_t totalBytes = SPIFFS.totalBytes();
  size_t usedBytes = SPIFFS.usedBytes();
  size_t freeBytes = totalBytes - usedBytes;

  float usagePercent = (usedBytes * 100.0) / totalBytes;

  Serial.println("\n=== SPIFFS Filesystem Usage ===");
  Serial.printf("Total Space: %.2f KB\n", totalBytes / 1024.0);
  Serial.printf("Used Space: %.2f KB\n", usedBytes / 1024.0);
  Serial.printf("Free Space: %.2f KB\n", freeBytes / 1024.0);
  Serial.printf("Usage: %.2f%%\n", usagePercent);

  if (usagePercent > 80.0) {
    Serial.println("Warning: High file system usage!");
    cleanupOldFiles();
  }
}


void cleanupOldFiles() {
  Serial.println("Cleaning up old files...");
  File root = SPIFFS.open("/");
  File file = root.openNextFile();

  while (file) {
    Serial.printf("Deleting %s...\n", file.name());
    SPIFFS.remove(file.name());
    file = root.openNextFile();
  }

  Serial.println("Cleanup complete.");
}

void setup() {
  Serial.begin(115200);
  checkFileSystemUsage();
}

void loop() {
  delay(60000);
}
