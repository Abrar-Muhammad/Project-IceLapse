## Generating the 3D Explorer

The interactive 3D visualization can be regenerated using the Python script located at `src/plot_icelapse_3d.py`.

### Requirements

Install the required Python libraries:

```bash
pip install pandas numpy plotly openpyxl
```

### Running the Script

From the root directory of the repository, execute:

```bash
python src/plot_icelapse_3d.py "sample-data/your_data.xlsx"
```

Replace `your_data.xlsx` with the actual dataset filename.

### Specify an Output Location

By default, the generated HTML file is saved to:

```text
results/basho_poc_3d.html
```

To specify a different output location, use:

```bash
python src/plot_icelapse_3d.py "sample-data/your_data.xlsx" --output results/basho_poc_3d.html
```

### Viewing the Output

After successful execution:

1. Navigate to the `results/` directory.
2. Locate `basho_poc_3d.html`.
3. Open the HTML file in a modern web browser.
4. Interact with the 3D visualization using mouse rotation, zoom, and sensor legend controls.

### Important Notes

- The script accepts Excel (`.xlsx`, `.xls`) and CSV (`.csv`) datasets.
- The input dataset must contain `Timestamp`, `Sensor_ID`, `Depth_cm`, and `Temperature_C` columns.
- Sentinel readings (`-127 °C`) are excluded from visualization but remain unchanged in the original dataset.
- No smoothing, interpolation, or calibration corrections are applied.

The generated HTML file is standalone and includes the Plotly JavaScript library, so an internet connection is not required to view it once generated.
