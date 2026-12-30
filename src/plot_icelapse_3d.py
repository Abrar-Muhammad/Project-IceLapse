import argparse
from pathlib import Path
import numpy as np
import pandas as pd
import plotly.graph_objects as go
from plotly.offline import plot

REQ = ["Timestamp", "Sensor_ID", "Depth_cm", "Temperature_C"]
SENTINEL = -127.0
SYMBOLS = ["circle", "square", "diamond", "cross", "x",
           "circle-open", "square-open", "diamond-open", "cross", "x"]

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("data_file")
    parser.add_argument("--output", default="results/basho_poc_3d.html")
    args = parser.parse_args()
    path = Path(args.data_file)
    data = pd.read_excel(path) if path.suffix.lower() in {".xlsx", ".xls"} else pd.read_csv(path)
    missing = [c for c in REQ if c not in data.columns]
    if missing:
        raise ValueError(f"Missing required columns: {missing}")
    data = data[REQ].copy()
    data["Timestamp"] = pd.to_datetime(data["Timestamp"], errors="raise")
    for col in ["Depth_cm", "Temperature_C"]:
        data[col] = pd.to_numeric(data[col], errors="raise")
    data = data.sort_values(["Timestamp", "Depth_cm"], ascending=[True, False])
    bad = data[data.Temperature_C == SENTINEL]
    valid = data[data.Temperature_C != SENTINEL].copy()
    if valid.empty:
        raise ValueError("No non-sentinel readings available.")
    start, end = data.Timestamp.min(), data.Timestamp.max()
    valid["elapsed_h"] = (valid.Timestamp - start).dt.total_seconds() / 3600
    sensors = sorted(valid.Sensor_ID.unique(),
                     key=lambda s: int(str(s).split()[-1]) if str(s).split()[-1].isdigit() else str(s))
    lo, hi = float(valid.Temperature_C.min()), float(valid.Temperature_C.max())
    fig = go.Figure()
    for i, sensor in enumerate(sensors):
        part = valid[valid.Sensor_ID == sensor]
        depth = float(part.Depth_cm.iloc[0])
        hover = np.column_stack([
            part.Timestamp.dt.strftime("%Y-%m-%d %H:%M:%S PKT"),
            part.Sensor_ID.astype(str),
            part.Depth_cm.map(lambda v: f"{v:+g} cm"),
            part.Temperature_C.map(lambda v: f"{v:.2f} °C")
        ])
        fig.add_trace(go.Scatter3d(
            x=part.elapsed_h, y=part.Depth_cm, z=part.Temperature_C,
            mode="markers", name=f"{sensor} · {depth:+g} cm",
            marker=dict(size=4.2, symbol=SYMBOLS[i % len(SYMBOLS)],
                        color=part.Temperature_C, colorscale="Viridis",
                        cmin=lo, cmax=hi, showscale=(i == 0),
                        colorbar=dict(title="Temperature<br>(°C)", thickness=14) if i == 0 else None,
                        opacity=.9),
            customdata=hover,
            hovertemplate="<b>%{customdata[1]}</b><br>Time: %{customdata[0]}<br>Depth: %{customdata[2]}<br>Temperature: %{customdata[3]}<extra></extra>"
        ))
    duration = (end-start).total_seconds()/3600
    ticks = np.linspace(0, duration, 7)
    ticktext = [(start + pd.Timedelta(hours=float(h))).strftime("%d %b<br>%H:%M") for h in ticks]
    fig.update_layout(
        title=dict(text="<b>Time–Depth–Temperature</b><br><sup>Basho Glacier area · V2 PoC · uncalibrated</sup>", x=.02),
        paper_bgcolor="white", font=dict(family="Arial", color="#253746"),
        scene=dict(
            xaxis=dict(title="Deployment time (PKT)", range=[0,duration], tickmode="array", tickvals=ticks, ticktext=ticktext, backgroundcolor="#F7FAFC", gridcolor="#DCE5EB"),
            yaxis=dict(title="Sensor depth relative to surface (cm)", tickmode="array", tickvals=sorted(data.Depth_cm.unique()), backgroundcolor="#F7FAFC", gridcolor="#DCE5EB"),
            zaxis=dict(title="Recorded temperature (°C)", range=[lo-1,hi+1], backgroundcolor="#F7FAFC", gridcolor="#DCE5EB"),
            aspectmode="manual", aspectratio=dict(x=2.15,y=1.05,z=.85), camera=dict(eye=dict(x=1.65,y=1.55,z=1.15))),
        legend=dict(title="Sensor (click to toggle)", orientation="h", y=-.12, x=.02),
        margin=dict(l=10,r=80,t=95,b=85), uirevision="icelapse-v2")
    div = plot(fig, output_type="div", include_plotlyjs=True,
               config={"responsive":True,"displaylogo":False,"scrollZoom":True})
    out = Path(args.output)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("<!doctype html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>IceLapse 3D Explorer</title></head><body style='margin:0;font-family:Arial'><h2 style='padding:16px'>Project IceLapse — Basho V2 PoC</h2>"+div+f"<p style='padding:16px'>{len(bad)} sentinel records are retained in source data and excluded from plotted temperatures. No smoothing or interpolation.</p></body></html>", encoding="utf-8")
    print(f"Saved {out}; {len(bad)} sentinel rows excluded from plot, not deleted from source.")

if __name__ == "__main__":
    main()
