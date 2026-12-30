# IceLapse V2 PoC â€” Anomaly Register

The raw workbook is preserved unchanged. `-127 Â°C` is treated as a sentinel/error output, not a physical temperature.

| Timestamp (PKT) | Records | Affected sensors | Reported explanation |
|---|---:|---|---|
| 2026-10-01 09:26:26 | 10 | Sensor 1, Sensor 2, Sensor 3, Sensor 4, Sensor 5, Sensor 6, Sensor 7, Sensor 8, Sensor 9, Sensor 10 | Nighttime battery-voltage drop  |
| 2026-10-02 08:46:12 | 10 | Sensor 1, Sensor 2, Sensor 3, Sensor 4, Sensor 5, Sensor 6, Sensor 7, Sensor 8, Sensor 9, Sensor 10 | Nighttime battery-voltage drop  |

## Policy

- Preserve every original sentinel row.
- Exclude `-127 Â°C` from temperature coordinates and temperature summaries.
- Record event timestamps and affected sensors separately.
- The battery explanation is team-reported; verify with voltage logs or firmware diagnostics if available.
