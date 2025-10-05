#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "secrets.h" // <--- این خط فایل اطلاعات حساس را اضافه می‌کند

WiFiClient espClient;
PubSubClient client(espClient);

// تابعی برای اتصال مجدد به MQTT
void reconnect() {
  while (!client.connected()) {
    Serial.print("try to connect MQTT ... ");
    if (client.connect("ESP32_Client", MQTT_USER, MQTT_PASSWORD)) {
      Serial.println("connected ✅");
      // بعد از اتصال می‌توانید subscribe کنید
      client.subscribe("test/topic");
    } else {
      Serial.print("code not work!");
      Serial.print(client.state());
      Serial.println("  retry after 5 second..");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  // اتصال به وای فای
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("try to connect WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi ✅ connected");

  client.setServer(MQTT_SERVER, MQTT_PORT);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // ارسال پیام هر 10 ثانیه
  static unsigned long lastMsg = 0;
  unsigned long now = millis();
  if (now - lastMsg > 10000) {
    lastMsg = now;
    String msg = "Hello from Arduino ESP32!";
    client.publish("test/topic", msg.c_str());
    Serial.println("message send sucsessfully " + msg);
  }
}