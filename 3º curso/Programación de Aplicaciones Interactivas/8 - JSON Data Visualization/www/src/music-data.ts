/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 24 2026
 * @desc Module that defines the MusicAlbum interface and fetches
 */

/**
 * Represents a best-selling music album record.
 */
export interface MusicAlbum {
  artist: string;  // Artist or band name
  album: string;   // Album title
  year: number;    // Release year
  sales: number;   // Estimated sales in millions of copies
}

/**
 * Fetches music album data from the server's /data endpoint.
 * @returns A promise that resolves to an array of MusicAlbum objects.
 */
export async function fetchMusicData(): Promise<MusicAlbum[]> {
  const response = await fetch('/data');
  if (!response.ok) {
    throw new Error(`Failed to fetch data: ${response.status}`);
  }
  const json = await response.json() as MusicAlbum[];
  return json;
}
