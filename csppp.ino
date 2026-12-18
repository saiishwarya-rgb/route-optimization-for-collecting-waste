#define BLYNK_TEMPLATE_ID   "TMPL3r-9h6Y5u"      // from your Blynk template
#define BLYNK_TEMPLATE_NAME "New Template"        // exactly as in Blynk
#define BLYNK_AUTH_TOKEN    "gwANYFNQk5Baa-AFpeaEi3sMBmPuvOr3" // from the device's info page
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <TinyGPSPlus.h>



char ssid[] = "moto g45 5G_3742";
char pass[] = "vensussar1";









#define TRIG 5
#define ECHO 18

#define EMPTY_DISTANCE 30.0
#define FULL_DISTANCE 3.0

TinyGPSPlus gps;
HardwareSerial GPSSerial(2);
BlynkTimer timer;

bool alertSent = false;

void readGPS() {
  while (GPSSerial.available()) {
    gps.encode(GPSSerial.read());
  }
}

void sendBinData() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0) {
    Serial.println("Ultrasonic sensor reading failed");
    return;
  }

  float distance = duration * 0.0343 / 2.0;

  int fill = (int)((EMPTY_DISTANCE - distance) * 100.0 /
                   (EMPTY_DISTANCE - FULL_DISTANCE));

  fill = constrain(fill, 0, 100);

  Blynk.virtualWrite(V0, fill);

  Serial.print("Fill Level: ");
  Serial.print(fill);
  Serial.println("%");

  // Send GPS coordinates when a valid GPS fix is available.
  if (gps.location.isValid() && gps.location.age() < 10000) {
    double latitude = gps.location.lat();
    double longitude = gps.location.lng();

    Blynk.virtualWrite(V1, latitude);
    Blynk.virtualWrite(V2, longitude);

    Serial.print("Latitude: ");
    Serial.println(latitude, 6);

    Serial.print("Longitude: ");
    Serial.println(longitude, 6);
  } else {
    Serial.println("Waiting for GPS fix...");
  }

  // Send one alert when the bin crosses the 80% threshold.
  if (fill >= 80 && !alertSent) {
  Blynk.logEvent("bin_alert", "Alert! Dustbin has reached 80%. Collection required. Location: https://www.google.com/maps/search/?api=1&query=Namburu%2CGuntur%2CAndhra+Pradesh");
  Serial.println("Blynk notification event submitted");
  alertSent = true;
}

if (fill < 80) {
  alertSent = false;
}

  if (fill < 80) {
    alertSent = false;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  GPSSerial.begin(9600, SERIAL_8N1, 16, 17);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Blynk connected");

  timer.setInterval(1000L, sendBinData);
}

void loop() {
  Blynk.run();
  timer.run();
  readGPS();
}
