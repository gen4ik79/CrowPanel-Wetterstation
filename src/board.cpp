#include "board.h"





bool board_i2cScanForAddress(uint8_t address) {
  Wire.beginTransmission(address);
  return (Wire.endTransmission() == 0);
}


void board_sendI2CCommand(uint8_t command) {
  uint8_t error;
  // Start sending commands to the specified address
  Wire.beginTransmission(0x30);
  // Send command
  Wire.write(command);
  //  End transmission and return status
  error = Wire.endTransmission();

  if (error == 0) {
    Serial.print("command 0x");
    Serial.print(command, HEX);
    Serial.println(" Sent successfully");
  } else {
    Serial.print("Command sent error, error code:");
    Serial.println(error);
  }
}

// 0 is the brightest backlight.    / 245 backlight off   (0-245)
void board_set_lcd_brightes(uint8_t bg)
{
  if(bg>245)bg=245;

    Wire.beginTransmission(0x30);
  // Send command
    Wire.write(bg);
}



void board_start_hardware(void)
{
  delay(50);
  while (1) {
    if (board_i2cScanForAddress(0x30) && board_i2cScanForAddress(0x5D)) {
      Serial.print("The microcontroller is detected: address 0x");
      Serial.println(0x30, HEX);
      Serial.print("The microcontroller is detected: address 0x");
      Serial.println(0x5D, HEX);
      break;
    } else {
      Serial.print("No microcontroller was detected: address 0x");
      Serial.println(0x30, HEX);
      Serial.print("No microcontroller was detected: address 0x");
      Serial.println(0x5D, HEX);
      //Prevent the microcontroller did not start to adjust the bright screen
      board_sendI2CCommand(250);    // 250 : Activate touch screen
      pinMode(1, OUTPUT);
      digitalWrite(1, LOW);
      //ioex.output(2, TCA9534::Level::L);
      //ioex.output(2, TCA9534::Level::H);
      delay(120);
      pinMode(1, INPUT);

      delay(100);
    }
  }
  // Start sending command 0 to address 0x30
  board_sendI2CCommand(0);  // 0 is the brightest backlight.    / 245 backlight off   (0-245)

  

}























uint16_t rgb(uint8_t r,uint8_t g,uint8_t b)
{
  uint16_t ret=(r & 0b11111);
  ret=ret<<5;
  ret=ret|(g & 0b111111);
  ret = ret <<6;
  ret=ret|(b & 0b11111);
  return ret;

}