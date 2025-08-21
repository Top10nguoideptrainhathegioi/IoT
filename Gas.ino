#include <dummy.h>

#define BLYNK_TEMPLATE_ID "TMPL6K2HmiHsU"
#define BLYNK_TEMPLATE_NAME "Gas detector"
#define BLYNK_AUTH_TOKEN "XYvSmEB2plNJMupCpZZMtm9zZUtFUDzR"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// ===== WIFI =====
char ssid[] = " ";  
char pass[] = " ";

// ===== CẢM BIẾN VÀ BÁO ĐỘNG =====
#define MQ2_AO_PIN 32   // Chân analog MQ-2
#define BUZZER_PIN 27   // Chân còi báo động

int gas_threshold = 1000;    // Ngưỡng phát hiện khí
bool sensorActive = true;    // Cảm biến mặc định bật
bool alertSent = false;      // Kiểm soát trạng thái còi

// ===== XỬ LÝ TÍN HIỆU TỪ BLYNK (BẬT/TẮT CẢM BIẾN) =====
BLYNK_WRITE(V0) {
    sensorActive = param.asInt(); // 0 = Tắt, 1 = Bật
    if (sensorActive) {
        Serial.println("✅ Gas sensor is ACTIVE!");
    } else {
        Serial.println("❌ Gas sensor is DEACTIVATED!");
        digitalWrite(BUZZER_PIN, LOW); // Tắt còi
        alertSent = false;             // Đặt lại cảnh báo
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(MQ2_AO_PIN, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);

    WiFi.mode(WIFI_STA);
    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass); // Kết nối Blynk
}

// ===== ĐỌC DỮ LIỆU CẢM BIẾN & ĐIỀU KHIỂN CÒI =====
void sendDataToBlynk() {
    if (!sensorActive) return;

    int gas_level = analogRead(MQ2_AO_PIN);
    Serial.print("Gas Level: ");
    Serial.println(gas_level);

    Blynk.virtualWrite(V1, gas_level); // Gửi dữ liệu lên Blynk

    if (gas_level > gas_threshold) {
        Serial.println("🚨 Warning: Gas leak detected!");
        digitalWrite(BUZZER_PIN, HIGH);  // Bật còi
        alertSent = true;
    } else {
        digitalWrite(BUZZER_PIN, LOW);   // Tắt còi khi an toàn
        alertSent = false;
    }
}

void loop() {
    Blynk.run();
    static unsigned long lastMillis = 0;

    if (millis() - lastMillis > 1000) {  // Đọc mỗi giây
        lastMillis = millis();
        sendDataToBlynk();
    }
}