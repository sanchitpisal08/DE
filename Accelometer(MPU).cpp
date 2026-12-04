
#include <Wire.h>

// MPU6050 I2C address
constexpr uint8_t MPU_ADDR = 0x68;

// Sensor scaling factors
constexpr float ACCEL_SCALE = 9.80665f / 16384.0f;
constexpr float GYRO_SCALE = 1.0f / 131.0f;

// Function to write data to MPU6050 register
void writeReg(uint8_t reg, uint8_t val)
{
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission(true);
}

void setup()
{
    Serial.begin(115200);
    Wire.begin();

    // Wake up MPU6050
    writeReg(0x6B, 0x00);

    // Set accelerometer range to +/- 2g
    writeReg(0x1C, 0x00);

    // Set gyroscope range to +/- 250 degrees/sec
    writeReg(0x1B, 0x00);
}

void loop()
{
    // Read sensor data
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);

    Wire.requestFrom(MPU_ADDR, (uint8_t)14, (uint8_t)true);

    if (Wire.available() == 14)
    {
        // Read accelerometer values
        int16_t ax = (Wire.read() << 8) | Wire.read();
        int16_t ay = (Wire.read() << 8) | Wire.read();
        int16_t az = (Wire.read() << 8) | Wire.read();

        // Skip temperature data
        Wire.read();
        Wire.read();

        // Read gyroscope values
        int16_t gx = (Wire.read() << 8) | Wire.read();
        int16_t gy = (Wire.read() << 8) | Wire.read();
        int16_t gz = (Wire.read() << 8) | Wire.read();

        // Display accelerometer readings
        Serial.print(F("Acc [m/s^2]: "));
        Serial.print(ax * ACCEL_SCALE, 2);
        Serial.print(F(", "));
        Serial.print(ay * ACCEL_SCALE, 2);
        Serial.print(F(", "));
        Serial.print(az * ACCEL_SCALE, 2);

        // Display gyroscope readings
        Serial.print(F(" | Gyro [deg/s]: "));
        Serial.print(gx * GYRO_SCALE, 2);
        Serial.print(F(", "));
        Serial.print(gy * GYRO_SCALE, 2);
        Serial.print(F(", "));
        Serial.println(gz * GYRO_SCALE, 2);
    }

    delay(100);
}
