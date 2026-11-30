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
var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
/**
 * Fetches music album data from the server's /data endpoint.
 * @returns A promise that resolves to an array of MusicAlbum objects.
 */
export function fetchMusicData() {
    return __awaiter(this, void 0, void 0, function* () {
        const response = yield fetch('/data');
        if (!response.ok) {
            throw new Error(`Failed to fetch data: ${response.status}`);
        }
        const json = yield response.json();
        return json;
    });
}
