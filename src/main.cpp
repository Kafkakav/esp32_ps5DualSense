#include <Arduino.h>
#include <ps5Controller.h>
#include <advled_beacon.h>
#include <Preferences.h>
#include <Ticker.h>
/**
 * board ESP23 DEVKIT V1, WROOM 30pins  
 * 1.BT Paring Mode: 
 *    PS5C push and hold share button and PS button  
 * 2.Connection mode
 *    If LED gets blinking slowly, push PS button to enter connection mode
 * 3.Reset BT connection configuratoin, e.g.  PS5c MAC address   
 *   
 */
#define PS5C_BT_SCAN_MAC 1
#define PS5C_USE_ADVLED_BEACON 1
#define ESP32_GPIO_LED 2
#define ESP32_GPIO_BUTTON_BOOT 0

Ticker g_led_blinker;
#ifdef PS5C_USE_ADVLED_BEACON
AdvLEDBeacon g_advled_boot(ESP32_GPIO_LED, 200, 200);
#else
static unsigned long g_led_interval_ms = 200; //ms
static bool g_led_state = false;
#endif

static Preferences preferences;
static char PS5C_BT_MAC_DEFAULT[20]={0}; // your PS5C mac "d0:01:02:03:04:05"
static bool g_do_connecting = false;
static bool g_do_checking_loop = false;

unsigned long buttonPressTime = 0;
bool buttonPressed = false;
bool buttonDefaultReset = false;
void multiLevelLongPress();

#ifdef PS5C_BT_SCAN_MAC
extern bool bt_api_stop();
extern void bt_api_setup(void (*cb_onEventMac)(const char *peer_mac));
void conf_saveData();
void conf_loadData();

void led_blink_update() {
#ifdef PS5C_USE_ADVLED_BEACON  
  g_advled_boot.update();
#else
  g_led_state = !g_led_state;
  digitalWrite(ESP32_GPIO_LED, g
#endif
}

void led_change_interval(unsigned long newOnInterval, unsigned long newOffInterval) {
  #ifdef PS5C_USE_ADVLED_BEACON
  g_advled_boot.setTiming(newOnInterval, newOffInterval);
  #else
  g_led_blinker.detach();  // 移除舊的定時器
  g_led_interval_ms = newOnInterval;
  g_led_blinker.attach_ms(g_led_interval_ms, led_blink_update);  // 設置新的定時器
  #endif
}

static void cb_onReportMac(const char *peer_mac) {
  Serial.print("report_scan_result: ");
  Serial.println(peer_mac);
  if(peer_mac && peer_mac[0] != 0) {
    snprintf(PS5C_BT_MAC_DEFAULT, sizeof(PS5C_BT_MAC_DEFAULT), "%s", peer_mac);
    Serial.print("PS5C MAC:" );
    Serial.println(PS5C_BT_MAC_DEFAULT);
    conf_saveData();
    led_change_interval(500, 1000); // LED_GOT_MAC
    g_do_connecting = true;
  }
}
#endif

static void cb_onEvent(void) {
  int8_t stick_offset;
  //Serial.println("cb_onEvent");
  if ( ps5.isConnected() != true )
    return;

  if (ps5.Right()) Serial.println("bRT");
  if (ps5.Down()) Serial.println("bDN");
  if (ps5.Up()) Serial.println("bUP");
  if (ps5.Left()) Serial.println("bLT");

  if (ps5.Square()) Serial.println("bSQR");
  if (ps5.Cross()) Serial.println("bCRO");
  if (ps5.Circle()) Serial.println("bCIR");
  if (ps5.Triangle()) Serial.println("bTRI");

  if (ps5.UpRight()) Serial.println("UPRT");
  if (ps5.DownRight()) Serial.println("DNRT");
  if (ps5.UpLeft()) Serial.println("UPLT");
  if (ps5.DownLeft()) Serial.println("DNLT");

  if (ps5.L1()) Serial.println("L1");
  if (ps5.R1()) Serial.println("R1");

  if (ps5.Share()) Serial.println("bShare");
  if (ps5.Options()) Serial.println("bOptions");
  if (ps5.L3()) Serial.println("L3");
  if (ps5.R3()) Serial.println("R3");

  if (ps5.PSButton()) Serial.println("bPS");
  if (ps5.Touchpad()) Serial.println("bTouchPad");

  if (ps5.L2() && ps5.L2Value() >= 10) {
    Serial.printf("L2:%d\n", ps5.L2Value());
  }
  if ( ps5.R2() && ps5.R2Value() >= 10) {
    Serial.printf("R2:%d\n", ps5.R2Value());
  }

  stick_offset = abs(ps5.LStickX());
  if (stick_offset >= 15) {
    Serial.printf("LSx:%d\n", ps5.LStickX());
  }
  stick_offset = abs(ps5.LStickY());
  if (stick_offset >= 15) {
    Serial.printf("LSy:%d\n", ps5.LStickY());
  }
  stick_offset = abs(ps5.RStickX());
  if (stick_offset >= 15) {
    Serial.printf("RSx:%d\n", ps5.RStickX());
  }
  stick_offset = abs(ps5.RStickY());
  if (stick_offset >= 15) {
    Serial.printf("RSy:%d\n", ps5.RStickY());
  }

#if 0
  if (ps5.Charging()) Serial.println("The controller is charging"); //doesn't work
  if (ps5.Audio()) Serial.println("The controller has headphones attached"); //doesn't work
  if (ps5.Mic()) Serial.println("The controller has a mic attached"); //doesn't work
  Serial.printf("Battery Level : %d\n", ps5.Battery()); //doesn't work
  Serial.println();
#endif

}

static void cb_onConnect(void) {
  Serial.println("PS5C_Connected");
  led_change_interval(200, 1900);
}
static void cb_onDisconnect(void) {
  Serial.println("PS5C_Disconnected");
  led_change_interval(500, 1000); // LED_GOT_MAC
}

static void bt_ps5_contorller(const char *ps5c_macaddr) {
  if(!ps5c_macaddr || ps5c_macaddr[0] == 0) {
    Serial.println("bt_ps5_contorller: invalid ps5c_macaddr");
    return;
  }
  ps5.begin(ps5c_macaddr); //MAC address of your controller
  ps5.attach(cb_onEvent);
  ps5.attachOnConnect(cb_onConnect);
  ps5.attachOnDisconnect(cb_onDisconnect);
  Serial.println("PS5C BT Connecting...");
}

void setup() {
  Serial.begin(115200);
  conf_loadData();
  
  // Set led pin mode
  pinMode(ESP32_GPIO_LED,OUTPUT);
#ifdef PS5C_USE_ADVLED_BEACON
  g_led_blinker.attach_ms(10, led_blink_update);
#else
  g_led_blinker.attach_ms(g_led_interval_ms, led_blink_update);
#endif
  // set button input pin
  pinMode(ESP32_GPIO_BUTTON_BOOT, INPUT_PULLUP);

#ifdef PS5C_BT_SCAN_MAC
  if(g_do_connecting == false)
    bt_api_setup(cb_onReportMac);
#else
   bt_ps5_contorller(PS5C_BT_MAC_DEFAULT);
   g_do_checking_loop = true;
#endif
}

void loop() {

#ifdef PS5C_BT_SCAN_MAC
  if(g_do_connecting == true) {
    g_do_connecting = false;
    delay(50);
    bt_ps5_contorller(PS5C_BT_MAC_DEFAULT);
  }
#endif
  
  if( g_do_checking_loop == true ) {
    if( !ps5.isConnected() );
      delay(200);
  }
  multiLevelLongPress();

  delay(50);
}

void conf_saveData() {
  preferences.begin("bt-config", false);
  preferences.putString("ps5c_mac", PS5C_BT_MAC_DEFAULT);
  preferences.end();
  Serial.println("ps5c_mac saved");
}

void conf_loadData() {
  preferences.begin("bt-config", true);
  String mac = preferences.getString("ps5c_mac", "");
  if (mac != "") {
    strncpy(PS5C_BT_MAC_DEFAULT, mac.c_str(), sizeof(PS5C_BT_MAC_DEFAULT)-1);
    PS5C_BT_MAC_DEFAULT[sizeof(PS5C_BT_MAC_DEFAULT)-1] = '\0';
    led_change_interval(500, 1000); // LED_GOT_MAC
    g_do_connecting = true;
  }
  preferences.end();
  Serial.print("ps5c_mac loaded: ");
  Serial.println(PS5C_BT_MAC_DEFAULT);
}

void conf_resetData() {
  preferences.begin("bt-config", false);
  preferences.putString("ps5c_mac", "");
  preferences.end();
  Serial.println("ps5c_mac reset");
}

void multiLevelLongPress() {
  if (digitalRead(ESP32_GPIO_BUTTON_BOOT) == LOW) { //key down
    unsigned long buttonCurrTime = millis();
    if (!buttonPressed) {
      buttonPressed = true;
      buttonPressTime = millis() + 7000;
      Serial.println("buttonDOWN!!");
    }
  
    if(buttonCurrTime >= buttonPressTime) {
      led_change_interval(100, 80);
      buttonDefaultReset = true;
      buttonPressTime = millis() + 7000;
    }
  }
  else { // key up
    if(buttonPressed) {
       Serial.println("buttonUP!!");
       buttonPressed = false;
    }
     
    if(buttonDefaultReset == true) {
      Serial.println("buttonRESET!!");
      buttonDefaultReset = false;
      conf_resetData();
      delay(500);
      ESP.restart();
    }
  }  
}

