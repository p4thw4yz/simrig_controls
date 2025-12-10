const String deviceName = "simrig_wheel_controls_additional";

const int dialPins[]   = {A0, A1};        // stable analog pins
const int buttonPins[] = {2, 3, 4, 5, 6, 7};

const int numDials   = sizeof(dialPins)/sizeof(dialPins[0]);
const int numButtons = sizeof(buttonPins)/sizeof(buttonPins[0]);

int lastDialValues[numDials];
int lastButtonStates[numButtons];

const int noiseThreshold    = 1;   // minimum change to register
const int floatingThreshold = 2;   // below this, consider pin unconnected

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < numButtons; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP); // buttons active LOW
    lastButtonStates[i] = digitalRead(buttonPins[i]);
  }

  for (int i = 0; i < numDials; i++) {
    lastDialValues[i] = -1; // force first read to print if connected
  }
}

void loop() {
  String output = deviceName + ";";

  // --- Read dials ---
  for (int i = 0; i < numDials; i++) {
    int raw = analogRead(dialPins[i]);

    // ignore floating pins
    if (raw < floatingThreshold) continue;

    int dialValue = map(raw, 0, 1023, 100, 0); // 0-100 range

    // print only if significant change
    if (lastDialValues[i] == -1 || abs(dialValue - lastDialValues[i]) > noiseThreshold) {
      output += "A" + String(i) + ":" + String(dialValue) + ";";
      lastDialValues[i] = dialValue;
    }
  }

  // --- Read buttons ---
  for (int i = 0; i < numButtons; i++) {
    int state = !digitalRead(buttonPins[i]); // active LOW
    if (state != lastButtonStates[i]) {
      output += "B" + String(i) + ":" + String(state) + ";";
      lastButtonStates[i] = state;
    }
  }

  // Only print if something changed
  if (output.length() > deviceName.length() + 1) {
    Serial.println(output);
  }

  delay(20);
}
