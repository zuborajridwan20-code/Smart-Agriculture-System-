# Wiring Guide

Make all connections with the power supplies switched off. Use the wiring diagrams in the repository as visual references.

## Arduino Uno Connections

| Module | Connection |
|---|---|
| I2C LCD | VCC → 5V, GND → GND, SDA → A4, SCL → A5 |
| DHT11 | VCC → 5V, GND → GND, DATA → D2 |
| Soil moisture sensor | AO → A0 |
| FC-37 rain sensor | AO → A1 |
| 5V relay module | IN → D7 |
| ESP-12F serial return | ESP TX → Uno D11 |
| ESP-12F serial input | Uno D10 → voltage divider → ESP RX |

## Voltage Divider

Use the documented 1kΩ / 2kΩ divider on the Uno D10 signal before it reaches the ESP-12F RX input:

```text
Uno D10 (TX) ---- 1kΩ ----+---- ESP-12F RX
                          |
                         2kΩ
                          |
                         GND
```

The divider reduces the Uno's 5V TX signal for the ESP-12F input. Do not connect a 5V logic signal directly to an ESP-12F GPIO.

## Pump Relay Circuit

- Connect the 12V supply positive to relay `COM`.
- Connect relay `NO` to the pump positive terminal.
- Connect the pump negative terminal to the 12V supply negative.
- Use a relay and supply rated for the pump's current.

## Power and Ground

- The repository design uses a 5V 2A adapter for the logic/breadboard supply and ESP-12F VIN.
- The pump uses its separate 12V DC supply through the relay contacts.
- Follow the system diagram for the intended common-ground arrangement between the low-voltage control components and supplies.
- Never power the pump from the Arduino 5V pin.

## Important Checks

- Verify the ESP-12F board's actual VIN and regulator arrangement before applying power.
- Confirm the relay module's active-HIGH or active-LOW behavior; the sketch currently defaults to active-LOW.
- Check polarity, voltage, current ratings, and all connections before powering the circuit.
- Keep electronics dry and physically separated from water paths.
