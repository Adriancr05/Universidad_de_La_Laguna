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
var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
import { fetchMusicData } from './music-data.js';
import { BarChart } from './bar-chart.js';
const NUMBER_OF_ALBUMS = 12;
/**
 * Transforms raw MusicAlbum data into ChartDataPoint array,
 * sorted by sales descending and limited to the top N entries.
 * @param {MusicAlbum[]} albums - Array of MusicAlbum objects.
 * @param {number} topN - Number of top albums to display.
 * @returns {ChartDataPoint[]} - Sorted, truncated array of ChartDataPoint.
 */
function albumsToChartData(albums, topN) {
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
const main = function () {
    return __awaiter(this, void 0, void 0, function* () {
        try {
            const albums = yield fetchMusicData();
            const data = albumsToChartData(albums, NUMBER_OF_ALBUMS);
            const options = {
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
        }
        catch (error) {
            console.error('Failed to load or render chart:', error);
        }
    });
};
main();
