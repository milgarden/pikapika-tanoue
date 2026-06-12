// ピン定義 (megaTinyCore等のマクロを使用してズレを防止)

const int pinSW1A = PIN_PA2; // 変更: 回路図のPA2に合わせて修正
const int pinD1   = PIN_PA1; // 回路図のPA1と一致
const int pinD2   = PIN_PA7; // 変更: 回路図のPA7に合わせて修正

int count = 0;           // カウント用変数
bool lastSwState = HIGH; // スイッチの前の状態を記憶


void setup() {
  // LEDピンを出力に設定し、初期状態をHIGH(消灯)にする
  pinMode(pinD1, OUTPUT);
  pinMode(pinD2, OUTPUT);
  digitalWrite(pinD1, LOW);
  digitalWrite(pinD2, LOW);

  // スイッチピンを内部プルアップ付き入力に設定
  pinMode(pinSW1A, INPUT_PULLUP);

      for (int val = 0; val <= 49; val++) { 
        digitalWrite(pinD2, HIGH); // 点灯
        delay(10);                // 0.1秒 (100ミリ秒) 待機
        digitalWrite(pinD2, LOW);  // 消灯
        delay(100);                // 0.1秒 (100ミリ秒) 待機
        digitalWrite(pinD1, HIGH); // 点灯
        delay(10);                // 0.1秒 (100ミリ秒) 待機
        digitalWrite(pinD1, LOW);  // 消灯
        delay(100);                // 0.1秒 (100ミリ秒) 待機
      }
}

void loop() {

  // スイッチの現在の状態を読み取る
  bool currentSwState = digitalRead(pinSW1A);

  // スイッチが押された瞬間 (HIGH から LOW へ変化した時) を検出
    if (lastSwState == HIGH && currentSwState == LOW) {
    
    // チャタリング対策: 少し待ってから本当に押されているか再確認
    delay(20); 
//    if (digitalRead(pinSW1A) == LOW) {
      count++; // カウントを1増やす
      
  

      if (count <= 3) {
        // カウントが3以下の時: D2 (PA7) を光らせる
        analogWrite(pinD2, 255);
        delay(100);
        analogWrite(pinD2, 0);
        delay(100);
        analogWrite(pinD2, 255);
//    【0.3秒でゆっくり消灯】（←追加した処理です！）
        for (int val = 255; val >= 0; val--) { 
          analogWrite(pinD2, val);
          delayMicroseconds(1300); 
        }
        digitalWrite(pinD2, LOW); // 完全に消灯を保証する

      } else if(count <= 10){
        analogWrite(pinD1, 255);
        delay(100);
        analogWrite(pinD1, 0);
        delay(100);
        analogWrite(pinD1, 255);
//    【0.3秒でゆっくり消灯】（←追加した処理です！）
        for (int val = 255; val >= 0; val--) { 
          analogWrite(pinD1, val);
          delayMicroseconds(1300); 
        }
        digitalWrite(pinD1, LOW); // 完全に消灯を保証する

      
      } else {
        analogWrite(pinD1, 255);
//    【0.3秒でゆっくり消灯】（←追加した処理です！）
        for (int val = 255; val >= 0; val--) { 
          analogWrite(pinD1, val);
          delayMicroseconds(100); 
        }
        digitalWrite(pinD1, LOW); // 完全に消灯を保証する
        delay(100);
        for (int val = 255; val >= 0; val--) { 
          analogWrite(pinD2, val);
          delayMicroseconds(100); 
        }
        digitalWrite(pinD2, LOW); // 完全に消灯を保証する
        delay(100);

      }
    }
//  }

  // 現在の状態を保存して、次回のループで比較できるようにする
  lastSwState = currentSwState;
}
