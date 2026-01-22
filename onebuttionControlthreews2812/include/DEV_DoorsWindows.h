////////////////////////////////////
//   DEVICE-SPECIFIC LED SERVICES //
////////////////////////////////////

#define GARAGE_LED_PIN 2
#define SHADE_LED_PIN 4

struct DEV_GarageDoor : Service::GarageDoorOpener {

  Characteristic::CurrentDoorState *current;
  Characteristic::TargetDoorState *target;
  SpanCharacteristic *obstruction;

  DEV_GarageDoor() : Service::GarageDoorOpener() {

    current = new Characteristic::CurrentDoorState(Characteristic::CurrentDoorState::CLOSED);
    target = new Characteristic::TargetDoorState(target->CLOSED);
    obstruction = new Characteristic::ObstructionDetected(Characteristic::ObstructionDetected::NOT_DETECTED);

    pinMode(GARAGE_LED_PIN, OUTPUT);
    digitalWrite(GARAGE_LED_PIN, LOW);  // 初始状态：关灯

    Serial.print("Configuring Garage Door Opener\n");
  }

  boolean update() {
    if (target->getNewVal() == target->OPEN) {
      LOG1("Opening Garage Door\n");
      current->setVal(current->OPENING);
      obstruction->setVal(false);
      digitalWrite(GARAGE_LED_PIN, HIGH);  // 打开 -> LED 亮
    } else {
      LOG1("Closing Garage Door\n");
      current->setVal(current->CLOSING);
      obstruction->setVal(false);
      digitalWrite(GARAGE_LED_PIN, LOW);   // 关闭 -> LED 灭
    }

    return true;
  }

  void loop() {
    if (current->getVal() == target->getVal())
      return;

    if (current->getVal() == current->CLOSING && random(100000) == 0) {
      current->setVal(current->STOPPED);
      obstruction->setVal(true);
      LOG1("Garage Door Obstruction Detected!\n");

      // 阻挡：LED 快闪三下
      for (int i = 0; i < 3; i++) {
        digitalWrite(GARAGE_LED_PIN, HIGH);
        delay(150);
        digitalWrite(GARAGE_LED_PIN, LOW);
        delay(150);
      }

      return;
    }

    if (current->getVal() == current->STOPPED)
      return;

    if (target->timeVal() > 5000) {
      current->setVal(target->getVal());

      // 更新 LED 状态为目标状态
      if (current->getVal() == current->OPEN)
        digitalWrite(GARAGE_LED_PIN, HIGH);
      else
        digitalWrite(GARAGE_LED_PIN, LOW);
    }
  }
};

////////////////////////////////////

struct DEV_WindowShade : Service::WindowCovering {

  SpanCharacteristic *current;
  SpanCharacteristic *target;

  DEV_WindowShade() : Service::WindowCovering() {

    current = new Characteristic::CurrentPosition(0);
    target = new Characteristic::TargetPosition(0);
    target->setRange(0, 100, 10);

    pinMode(SHADE_LED_PIN, OUTPUT);
    digitalWrite(SHADE_LED_PIN, LOW);  // 初始状态：关灯

    Serial.print("Configuring Motorized Window Shade\n");
  }

  boolean update() {
    if (target->getNewVal() > current->getVal()) {
      LOG1("Raising Shade\n");
      digitalWrite(SHADE_LED_PIN, HIGH);  // 提升 -> LED 亮
    } else if (target->getNewVal() < current->getVal()) {
      LOG1("Lowering Shade\n");
      digitalWrite(SHADE_LED_PIN, LOW);   // 降下 -> LED 灭
    }

    return true;
  }

  void loop() {
    if (current->getVal() != target->getVal() && target->timeVal() > 5000) {
      current->setVal(target->getVal());

      // 动作完成后再次确认 LED 状态
      if (current->getVal() > 0)
        digitalWrite(SHADE_LED_PIN, HIGH);
      else
        digitalWrite(SHADE_LED_PIN, LOW);
    }
  }
};
