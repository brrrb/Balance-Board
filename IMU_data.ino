#include <Wire.h>
#include <math.h>

int16_t AcX, AcY, AcZ, Tmp, GyX, GyY, GyZ;
int AcXcal, AcYcal, AcZcal, GyXcal, GyYcal, GyZcal, tcal;
double t, tx, tf, pitch, roll;

void setup() {

  Wire.begin();
  Wire.beginTransmission(0x68); // Address of IMU within gyro
  Wire.write(0x6B); // fixme check
  Wire.write(0); // fixme check
  Wire.endTransmission(true); // 'true' drops I2C bus
  Serial.begin(9600);

}

void loop() {

  Wire.beginTransmission(0x68);
  Wire.write(0x3B); // Read accelerometer data register
  Wire.endTransmission(false); // fixme put false

  int bs = Wire.requestFrom(0x68, 14, true); // returns # of bytes in read buffer

  if(bs>0 && bs<14) { // fixme if statement checks if some data is returned
    delay(1000);
    Serial.print("Bytes available: ");
    Serial.println(bs);
  }
  else if(bs != 14) { // fixme else checks if 14 bytes read, each byte represents data value
    Serial.println("I2C read failed, looping again");
    delay(500);
    return;
  }

  // Defaults values (I think?)
  AcXcal = -950;
  AcYcal = -300;
  AcZcal = 0;
  tcal = -1600;
  GyXcal = 480;
  GyYcal = 170;
  GyZcal = 210;

  // Read from buffer
  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();
  Tmp = Wire.read() << 8 | Wire.read();
  GyX = Wire.read() << 8 | Wire.read();
  GyY = Wire.read() << 8 | Wire.read();
  GyZ = Wire.read() << 8 | Wire.read();

  // Some math
  tx = Tmp + tcal;
  t = tx / 340 + 36.53;
  tf = (t * 9 / 5) + 32;

  // Print out data values
  getAngle(AcX, AcY, AcZ);
  Serial.print("Angle: ");
  Serial.print("Pitch = ");
  Serial.print(pitch);
  Serial.print(" Roll = ");
  Serial.println(roll);
  Serial.print("Accelerometer: ");
  Serial.print("X = ");
  Serial.print(AcX + AcXcal);
  Serial.print(" Y = ");
  Serial.print(AcY + AcYcal);
  Serial.print(" Z = ");
  Serial.println(AcZ + AcZcal);
  Serial.print("Temperature in celsius = ");
  Serial.print(t);
  Serial.print(" fahrenheit = ");
  Serial.println(tf);
  Serial.print("Gyroscope: ");
  Serial.print("X = ");
  Serial.print(GyX + GyXcal);
  Serial.print(" Y = ");
  Serial.print(GyY + GyYcal);
  Serial.print(" Z = ");
  Serial.println(GyZ + GyZcal);
  delay(1000);

}

void getAngle(int Ax, int Ay, int Az) {

  double x = Ax;
  double y = Ay;
  double z = Az;
  pitch = atan(x / sqrt((y * y) + (z * z)));
  roll = atan(y / sqrt((x * x) + (z * z)));
  pitch = pitch * (180.0 / 3.14);
  roll = roll * (180.0 / 3.14) ;

}