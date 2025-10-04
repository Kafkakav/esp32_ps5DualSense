## 利用ESP32 + PS5 無線控制器(DualSense) 打造自走車無線遙控器模組

### 程式參考來源:
1. ps5-esp32
https://github.com/rodneybakiskan/ps5-esp32

2. ESP32-BT-exp
https://github.com/esp32beans/ESP32-BT-exp

### 硬體
ESP32-WROOM-32, 30 pins and 2 red LEDs

### 程式說明
1. 開機後紅燈快閃,表示未曾有連線紀錄. 此時要同按手把上的Share鍵 + PS鍵, 進入配對模式
2. 紅燈慢閃時, 可以按手把上的PS鍵進行連線
3. 連線成功後, 手把藍燈會恆亮
4. 開機後長按(>8秒)Boot鍵, 可以清除配對紀錄 

### 如何使用
手把輸入內容會由serial port (boudrate 115200)輸出, 內容如下 
#### 十字鍵:
```
右鍵: Serial.println("bRT");
下鍵: Serial.println("bDN");
上鍵: Serial.println("bUP");
左鍵: Serial.println("bLT");
上右鍵: Serial.println("UPRT");
下右鍵: Serial.println("DNRT");
上左鍵: Serial.println("UPLT");
下左鍵: Serial.println("DNLT");
```

#### 按鈕:
```
方形鍵:   Serial.println("bSQR");
圓形鍵:   Serial.println("bCIR");
三角形鍵: Serial.println("bTRI");
X叉鍵:   Serial.println("bCRO");
L1鍵: Serial.println("L1");
R1鍵: Serial.println("R1");
L2鍵: Serial.println("L2:100"); // intensly
R2鍵: Serial.println("R2:100"); // intensly
L3鍵: Serial.println("L3");
R3鍵: Serial.println("R3");
```

#### 類比搖桿:
```
左搖桿X軸: Serial.printf("LSx:%d\n", ps5.LStickX());
左搖桿Y軸: Serial.printf("LSy:%d\n", ps5.LStickY());
右搖桿X軸: Serial.printf("RSx:%d\n", ps5.RStickX());
右搖桿Y軸: Serial.printf("RSy:%d\n", ps5.RStickY())
```

