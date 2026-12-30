# PAI Lab 1 — Development Environment and Static Web Server

First lab of the course: setting up the development environment, serving static pages with a small **Node.js + Express** web server, and getting started with the Jutge platform. The assignment statement is in [`docs/p01_Environment-WebServer.md`](docs/p01_Environment-WebServer.md).

## Project structure

```
.
├── docs
│   └── p01_Environment-WebServer.md   # Assignment statement
├── web-server
│   └── app.js                         # Express static web server (port 8080)
├── www
│   ├── bouncingBalls                  # Canvas animation of bouncing balls
│   │   ├── bouncingBalls.css
│   │   ├── bouncingBalls.html
│   │   └── bouncingBalls.js
│   └── computePI                      # Approximation of π with Riemann sums (served at /)
│       ├── computePI.css
│       ├── computePI.js
│       ├── computePI.ts
│       ├── index.html
│       ├── reset.css
│       └── tsconfig.json
├── package.json
└── readme.md
```

## Running locally

```bash
npm install
npm start          # http://localhost:8080
```

| Page | URL |
|------|-----|
| Compute π | [`http://localhost:8080/`](http://localhost:8080/) |
| Bouncing balls | [`http://localhost:8080/bouncingBalls/bouncingBalls.html`](http://localhost:8080/bouncingBalls/bouncingBalls.html) |
