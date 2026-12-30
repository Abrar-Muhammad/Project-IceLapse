# Project IceLapse — Interactive 3D Visualization

**Live Demo:** [View Project IceLapse Interactive 3D Model](https://abrar-muhammad.github.io/Project-IceLapse/results/basho_poc_3d.html)

## About This Visualization
This page hosts the interactive 3D scientific visualization for **Project IceLapse** (`results/basho_poc_3d.html`), built to explore the project's proof-of-concept glacial thermal data directly in the browser without needing to download or run the plotting script locally.

Because the standalone HTML output is ~5 MB, hosting it through GitHub Pages lets reviewers, researchers, and collaborators pan, zoom, and inspect the 3D model smoothly on any device.

## Related Files in This Repository
* **Source Script:** [`src/plot_icelapse_3d.py`](../src/plot_icelapse_3d.py) — Generates the 3D visualization.
* **Anomaly Register:** [`results/anomaly_register.md`](anomaly_register.md) — Logs notable readings and anomalies observed in the dataset.
* **Standalone HTML:** [`results/basho_poc_3d.html`](basho_poc_3d.html) — The rendered interactive plot served by GitHub Pages.

## How to Use
1. Open the [live 3D view](https://abrar-muhammad.github.io/Project-IceLapse/) (give it a moment to load the ~5 MB file in your browser).
2. Drag to rotate, scroll to zoom, and hover over data points to inspect individual readings.
3. Cross-reference any unexpected spikes or gaps with the [Anomaly Register](anomaly_register.md).
