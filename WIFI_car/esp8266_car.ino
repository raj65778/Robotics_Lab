/******************* WiFi Robot Remote Control Mode - L298N 2A ********************/
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoOTA.h>

// connections for drive Motor FR & BR
int enA = D1;
int in1 = D2;
int in2 = D3;
// connections for drive Motor FL & BL
int in3 = D4;
int in4 = D5;
int enB = D6;
const int buzPin = D7; // Buzzer pin (active buzzer)
const int ledPin = D8; // LED pin (super bright LED)
const int wifiLedPin = D0; // LED indicator for WiFi connection

String command;
int SPEED = 1023;
int speed_Coeff = 3;
ESP8266WebServer server(80);
unsigned long previousMillis = 0;
String sta_ssid = "";
String sta_password = "";

void setup() {
    Serial.begin(115200);
    Serial.println("*WiFi Robot Remote Control Mode - L298N 2A*");
    Serial.println("------------------------------------------------");

    pinMode(buzPin, OUTPUT);
    pinMode(ledPin, OUTPUT);
    pinMode(wifiLedPin, OUTPUT);
    digitalWrite(buzPin, LOW);
    digitalWrite(ledPin, LOW);
    digitalWrite(wifiLedPin, HIGH);

    pinMode(enA, OUTPUT);
    pinMode(in1, OUTPUT);
    pinMode(in2, OUTPUT);
    pinMode(in3, OUTPUT);
    pinMode(in4, OUTPUT);
    pinMode(enB, OUTPUT);

    analogWrite(enA, SPEED);
    analogWrite(enB, SPEED);

    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);

    String chip_id = String(ESP.getChipId(), HEX);
    chip_id = "wificar-" + chip_id.substring(chip_id.length() - 4);
    String hostname(chip_id);
    
    Serial.println("Hostname: " + hostname);
    WiFi.mode(WIFI_STA);
    WiFi.begin(sta_ssid.c_str(), sta_password.c_str());
    Serial.print("Connecting to: ");
    Serial.println(sta_ssid);

    unsigned long currentMillis = millis();
    previousMillis = currentMillis;
    while (WiFi.status() != WL_CONNECTED && currentMillis - previousMillis <= 10000) {
        delay(500);
        Serial.print(".");
        currentMillis = millis();
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n*WiFi-STA-Mode*");
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
        digitalWrite(wifiLedPin, LOW);
    } else {
        WiFi.mode(WIFI_AP);
        WiFi.softAP(hostname.c_str());
        IPAddress myIP = WiFi.softAPIP();
        Serial.println("\n*WiFi-AP-Mode*");
        Serial.print("AP IP address: ");
        Serial.println(myIP);
        digitalWrite(wifiLedPin, HIGH);
    }

    server.on("/", HTTP_handleRoot);
    server.onNotFound(HTTP_handleRoot);
    server.begin();
    ArduinoOTA.begin();
}

void loop() {
    ArduinoOTA.handle();
    server.handleClient();
    
    command = server.arg("State");
    if (command == "F") Forward();
    else if (command == "B") Backward();
    else if (command == "R") TurnRight();
    else if (command == "L") TurnLeft();
    else if (command == "G") ForwardLeft();
    else if (command == "H") BackwardLeft();
    else if (command == "I") ForwardRight();
    else if (command == "J") BackwardRight();
    else if (command == "S") Stop();
    else if (command == "V") BeepHorn();
    else if (command == "W") TurnLightOn();
    else if (command == "w") TurnLightOff();
    else if (command >= "0" && command <= "9") SPEED = 330 + (command.toInt() * 70);
}

void HTTP_handleRoot() {
    server.send(200, "text/html", "");
    if (server.hasArg("State")) {
        Serial.println(server.arg("State"));
    }
}

void Forward() {
    analogWrite(enA, SPEED);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enB, SPEED);
}

void Backward() {
    analogWrite(enA, SPEED);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    analogWrite(enB, SPEED);
}

void TurnRight() {
    analogWrite(enA, SPEED);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enB, SPEED);
}

void TurnLeft() {
    analogWrite(enA, SPEED);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    analogWrite(enB, SPEED);
}

void Stop() {
    analogWrite(enA, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
    analogWrite(enB, 0);
}

void BeepHorn() {
    digitalWrite(buzPin, HIGH);
    delay(150);
    digitalWrite(buzPin, LOW);
    delay(80);
}

void TurnLightOn() {
    digitalWrite(ledPin, HIGH);
}

void TurnLightOff() {
    digitalWrite(ledPin, LOW);
}
