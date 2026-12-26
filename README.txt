SMART CLASSROOM ENERGY MANAGEMENT SYSTEM
Anirudh G, Register No 2547111, MCA Internet of Things

Simulator link: (paste your wokwi.com project link here)

RUN ON WOKWI.COM
1. Open https://wokwi.com/projects/new/esp32
2. Copy in the files from wokwi-web/ (sketch.ino, rules.h, diagram.json, libraries.txt) and start.
3. Click the PIR sensor and press "Simulate Motion". Click the LDR and DHT22 to change light and temperature.

RUN IN VS CODE
Install the Wokwi extension, open this folder and run "Wokwi: Start Simulator".
firmware.bin is included. To rebuild: pio run, then copy .pio/build/esp32dev/firmware.bin and .elf here.

TESTS
Rules on a PC:      g++ -std=c++17 -o test_rules test/test_rules.cpp && ./test_rules
Simulated ESP32:    cd test/wokwi && wokwi-cli --scenario t1_t7.yaml --timeout 90000 .
                    (needs a rebuild first for firmware.elf, and a WOKWI_CLI_TOKEN)
Wokwi scenarios cannot trigger the PIR part, so the automated test uses a push button on the same pin (GPIO 27).

FILES
Report_SmartClassroom.pdf   report: architecture, circuit, T1-T7 results, technical note
src/                        source code (rules.h: decisions, main.cpp: sensors, LEDs, Serial)
diagram.json, wokwi.toml    circuit
evidence/                   serial logs, test output, circuit rendering
