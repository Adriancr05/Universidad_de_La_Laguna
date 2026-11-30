# PAI Práctica 8 — JSON Data Visualization: Best-Selling Music Albums

## Description

This application fetches best-selling music albums data from a public JSON source
and visualises it as a bar chart on an HTML Canvas using TypeScript and the Canvas API.

## Project structure

```
.
├── web-server/
│   └── app.js                      ← Express server (proxies external JSON, serves static files)
├── www/
│   ├── docs/
│   │   ├── index.html              ← Documentation
│   │   └── ...
│   ├── src/
│   │   ├── bar-chart.ts            ← BarChart class (Canvas rendering)
│   │   ├── bar-chart-client.ts     ← Main entry point
│   │   └── music-data.ts           ← MusicAlbum interface + fetchMusicData()
│   ├── images/
│   │   └── uml.png
│   ├── style/
│   │   ├── bar-chart-client.css
│   │   ├── index.css
│   │   └── uml.css
│   ├── bar-chart-client.html       ← Chart page [1]
│   ├── index.html                  ← Index page [2]
│   └── uml.html                    ← UML diagram page [3]
├── package.json
├── tsconfig.json
└── readme.md
```

## Setup and run

### 1. Install dependencies
```bash
npm install
```

### 2. Compile TypeScript
```bash
tsc
```
This generates `music-data.js`, `bar-chart.js` and `bar-chart-client.js` in `www/`.

### 3. Start the server
```bash
npm start
```

Open your browser at: **http://localhost:8080/**

To keep the server alive after closing the SSH session:
```bash
nohup sudo -b npm start
```

### 4. Generate documentation
```bash
npm run doc
```
Documentation will be available at `www/docs/index.html`.

## Pages

| URL | Description |
|-----|-------------|
| [`http://localhost:8080/`](http://localhost:8080/) | Index page |
| [`http://localhost:8080/bar-chart-client.html`](http://localhost:8080/bar-chart-client.html) | Bar chart visualisation |
| [`http://localhost:8080/uml.html`](http://localhost:8080/uml.html) | UML class diagram |
| [`http://localhost:8080/docs/index.html`](http://localhost:8080/docs/index.html) | TypeDoc documentation |

## Data source

The data was extracted from [this JSON](https://gist.githubusercontent.com/Adriancr05/2d308947ba7a24f38b184d568b53e781/raw/89bdd692f4b25d15ded9cc9405f4d4d9a0bc08fc/albums.json "Music Albums JSON").

## Classes and modules

- **`BarChart`** — Core class. Receives a canvas, data and options; draws the complete chart.
- **`MusicAlbum`** (interface) — Shape of raw data from the JSON source.
- **`ChartDataPoint`** (interface) — Generic data point for the chart (label, value, subtitle).
- **`BarChartOptions`** (interface) — Visual configuration for the chart.
- **`fetchMusicData`** — Async function that fetches and returns `MusicAlbum[]` from `/data`.
- **`bar-chart-client`** — Main module: fetches data, transforms it and instantiates BarChart.
