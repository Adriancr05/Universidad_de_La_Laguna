/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 24 2026
 * @desc Express server that serves static files and proxies music data from a
 *       public JSON source to avoid CORS restrictions.
 */

import express from 'express';
import fetch from 'node-fetch';
import path from 'path';
import { fileURLToPath } from 'url';
import { dirname } from 'path';

const __filename = fileURLToPath(import.meta.url);
const __dirname = dirname(__filename);

const app = express();

// Set the port
app.set('port', 8080);

/**
 * GET /data
 * Fetches best-selling music albums data from a public JSON source.
 * By proxying through this server we avoid CORS policy issues that
 * would arise if the browser fetched the data directly.
 */
app.get('/data', async (req, res) => {
  try {
    const URL = 'https://gist.githubusercontent.com/Adriancr05/2d308947ba7a24f38b184d568b53e781/raw/89bdd692f4b25d15ded9cc9405f4d4d9a0bc08fc/albums.json';
    const response = await fetch(URL);
    if (!response.ok) {
      throw new Error(`HTTP error: ${response.status}`);
    }
    const json = await response.json();
    res.json(json);
  } catch (error) {
    // Without internet access (or if the gist is gone), use the local copy
    console.error('Error fetching music data, using local copy:', error.message);
    res.sendFile(path.join(__dirname, 'albums.json'));
  }
});

// Serve static files from the www directory
app.use(express.static(path.join(__dirname, '../www')));

// Start server
const SERVER = app.listen(app.get('port'), '0.0.0.0', function () {
  console.log('The server is running on http://localhost:' + app.get('port'));
});
