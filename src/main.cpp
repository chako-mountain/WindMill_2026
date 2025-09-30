// // 風速計用の、ロータリーエンコーダーのパルスをカウントするプログラム
// #include <Arduino.h>

// #define ENCODER_PIN_A 14
// #define ENCODER_PIN_B 15

// volatile long pulseCount = 0;
// unsigned long lastMillis = 0;



// void setup() {
//   pinMode(ENCODER_PIN_A, INPUT);
//   pinMode(ENCODER_PIN_B, INPUT);
//   attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_A), countPulse, RISING);

//   Serial.begin(9600);
//   Serial.println("Hello");

  
// }

// void loop() {
//   if (millis() - lastMillis >= 100) {
//     Serial.print("RPM: ");
//     Serial.println((pulseCount * 60.0) / 1000.0); // 1秒あたりの回転数を表示
//     pulseCount = 0;
//     lastMillis = millis();
//   }
// } 

 

// void countPulse() {
//   if (digitalRead(ENCODER_PIN_B) == HIGH) {
//     pulseCount++;
//   } else {
//     pulseCount--;
//   }
// }
  















// // 高度計のプログラム
// #include <Arduino.h>
// const int analogPin = A0;




// void setup() {
  
//   Serial.begin(9600);

//   for(int i=2;i<=5;i++){
//     pinMode(i,OUTPUT);
//   }

//   for(int i=10;i<=12;i++){
//     pinMode(i,OUTPUT);
//   }
// }

// void loop() {

//   int i=0;
//   int sensorValue;
//   double rawdata[5];

//   double h=0;

// for(i=0;i<5;i++){

//   sensorValue = analogRead(analogPin);

//   double voltage =sensorValue/1023.0*5.0;

//   rawdata[i]=voltage/4.9*1000*2;

//   h+=rawdata[i];
// }

//   double rawmin=rawdata[0];
//   double rawmax=rawdata[0];

//   for(i=1;i<5;i++){
//     if(rawdata[i]<rawmin){
//       rawmin=rawdata[i];
//     }

//     else if(rawdata[i]>rawmax){
//       rawmax=rawdata[i];
//     }
//   }

//   h=(h-rawmin-rawmax)/3.0;

//   Serial.print("h:");
//   Serial.println(h);
//   delay(100);

// }














// 姿勢計BNO055のプログラム
// #include <Arduino.h>

// #include <Wire.h>
// #include <Adafruit_Sensor.h>
// #include <Adafruit_BNO055.h>
// #include <utility/imumaths.h>

// /* This driver reads raw data from the BNO055

//    Connections
//    ===========
//    Connect SCL to analog 5
//    Connect SDA to analog 4
//    Connect VDD to 3.3V DC
//    Connect GROUND to common ground

//    History
//    =======
//    2015/MAR/03  - First release (KTOWN)
// */

// /* Set the delay between fresh samples */
// #define BNO055_SAMPLERATE_DELAY_MS (100)

// // Check I2C device address and correct line below (by default address is 0x29 or 0x28)
// //                                   id, address
// Adafruit_BNO055 bno = Adafruit_BNO055(-1, 0x28, &Wire);

// /**************************************************************************/
// /*
//     Arduino setup function (automatically called at startup)
// */
// /**************************************************************************/
// void setup(void)
// {
//   Serial.begin(115200);

//   while (!Serial) delay(10);  // wait for serial port to open!

//   Serial.println("Orientation Sensor Raw Data Test"); Serial.println("");

//   /* Initialise the sensor */
//   if(!bno.begin())
//   {
//     /* There was a problem detecting the BNO055 ... check your connections */
//     Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
//     while(1);
//   }

//   delay(1000);

//   /* Display the current temperature */
//   int8_t temp = bno.getTemp();
//   Serial.print("Current Temperature: ");
//   Serial.print(temp);
//   Serial.println(" C");
//   Serial.println("");

//   bno.setExtCrystalUse(true);

//   Serial.println("Calibration status values: 0=uncalibrated, 3=fully calibrated");
// }

// /**************************************************************************/
// /*
//     Arduino loop function, called once 'setup' is complete (your own code
//     should go here)
// */
// /**************************************************************************/
// void loop(void)
// {
//   // Possible vector values can be:
//   // - VECTOR_ACCELEROMETER - m/s^2
//   // - VECTOR_MAGNETOMETER  - uT
//   // - VECTOR_GYROSCOPE     - rad/s
//   // - VECTOR_EULER         - degrees
//   // - VECTOR_LINEARACCEL   - m/s^2
//   // - VECTOR_GRAVITY       - m/s^2
//   imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);

//   /* Display the floating point data */
//   Serial.print("X: ");
//   Serial.print(euler.x());
//   Serial.print(" Y: ");
//   Serial.print(euler.y());
//   Serial.print(" Z: ");
//   Serial.print(euler.z());
//   Serial.print("\t\t");

//   /*
//   // Quaternion data
//   imu::Quaternion quat = bno.getQuat();
//   Serial.print("qW: ");
//   Serial.print(quat.w(), 4);
//   Serial.print(" qX: ");
//   Serial.print(quat.x(), 4);
//   Serial.print(" qY: ");
//   Serial.print(quat.y(), 4);
//   Serial.print(" qZ: ");
//   Serial.print(quat.z(), 4);
//   Serial.print("\t\t");
//   */

//   /* Display calibration status for each sensor. */
//   uint8_t system, gyro, accel, mag = 0;
//   bno.getCalibration(&system, &gyro, &accel, &mag);
//   Serial.print("CALIBRATION: Sys=");
//   Serial.print(system, DEC);
//   Serial.print(" Gyro=");
//   Serial.print(gyro, DEC);
//   Serial.print(" Accel=");
//   Serial.print(accel, DEC);
//   Serial.print(" Mag=");
//   Serial.println(mag, DEC);

//   delay(BNO055_SAMPLERATE_DELAY_MS);
// }










/*
  SD card datalogger

  This example shows how to log data from three analog sensors
  to an SD card using the SD library. Pin numbers reflect the default
  SPI pins for Uno and Nano models

  The circuit:
   analog sensors on analog pins 0, 1, and 2
   SD card attached to SPI bus as follows:
 ** SDO - pin 11
 ** SDI - pin 12
 ** CLK - pin 13
 ** CS - depends on your SD card shield or module.
 		Pin 10 used here for consistency with other Arduino examples
    (for MKR Zero SD: SDCARD_SS_PIN)

  created  24 Nov 2010
  modified  24 July 2020
  by Tom Igoe

  This example code is in the public domain.

*/
//　SDカード保存用のコード
#include <Arduino.h>

#include <SPI.h>
#include <SD.h>

const int chipSelect = 10;

void setup() {
  // Open serial communications and wait for port to open:
  Serial.begin(9600);
  // wait for Serial Monitor to connect. Needed for native USB port boards only:
  while (!Serial);

  Serial.print("Initializing SD card...");

  if (!SD.begin(chipSelect)) {
    Serial.println("initialization failed. Things to check:");
    Serial.println("1. is a card inserted?");
    Serial.println("2. is your wiring correct?");
    Serial.println("3. did you change the chipSelect pin to match your shield or module?");
    Serial.println("Note: press reset button on the board and reopen this Serial Monitor after fixing your issue!");
    while (true);
  }

  Serial.println("initialization done.");
}

void loop() {
  // make a string for assembling the data to log:
  String dataString = "";

  // read three sensors and append to the string:
  for (int analogPin = 0; analogPin < 3; analogPin++) {
    int sensor = analogRead(analogPin);
    dataString += String(sensor);
    if (analogPin < 2) {
      dataString += ",";
    }
  }

  // open the file. note that only one file can be open at a time,
  // so you have to close this one before opening another.
  File dataFile = SD.open("datalog.txt", FILE_WRITE);

  // if the file is available, write to it:
  if (dataFile) {
    dataFile.println(dataString);
    dataFile.close();
    // print to the serial port too:
    Serial.println(dataString);
    
  }
  // if the file isn't open, pop up an error:
  else {
    Serial.println("error opening datalog.txt");
  }
}
