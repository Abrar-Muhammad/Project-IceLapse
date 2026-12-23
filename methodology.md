# Methodology

This document describes the hardware architecture, assembly/calibration workflow, spatial zoning, and field protocol used for **Project IceLapse** (`PIL-SPEC-2026-V#`), including the proof-of-concept (PoC) run in the Basho Glacier area (`basho-poc-01`).

---

## 1. System Architecture

- **Microcontroller:** ESP32 DevKit V1 (dual-core Tensilica LX6, 2.4 GHz Wi-Fi / BLE, deep-sleep capable).
- **Thermal Array:** 10 waterproof DS18B20 1-Wire digital temperature probes (6 mm × 50 mm stainless-steel capsules) spliced along a vertical backbone cable at 10 cm node spacing, with a 4.7 kΩ pull-up resistor on the data line.
- **Precision & Accuracy:** Configurable up to 0.0625 °C resolution; factory-rated accuracy is ±0.5 °C over −10 °C to +85 °C.
- **Power Subsystem:** 12V lead-acid battery regulated by an LD3024C PWM solar charge controller and stepped down to 5V via an LM2596 HW-411 buck converter (designed for cold-boot solar recovery).
- **Enclosure & Retrieval:** Sealed ABS outer housing with EPS inner thermal insulation, reflective aluminum foil UV shielding, elastomeric silicone cable pass-through seals, and local Wi-Fi AP retrieval.

---

## 2. Sensor Array Assembly & Calibration

1. **Layout & Marking:** Mark 10 node stations at 10 cm (0.10 m) intervals along the backbone cable with headroom for the enclosure.
2. **1-Wire Bus Wiring:** Parallel-splice VCC, GND, and Data lines across all 10 probes and integrate the 4.7 kΩ pull-up resistor.
3. **Strain Relief & Sealing:** Encapsulate joints in heat-shrink tubing with neutral-cure silicone and secure probe heads with cold-tolerant cable ties.
4. **Addressing & Zero Check:** Scan and map each DS18B20 64-bit ROM ID to its physical slot (Node 1 to Node 10) and run a zero-point ice-bath check prior to deployment.

---

## 3. Spatial Zoning Model

The specification defines a 10-node vertical gradient across three zones:

| Node | Position | Zone | Target Role |
| :--- | :--- | :--- | :--- |
| Sensor 1 | +20 cm | Atmospheric zone | Near-surface ambient air |
| Sensor 2 | +10 cm | Atmospheric zone | Boundary-layer micro-climate air |
| Sensor 3 | 0 cm | Glacial interface | Ice–air surface boundary |
| Sensor 4 | −10 cm | Sub-surface ice | Shallow sub-surface conduction |
| Sensor 5 | −20 cm | Sub-surface ice | Sub-surface thermal diffusion |
| Sensor 6 | −30 cm | Sub-surface ice | Mid-level ice temperature |
| Sensor 7 | −40 cm | Sub-surface ice | Mid-level thermal gradient |
| Sensor 8 | −50 cm | Sub-surface ice | Deep sub-surface conduction |
| Sensor 9 | −60 cm | Sub-surface ice | Deep thermal stability zone |
| Sensor 10 | −70 cm | Sub-surface ice | Baseline sub-surface reference |

---

## 4. Field Protocol & PoC Run (`basho-poc-01`)

- **Site:** Basho Glacier area, Skardu District, Gilgit-Baltistan (Plus Code `8J7QC8FF+3Q`, ~4,500 m / 15,000 ft).
- **Window:** `2026-09-30 15:17:25` to `2026-10-02 11:36:12` PKT (44.31 hours), configured for a 10-minute (600 s) logging interval.
- **Conditions:** Cloudy and calm at deployment; partially cloudy and calm at retrieval. No intermediate telemetry files were recorded between deployment and retrieval, so any day-by-day sun/cloud notes in between are estimates only.
- **Logistics:** Supported locally by Zulfiqar Ali (route/access guide) and Abdul Rasheed (field support and perimeter/wildlife watch).

---

## 5. Quality Control, Caveats & Scope

- **Proof-of-Concept Status:** `basho-poc-01` validates bus stability, power recovery, and the data pipeline—it is **not** a stabilized glacier climate normal.
- **Borehole Caveat:** Treat the dataset as un-iced borehole / bench-style verification unless field logs confirm full ice coupling at every depth.
- **Reconciliation:** Before citing summary counts in papers or reports, reconcile `logged_points`, missing intervals, and sensor ROM mappings directly against the uploaded CSV and `results/metadata.json`.
