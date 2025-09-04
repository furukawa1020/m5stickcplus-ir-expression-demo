#include <M5StickCPlus.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <driver/gpio.h> // GPIOを使うためのライブラリ

const uint16_t kIrLedPin = 9;  // 赤外線送信のピン番号
IRsend irsend(kIrLedPin);

// 構造体の定義
struct Feature {
    int type;
    int variation;
};

struct Expression {
    Feature eyes;
    Feature mouth;
    Feature eyebrows;
};

// 関数プロトタイプ宣言
void changeExpression();
void displayExpression(Expression exp);
void animateExpressionChange();
void sendIRSignal();
void drawEyes(int type, int variation);
void drawMouth(int type, int variation);
void drawEyebrows(int type);

Expression currentExpression;

void setup() {
    M5.begin();
    M5.Lcd.setRotation(1);
    M5.Lcd.fillScreen(BLACK);
    M5.Axp.ScreenBreath(12); // 画面の明るさを最大に設定

    // シリアル通信の初期化
    Serial.begin(115200);

    // 赤外線送信の初期化
    irsend.begin();

    Serial.println("Setup complete. Ready to send IR signals.");

    // 初回の表情を設定
    changeExpression();
    displayExpression(currentExpression);
}

void loop() {
    M5.update();

    // ボタンAが押されたとき、表情を変更し赤外線信号を送信
    if (M5.BtnA.wasPressed()) {
        changeExpression();
        animateExpressionChange();
        displayExpression(currentExpression);
        sendIRSignal(); // 赤外線信号を送信
    }
}

void changeExpression() {
    currentExpression.eyes.type = random(3);      // 目のタイプ
    currentExpression.mouth.type = random(3);     // 口のタイプ
    currentExpression.eyebrows.type = random(2);  // 眉のタイプ
}

void displayExpression(Expression exp) {
    M5.Lcd.fillScreen(BLACK);
    drawEyes(exp.eyes.type, exp.eyes.variation);
    drawMouth(exp.mouth.type, exp.mouth.variation);
    drawEyebrows(exp.eyebrows.type);
}

void animateExpressionChange() {
    for (int i = 0; i <= 12; i++) {
        M5.Axp.ScreenBreath(i);
        delay(15);
    }
    for (int i = 12; i >= 0; i--) {
        M5.Axp.ScreenBreath(i);
        delay(15);
    }
    M5.Axp.ScreenBreath(12);
}

void drawEyes(int type, int variation) {
    int leftEyeX = 50;
    int rightEyeX = 120;
    int eyeY = 70;
    uint16_t brightWhite = M5.Lcd.color565(255, 255, 255);

    switch (type) {
        case 0:
            M5.Lcd.fillCircle(leftEyeX, eyeY, 10, brightWhite);
            M5.Lcd.fillCircle(rightEyeX, eyeY, 10, brightWhite);
            break;
        case 1:
            M5.Lcd.fillCircle(leftEyeX, eyeY, 15, brightWhite);
            M5.Lcd.fillCircle(rightEyeX, eyeY, 15, brightWhite);
            break;
        case 2:
            M5.Lcd.fillRect(leftEyeX - 10, eyeY - 2, 20, 4, brightWhite);
            M5.Lcd.fillRect(rightEyeX - 10, eyeY - 2, 20, 4, brightWhite);
            break;
    }
}

void drawMouth(int type, int variation) {
    int mouthX = 85;
    int mouthY = 130;
    uint16_t brightWhite = M5.Lcd.color565(255, 255, 255);

    switch (type) {
        case 0:
            M5.Lcd.fillRect(mouthX - 20, mouthY - 2, 40, 4, brightWhite);
            break;
        case 1:
            M5.Lcd.drawLine(mouthX - 20, mouthY, mouthX, mouthY + 10, brightWhite);
            M5.Lcd.drawLine(mouthX, mouthY + 10, mouthX + 20, mouthY, brightWhite);
            break;
        case 2:
            M5.Lcd.fillCircle(mouthX, mouthY + 5, 12, brightWhite);
            break;
    }
}

void drawEyebrows(int type) {
    int leftBrowX = 45;
    int rightBrowX = 115;
    int browY = 40;
    uint16_t brightWhite = M5.Lcd.color565(255, 255, 255);

    switch (type) {
        case 0:
            M5.Lcd.fillRect(leftBrowX, browY - 2, 30, 4, brightWhite);
            M5.Lcd.fillRect(rightBrowX, browY - 2, 30, 4, brightWhite);
            break;
        case 1:
            M5.Lcd.drawLine(leftBrowX, browY + 5, leftBrowX + 30, browY - 5, brightWhite);
            M5.Lcd.drawLine(rightBrowX, browY - 5, rightBrowX + 30, browY + 5, brightWhite);
            break;
    }
}

void sendIRSignal() {
    uint16_t address = 0x00;
    uint16_t command = 0xA25D;
    irsend.sendNEC(address, command);

    Serial.println("IR signal sent!");  // 赤外線送信時にシリアルモニタに表示
}


