#include <Arduino.h>
#include <SensirionUartSps30.h>

#define SENSOR_SERIAL_INTERFACE Serial1
#ifdef NO_ERROR
#undef NO_ERROR
#endif
#define NO_ERROR 0

SensirionUartSps30 sensor;

static char errorMessage[64];
static int16_t error;

void initSPS(){
  SENSOR_SERIAL_INTERFACE.setFIFOSize(256);
  SENSOR_SERIAL_INTERFACE.begin(115200);
    while (!SENSOR_SERIAL_INTERFACE) {
        delay(100);
    }
  sensor.begin(SENSOR_SERIAL_INTERFACE);

  sensor.stopMeasurement();

  delay(1000);

  error = sensor.startMeasurement(SPS30_OUTPUT_FORMAT_OUTPUT_FORMAT_FLOAT);
  if (error != NO_ERROR) {
        Serial.print("Error trying to execute startMeasurement(): ");
        errorToString(error, errorMessage, sizeof errorMessage);
        Serial.println(errorMessage);
        return;
    }
  delay(1000);
}

void readSPS(float *returnArr){
  float mc2p5 = 0;
  float mc10p0 = 0;
  float temp = 0;

  error = sensor.readMeasurementValuesFloat(temp, mc2p5, temp, mc10p0,
                                            temp, temp, temp, temp,
                                            temp, temp);

  if (error != NO_ERROR) {
        Serial.print("Error trying to execute readMeasurementValuesFloat(): ");
        errorToString(error, errorMessage, sizeof errorMessage);
        Serial.println(errorMessage);
        returnArr[0] = -1;
        returnArr[1] = -1;
        return;
  }

  returnArr[0] = mc2p5;
  returnArr[1] = mc10p0;
}

int calculatePM25_AQI(float pm25) {
    pm25 = floor(pm25*10)/10; // EPA truncates pm25 values to 1 d.p (why dont they just round what is the point???)
    if (pm25 < 0.0) {
        return 0;
    } else if (pm25 <= 9.0) {
        return (int)(((50.0 - 0.0) / (9.0 - 0.0)) * (pm25 - 0.0) + 0.0 + 0.5);
    } else if (pm25 <= 35.4) {
        return (int)(((100.0 - 51.0) / (35.4 - 9.1)) * (pm25 - 9.1) + 51.0 + 0.5);
    } else if (pm25 <= 55.4) {
        return (int)(((150.0 - 101.0) / (55.4 - 35.5)) * (pm25 - 35.5) + 101.0 + 0.5);
    } else if (pm25 <= 125.4) {
        return (int)(((200.0 - 151.0) / (125.4 - 55.5)) * (pm25 - 55.5) + 151.0 + 0.5);
    } else if (pm25 <= 225.4) {
        return (int)(((300.0 - 201.0) / (225.4 - 125.5)) * (pm25 - 125.5) + 201.0 + 0.5);
    } else if (pm25 <= 300.4) {
        return (int)(((400.0 - 301.0) / (300.4 - 225.5)) * (pm25 - 225.5) + 301.0 + 0.5);
    } else if (pm25 <= 500.4) {
        return (int)(((500.0 - 401.0) / (500.4 - 300.5)) * (pm25 - 300.5) + 401.0 + 0.5);
    } else {
        return 500; //US AQI scale doesnt go above 500
    }
}

int calculatePM10_AQI(float pm10) {
    pm10 = floor(pm10); // EPA truncates pm10 values before calculating (again what is the point???)
    if (pm10 < 0.0) {
        return 0;
    } else if (pm10 <= 54.0) {
        return (int)(((50.0 - 0.0) / (54.0 - 0.0)) * (pm10 - 0.0) + 0.0 + 0.5);
    } else if (pm10 <= 154.0) {
        return (int)(((100.0 - 51.0) / (154.0 - 55.0)) * (pm10 - 55.0) + 51.0 + 0.5);
    } else if (pm10 <= 254.0) {
        return (int)(((150.0 - 101.0) / (254.0 - 155.0)) * (pm10 - 155.0) + 101.0 + 0.5);
    } else if (pm10 <= 354.0) {
        return (int)(((200.0 - 151.0) / (354.0 - 255.0)) * (pm10 - 255.0) + 151.0 + 0.5);
    } else if (pm10 <= 424.0) {
        return (int)(((300.0 - 201.0) / (424.0 - 355.0)) * (pm10 - 355.0) + 201.0 + 0.5);
    } else if (pm10 <= 504.0) {
        return (int)(((400.0 - 301.0) / (504.0 - 425.0)) * (pm10 - 425.0) + 301.0 + 0.5);
    } else if (pm10 <= 604.0) {
        return (int)(((500.0 - 401.0) / (604.0 - 505.0)) * (pm10 - 505.0) + 401.0 + 0.5);
    } else {
        return 500; //US AQI scale doesnt go above 500
    }
}

void getAirQualityData(float *returnArr){
  float ParticulateMatterArr[2];
  readSPS(ParticulateMatterArr);

  int AQIpm25 = calculatePM25_AQI(ParticulateMatterArr[0]);
  int AQIpm10 = calculatePM10_AQI(ParticulateMatterArr[1]);

  returnArr[0] = ParticulateMatterArr[0];
  returnArr[1] = ParticulateMatterArr[1];

  if(AQIpm10>=AQIpm25){
    returnArr[2] = AQIpm10;
  }else{
    returnArr[2] = AQIpm25;
  }
}

