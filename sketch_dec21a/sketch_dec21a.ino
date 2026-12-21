void setup() {
  
}

void loop() {
    rgbLedWrite(RGB_BUILTIN, 50, 0, 0); // Rosu
    delay(1000);

    rgbLedWrite(RGB_BUILTIN, 0, 50, 0); // Verde
    delay(1000);

    rgbLedWrite(RGB_BUILTIN, 0, 0, 50); // Albastru
    delay(1000);

    rgbLedWrite(RGB_BUILTIN, 0, 0, 0);  // Stins
    delay(1000);
}