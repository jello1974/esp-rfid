# Corecturi aplicate pe versiunea ESP8266

Aceleasi defecte gasite la portarea pe ESP32, corectate in sursele originale ESP8266 (netestat/necompilat):

- `wifi.esp` – `fallbacktoAPMode()`: buffer SSID de 16 octeti + `snprintf` (era 15 octeti pentru 15 caractere + terminator).
- `mqtt.esp` – `onMqttMessage`: mesajele mai mari decat bufferul sunt ignorate (se scria peste limita); `MqttMessage` nu se mai aloca inainte de verificarea cheii `cmd` (scurgere de memorie); `delete` in loc de `free()` pentru obiecte alocate cu `new`, inclusiv pe calea de eroare din `updateconf`; indexul releului din `open`/`close` este validat.
- `log.esp` – `logMaintenance("split")`: la lipsa de spatiu raspunde o singura data (fals), inchide si sterge fisierele goale create.
- `rfid.esp` – `rfidPrepareRead()`: Wiegand se citeste si pentru `READER_WIEGAND_RDM6300`.
- `platformio.ini` – `ArduinoJson@^6.21.5` (codul foloseste API-ul v6, nu 5.13.4).

- `rfid.esp` – programul orar: ziua si ora se iau acum din aceeasi conversie la ora locala (`localtime_r`); originalul lua ziua din UTC.
- `webserver.esp` – `ws.setAuthentication()` se apeleaza si dupa setarea parolei implicite „admin", deci WebSocket-ul nu mai ramane fara autentificare.

## Erori de compilare raportate (build `generic`)
- `no matching function for call to WIEGAND::begin(int&, int&, bool&)`: versiunea curenta a bibliotecii monkeyboard nu are `begin(d0, d1, removeParityBits)`. Am inclus implementarea in proiect (`src/WiegandLocal.h/.cpp`), cu ISR in `ICACHE_RAM_ATTR`, si am scos biblioteca din `lib_deps`.
- `AsyncTCP_RP2040W ... #error ... RASPBERRY_PI_PICO_W`: dependenta trasa de versiunile noi de ESP Async WebServer; adaugat `lib_ignore = AsyncTCP_RP2040W` in fiecare mediu.
- `fatal error: sdkconfig.h` din `AsyncTCP\src\AsyncTCP.h`: `AsyncTCP` este varianta pentru ESP32 si nu are ce cauta in build-ul ESP8266; `lib_ignore = AsyncTCP_RP2040W, AsyncTCP` in fiecare mediu.
- `config.esp`: `topicSuffix[7]` primea 7 caractere + terminator (avertismentul `-Wformat-overflow`): buffer de 8 + `snprintf`, iar topicul MQTT nou se aloca fix (80 de octeti) in loc de `strlen + sufix`.
