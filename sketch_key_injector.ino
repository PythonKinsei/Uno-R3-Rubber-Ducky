// Arduino Uno R3 + ATmega16U2 running keyboard firmware.
// The 328P sends 8-byte HID reports over Serial to the 16U2.
// Target PC uses UK keyboard layout.

void sendReport(uint8_t mod, uint8_t key) {
  uint8_t buf[8] = {mod, 0, key, 0, 0, 0, 0, 0};
  Serial.write(buf, 8);
}

void releaseAll() {
  uint8_t buf[8] = {0};
  Serial.write(buf, 8);
}

void tapKey(uint8_t mod, uint8_t key) {
  sendReport(mod, key);
  delay(3);
  releaseAll();
  delay(3);
}

void typeString(const char *s) {
  for (; *s; s++) {
    char c = *s;
    uint8_t key = 0, mod = 0;
    if (c >= 'a' && c <= 'z')      key = 0x04 + (c - 'a');
    else if (c >= 'A' && c <= 'Z') { key = 0x04 + (c - 'A'); mod = 0x02; }
    else if (c >= '1' && c <= '9') key = 0x1E + (c - '1');
    else if (c == '0')             key = 0x27;
    else if (c == ' ')             key = 0x2C;
    else if (c == '\n')            key = 0x28;
    else if (c == '.')             key = 0x37;
    else if (c == '-')             key = 0x2D;
    else if (c == '_')             { key = 0x2D; mod = 0x02; }
    else if (c == '/')             key = 0x38;
    else if (c == ':')             { key = 0x33; mod = 0x02; }
    else if (c == '=')             key = 0x2E;
    else if (c == '&')             { key = 0x24; mod = 0x02; }
    else if (c == '?')             { key = 0x38; mod = 0x02; }
    else if (c == '"')             { key = 0x1F; mod = 0x02; }   // UK: Shift+2
    else if (c == '(')             { key = 0x26; mod = 0x02; }
    else if (c == ')')             { key = 0x27; mod = 0x02; }
    else if (c == '[')             key = 0x2F;
    else if (c == ']')             key = 0x30;
    else if (c == '{')             { key = 0x2F; mod = 0x02; }
    else if (c == '}')             { key = 0x30; mod = 0x02; }
    else if (c == '|')             { key = 0x64; mod = 0x02; }   // UK: Shift+non-US key
    else if (c == '%')             { key = 0x22; mod = 0x02; }
    else if (c == ',')             key = 0x36;
    else if (c == ';')             key = 0x33;
    if (key) tapKey(mod, key);
  }
}

void setup() {
  Serial.begin(9600);                 // must be 9600
  delay(100000);                       // 100 second wait before doing anything
}

void loop() {
  tapKey(0x08, 0x15);                 // Win + R
  delay(500);
  typeString("cmd\n");
  delay(1000);

  // Set volume to 100%: 50 volume-up presses (+2% each), also unmutes
  typeString("powershell -c \"1..50|%{(New-Object -ComObject WScript.Shell).SendKeys([char]175)}\"\n");
  delay(4000);                        // wait for PowerShell to finish

  typeString("start msedge --new-window \"https://www.youtube.com/watch?v=vo5dAbV0HsQ&list=RDvo5dAbV0HsQ&start_radio=1\"\n");
  delay(1500);
  typeString("exit\n");

  delay(2000);                        // wait 2 seconds, then repeat
}
