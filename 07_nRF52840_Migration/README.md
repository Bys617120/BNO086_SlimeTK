# nRF52840 Migration

This directory records the mandatory migration from the historical ESP32
validation baseline to the final BNO086 + nRF52840 SlimeNRF architecture.

Final system boundary:

```text
BNO086 -> nRF52840 Tracker -> ESB -> nRF USB Receiver -> SlimeVR Server
```

The ESP32 firmware remains reference material only. New final-product firmware
work must target the official SlimeNRF Tracker and Receiver repositories using
Zephyr/Nordic tooling.

See `MIGRATION_PLAN.md` for phases and acceptance criteria.
