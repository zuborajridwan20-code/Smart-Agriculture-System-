# Calibration and Testing

Use this checklist when setting up the Smart Agriculture System for the first time. Sensor readings vary by module, soil type, supply voltage, and installation.

## 1. Soil Moisture Calibration

1. Open the Arduino Serial Monitor and observe the raw `A0` reading.
2. Record the reading with the probe in dry soil.
3. Record the reading again in thoroughly moist soil.
4. Compare these values with the mapping currently used in the sketch:

   ```cpp
   map(soilRaw, 1023, 300, 0, 100)
   ```

5. Adjust the mapping endpoints to match the actual sensor and soil. Confirm the displayed percentage changes in the expected direction.
6. Set `MOISTURE_THRESHOLD` to a value appropriate for the plant and soil.

Do not assume that the default 40% threshold is suitable for every plant or sensor.

## 2. Rain Sensor Check

- Keep the sensor pad dry and observe the rain reading.
- Add a small amount of water to the pad and observe the reading again.
- Confirm whether the current condition `rainRaw < 600` matches the behavior of your module. Adjust the threshold if required.
- Keep the electronic module protected from direct water exposure.

## 3. DHT11 Check

Confirm that temperature and humidity values appear on the LCD and in the JSON output. If readings are missing or invalid, check the data pin, power, ground, and sensor type definition.

## 4. Relay and Pump Test

1. Disconnect the pump's power circuit.
2. Test the relay state with the Arduino sketch.
3. Confirm whether the relay is active-LOW or active-HIGH.
4. Verify that the pump remains off when soil is moist or rain is detected.
5. Only reconnect the pump after the relay and power wiring have been checked.

## 5. ESP-12F Serial Test

- Confirm that the Uno and ESP-12F baud rates match (9600).
- Check the TX/RX connections and the voltage divider on the Uno-to-ESP RX line.
- Confirm that JSON lines appear in the ESP-12F serial output.
- Add a separate network service or dashboard if remote storage or visualization is required; it is not part of the current sketch.

## Troubleshooting

| Symptom | Checks |
|---|---|
| LCD is blank | I2C wiring, address (`0x27`), contrast, and power |
| Moisture percentage looks wrong | Sensor orientation, analog output, calibration endpoints |
| Rain state is reversed | Rain threshold and module output behavior |
| Pump switches in reverse | Relay active-HIGH / active-LOW setting |
| DHT values are invalid | DHT11 wiring, library, pin, and sensor type |
| ESP receives no data | Baud rate, serial pins, common ground, voltage divider |

Always test with the pump disconnected before testing the complete water circuit.
