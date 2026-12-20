# Project IceLapse — Results
# Glacier Thermal Gradient & Boundary Layer Field Validation

Open-access field validation logs, thermal gradient summaries, and reliability benchmarks collected by **Project IceLapse**, an independent, student-led glacier telemetry initiative based in Skardu, Gilgit-Baltistan. All datasets and findings are shared openly with no commercial monetization and no school ownership transfer.

This directory documents empirical performance from high-altitude proof-of-concept testing and establishes the baseline for the upcoming **v3 Biafo Glacier** deployment (June 2027).

---

## Validation Overview

Sub-surface and boundary-layer temperature observations constrain glacier melt, runoff timing, and GLOF risk models where commercial stations are absent. These results verify that low-cost, scrap-resilient ESP32 and DS18B20 telemetry can sustain multi-hour high-altitude logging without sacrificing calibration integrity.

### Key Outcomes:
- **Field Proof-of-Concept:** Validated vertical thermal logging at 4,500 m (15,000 ft) on Basho Glacier.
- **Data Continuity:** Captured 1,510 thermal data points over 30+ hours with a 98.6% logging success rate.
- **Next Milestone:** Expand multi-sensor logs and remote-link benchmarks for Biafo Glacier v3 in June 2027.

---

## Deployment Location & Coordinates

- **Region / Site:** Basho Glacier area, Skardu district, Gilgit-Baltistan, Pakistan
- **Elevation:** Approx. 4,500 m (15,000 ft)
- **Plus Code / GPS Reference:** `8J7QC8FF+3Q`
- **Access & Context:** High-altitude Karakoram field site used for initial proof-of-concept hardware and logging verification prior to full-scale v3 deployment on Biafo Glacier.

---

## Data Caveat & Validity Notice

**Treat the current logged temperatures as non-representative of final in-situ glacier profiles.** This dataset was collected strictly for proof-of-concept and bench-style verification rather than final glaciological analysis:

- **Un-iced Borehole Condition:** The borehole was not yet iced/consolidated around the array during this test.
- **Iced-Water / Bench Behavior:** Readings reflect iced-water and bench-test thermal conditions rather than stabilized vertical glacier ice or boundary-layer stratigraphy.
- **Intended Use:** Use these files to verify sensor bus stability, packet/logging continuity, power behavior, and parser pipelines—not as calibrated climate normals or published melt rates.

---

## Summary Metrics

| Metric | Value | Notes |
| :--- | :--- | :--- |
| **Deployment Site (PoC)** | Basho Glacier (`8J7QC8FF+3Q`, ~4,500 m / 15,000 ft) | Proof-of-concept high-altitude run |
| **Telemetry Stack** | ESP32 + DS18B20 array | +/-0.1 C accuracy, cold-boot solar recovery, local Wi-Fi AP |
| **Logged Volume** | 1,510 data points | Collected across 30+ hours |
| **Logging Success Rate** | 98.6% | Field acquisition reliability |
| **Planned Expansion** | Biafo Glacier (v3) | Targeted for June 2027 |

---

## Directory Contents

```text
├── about.md            <-- This results summary file
├── csv                 <-- Raw and cleaned field/benchmark telemetry exports
├── plots/              <-- Thermal gradient profiles and reliability charts
└── metadata/           <-- Run timestamps, site notes, and calibration logs
