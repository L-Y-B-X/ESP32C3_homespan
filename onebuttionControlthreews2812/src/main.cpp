#include "HomeSpan.h"

#define NEOPIXEL_PIN  3   // <<< 改成你接 WS2812B DIN 的 GPIO
#define N_PIXELS      3   // 你有 3 颗

struct NeoPixel_RGB : Service::LightBulb {
 
  Characteristic::On power{0,true};
  Characteristic::Hue H{0,true};
  Characteristic::Saturation S{0,true};
  Characteristic::Brightness V{100,true};

  Pixel *pixel;
  int nPixels;

  NeoPixel_RGB(uint8_t pin, int nPixels) : Service::LightBulb() {
    V.setRange(1, 100, 1);
    pixel = new Pixel(pin, PixelType::GRB);   // WS2812B 通常是 GRB
    this->nPixels = nPixels;

    update(); // 用初始值刷新一次
  }

  boolean update() override {

    int p = power.getNewVal();          // 0/1

    float h = H.getNewVal<float>();     // 0..360
    float s = S.getNewVal<float>();     // 0..100
    float v = V.getNewVal<float>();     // 0..100

    Pixel::Color color;
    pixel->set(color.HSV(h*p, s*p, v*p), nPixels);  // 让 3 颗都同色同亮度

    return true;
  }
};

void setup() {
  Serial.begin(115200);

  // ① 告诉 HomeSpan：控制按钮在哪
  homeSpan.setControlPin(9);   // GPIO9 = 按钮

  // ② 告诉 HomeSpan：状态灯在哪
  homeSpan.setStatusPin(2);    // GPIO3 = 状态 LED

  // ③ 再启动 HomeSpan（顺序不能错）
  homeSpan.begin(Category::Lighting, "WS2812B x3");

  // ④ Bridge
  SPAN_ACCESSORY();

  // ⑤ 你的 WS2812 灯
  SPAN_ACCESSORY("NeoPixel 3");
    new NeoPixel_RGB(NEOPIXEL_PIN, N_PIXELS);
}
void loop() {
  homeSpan.poll();
}
