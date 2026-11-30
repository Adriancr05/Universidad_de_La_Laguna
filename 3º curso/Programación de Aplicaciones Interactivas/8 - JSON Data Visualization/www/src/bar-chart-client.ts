/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 24 2026
 * @desc Main entry point for the music bar chart application.
 */

import { fetchMusicData, MusicAlbum } from './music-data.js';
import { BarChart, ChartDataPoint, BarChartOptions } from './bar-chart.js';

const NUMBER_OF_ALBUMS: number = 12;

/**
 * Transforms raw MusicAlbum data into ChartDataPoint array,
 * sorted by sales descending and limited to the top N entries.
 * @param {MusicAlbum[]} albums - Array of MusicAlbum objects.
 * @param {number} topN - Number of top albums to display.
 * @returns {ChartDataPoint[]} - Sorted, truncated array of ChartDataPoint.
 */
function albumsToChartData(albums: MusicAlbum[], topN: number): ChartDataPoint[] {
  return albums
    .sort((albumA, albumB) => albumB.sales - albumA.sales)
    .slice(0, topN)
    .map(album => ({
      label: album.album,
      value: album.sales,
      subtitle: album.artist,
    }));
}

/**
 * Main async function — fetches data and renders the chart.
 */
const main = async function (): Promise<void> {
  try {
    const albums: MusicAlbum[] = await fetchMusicData();
    const data: ChartDataPoint[] = albumsToChartData(albums, NUMBER_OF_ALBUMS);
    const options: BarChartOptions = {
      title: 'Best-Selling Music Albums of All Time  (millions of copies)',
      yAxisLabel: 'Sales (millions)',
      barColor: '#e94560',
      accentColor: '#e94560',
      backgroundColor: '#111111',
      textColor: '#eaeaea',
      gridColor: 'rgba(234,229,229,0.12)',
    };
    const chart = new BarChart(document.body, data, options);
    chart.draw();
  } catch (error) {
    console.error('Failed to load or render chart:', error);
  }
};

main();
