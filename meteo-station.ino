name: Build ESP32-C3 Firmware

on:
  push:
    branches: [ "main" ]
  workflow_dispatch:

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4

      - name: Install Arduino CLI
        uses: arduino/setup-arduino-cli@v2

      - name: Setup ESP32 Core and Libraries
        run: |
          arduino-cli config init
          URL=$(printf "https://github.io")
          arduino-cli config set board_manager.additional_urls "$URL"
          arduino-cli core update-index
          arduino-cli core install esp32:esp32
          arduino-cli lib install "Adafruit SSD1306" "Adafruit GFX Library" "Adafruit AHTX0" "Adafruit BMP280 Library"

      - name: Compile Sketch
        run: |
          mkdir -p build
          arduino-cli compile --fqbn esp32:esp32:esp32c3 --output-dir build meteo-station.ino

      - name: Upload Firmware Artifact
        uses: actions/upload-artifact@v4
        with:
          name: esp32c3-meteo-firmware
          path: build/*.bin
