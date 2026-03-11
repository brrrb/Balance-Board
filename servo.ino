#include <Wire.h>
#include <math.h>
 
// Arduino Uno I2C pins:
// SDA -> A4
// SCL -> A5
 
// MPU6050 I2C address
const int MPU_ADDR = 0x68;
 
// Raw sensor data
int16_t AcX, AcY, AcZ;
int16_t Tmp;
int16_t GyX, GyY, GyZ;
 
// Calibration offsets
int AcXcal = -950;
int AcYcal = -300;
int AcZcal = 0;
int tcal   = -1600;
int GyXcal = 480;
int GyYcal = 170;
int GyZcal = 210;
 
// Processed values
double tempC, tempF;
double pitch, roll;
 
void setup() {
  Serial.begin(9600);
 
  // Start I2C communication
  // On Arduino Uno:
  // SDA = A4
  // SCL = A5
  Wire.begin();
 
  delay(1000);
  Serial.println("Starting MPU6050...");
 
  // Wake up MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);   // Power management register
  Wire.write(0x00);   // Wake up sensor
  byte error = Wire.endTransmission(true);
 
  if (error != 0) {
    Serial.print("MPU6050 not found. I2C error: ");
    Serial.println(error);
    Serial.println("Check wiring:");
    Serial.println("VCC -> 5V");
    Serial.println("GND -> GND");
    Serial.println("SDA -> A4");
    Serial.println("SCL -> A5");
    while (1); // Stop here if not connected
  }
 
  Serial.println("MPU6050 connected");
  Serial.println("Open Serial Monitor at 9600 baud");
  delay(1000);
}
 
void loop() {
  // Tell MPU6050 to start reading from register 0x3B
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  byte error = Wire.endTransmission(false);
 
  if (error != 0) {
    Serial.print("I2C write failed. Error: ");
    Serial.println(error);
    delay(500);
    return;
  }
 
  // Request 14 bytes:
  // Accel X,Y,Z = 6 bytes
  // Temp = 2 bytes
  // Gyro X,Y,Z = 6 bytes
  int bytesReceived = Wire.requestFrom(MPU_ADDR, 14, true);
 
  if (bytesReceived != 14) {
    Serial.print("I2C read failed. Bytes received: ");
    Serial.println(bytesReceived);
    delay(500);
    return;
  }
 
  // Read raw data
  AcX = (Wire.read() << 8) | Wire.read();
  AcY = (Wire.read() << 8) | Wire.read();
  AcZ = (Wire.read() << 8) | Wire.read();
  Tmp = (Wire.read() << 8) | Wire.read();
  GyX = (Wire.read() << 8) | Wire.read();
  GyY = (Wire.read() << 8) | Wire.read();
  GyZ = (Wire.read() << 8) | Wire.read();
 
  // Apply calibration
  int AcXc = AcX + AcXcal;
  int AcYc = AcY + AcYcal;
  int AcZc = AcZ + AcZcal;
 
  int GyXc = GyX + GyXcal;
  int GyYc = GyY + GyYcal;
  int GyZc = GyZ + GyZcal;
 
  // Temperature conversion
  tempC = ((Tmp + tcal) / 340.0) + 36.53;
  tempF = (tempC * 9.0 / 5.0) + 32.0;
 
  // Calculate pitch and roll
  getAngle(AcXc, AcYc, AcZc);
 
  // Print results
  Serial.println("-----------------------------");
 
  Serial.print("Accelerometer X: ");
  Serial.print(AcXc);
  Serial.print("  Y: ");
  Serial.print(AcYc);
  Serial.print("  Z: ");
  Serial.println(AcZc);
 
  Serial.print("Gyroscope X: ");
  Serial.print(GyXc);
  Serial.print("  Y: ");
  Serial.print(GyYc);
  Serial.print("  Z: ");
  Serial.println(GyZc);
 
  Serial.print("Pitch: ");
  Serial.print(pitch);
  Serial.print(" deg   Roll: ");
  Serial.print(roll);
  Serial.println(" deg");
 
  Serial.print("Temperature: ");
  Serial.print(tempC);
  Serial.print(" C   ");
  Serial.print(tempF);
  Serial.println(" F");
 
  delay(500);
}
 
void getAngle(int Ax, int Ay, int Az) {
  double x = Ax;
  double y = Ay;
  double z = Az;
 
  pitch = atan2(x, sqrt(y * y + z * z)) * 180.0 / PI;
  roll  = atan2(y, sqrt(x * x + z * z)) * 180.0 / PI;
}