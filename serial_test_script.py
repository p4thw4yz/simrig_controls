import serial
import time
import logging

logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)s] %(message)s')

PORT = '/dev/cu.usbserial-10'
BAUD = 9600  # match Arduino sketch

ser = serial.Serial(PORT, BAUD, timeout=0.5)
ser.dtr = False  # prevent auto-reset
time.sleep(1)
ser.reset_input_buffer()

# Track last states
button_states = {}
dial_values = {}

logging.info("Reading Arduino inputs...")

while True:
    try:
        line = ser.readline().decode(errors='ignore').strip()
        if not line:
            continue

        # Example line: steering_wheel_controls_additional;A0:37;B0:1;
        parts = line.split(';')
        device_name = parts[0]
        updates = parts[1:]

        for u in updates:
            if not u:
                continue
            k, v = u.split(':')
            v = int(v)

            # Buttons (B)
            if k.startswith('B'):
                last = button_states.get(k)
                if last != v:
                    action = "pressed" if v else "released"
                    logging.info(f"[{device_name}] {k} {action}")
                    button_states[k] = v

            # Dials (A)
            elif k.startswith('A'):
                last = dial_values.get(k)
                if last != v:
                    logging.info(f"[{device_name}] {k} = {v}")
                    dial_values[k] = v

    except Exception as e:
        logging.error(f"Error reading serial: {e}")
