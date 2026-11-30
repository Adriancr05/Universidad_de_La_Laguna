/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 27 2026
 * @desc Model - Manages game state, word selection, and game logic.
 */

/** @desc Possible outcomes after a letter guess. */
export type GuessResult = 'correct' | 'incorrect' | 'already-guessed' | 'won' | 'lost';

/** @classdesc Model class for the Hangman game. Holds all game state. */
export class HangmanModel {
  private readonly MAX_WRONG = 6;
  private readonly COUNTRIES: string[] = [
    'Afganistán', 'Albania', 'Alemania', 'Andorra', 'Angola', 'Argentina',
    'Armenia', 'Australia', 'Austria', 'Azerbaiyán', 'Bahamas', 'Bangladés',
    'Bélgica', 'Belice', 'Benín', 'Bielorrusia', 'Bolivia', 'Bosnia',
    'Botsuana', 'Brasil', 'Bulgaria', 'Camboya', 'Camerún', 'Canadá',
    'Chile', 'China', 'Chipre', 'Colombia', 'Croacia', 'Cuba',
    'Dinamarca', 'Ecuador', 'Egipto', 'Eslovaquia', 'Eslovenia', 'España',
    'Estonia', 'Etiopía', 'Filipinas', 'Finlandia', 'Francia', 'Georgia',
    'Ghana', 'Grecia', 'Guatemala', 'Honduras', 'Hungría', 'India',
    'Indonesia', 'Irak', 'Irán', 'Irlanda', 'Islandia', 'Israel',
    'Italia', 'Jamaica', 'Japón', 'Jordania', 'Kazajistán', 'Kenia',
    'Kosovo', 'Kuwait', 'Letonia', 'Líbano', 'Libia', 'Lituania',
    'Luxemburgo', 'Madagascar', 'Malasia', 'Marruecos', 'México', 'Moldova',
    'Mongolia', 'Montenegro', 'Mozambique', 'Namibia', 'Nepal', 'Nicaragua',
    'Nigeria', 'Noruega', 'Nueva Zelanda', 'Omán', 'Países Bajos', 'Pakistán',
    'Panamá', 'Paraguay', 'Perú', 'Polonia', 'Portugal', 'Qatar',
    'Reino Unido', 'República Checa', 'Rumanía', 'Rusia', 'Serbia', 'Singapur',
    'Siria', 'Somalia', 'Sudáfrica', 'Sudán', 'Suecia', 'Suiza',
    'Tailandia', 'Tanzania', 'Túnez', 'Turquía', 'Ucrania', 'Uruguay',
    'Venezuela', 'Vietnam', 'Yemen', 'Zimbabue',
  ];

  private secretWord: string = '';
  private normalizedWord: string = '';
  private guessedLetters: Set<string> = new Set();
  private wrongGuesses: number = 0;
  private gameOver: boolean = false;
  private won: boolean = false;

  /** @desc Initializes the model and starts a new game by choosing a random country. */
  constructor() {
    const index = Math.floor(Math.random() * this.COUNTRIES.length);
    this.secretWord = this.COUNTRIES[index].toUpperCase();
    this.normalizedWord = this.normalize(this.secretWord);
    this.guessedLetters = new Set();
    this.wrongGuesses = 0;
    this.gameOver = false;
    this.won = false;
  }

  /**
   * @desc Normalizes a string removing accents and special chars for comparison.
   * @param str - Input string.
   * @returns Normalized uppercase string.
   */
  private normalize(str: string): string {
    return str.normalize('NFD').replace(/[\u0300-\u036f]/g, '');
  }

  /**
   * @desc Processes a letter guess.
   * @param letter - The letter guessed (A-Z normalized).
   * @returns The result of the guess.
   */
  guess(letter: string): GuessResult {
    const norm = letter.toUpperCase();
    if (this.gameOver) return 'lost';
    if (this.guessedLetters.has(norm)) return 'already-guessed';
    this.guessedLetters.add(norm);

    if (this.normalizedWord.includes(norm)) {
      if (this.isWordRevealed()) {
        this.gameOver = true;
        this.won = true;
        return 'won';
      }
      return 'correct';
    } else {
      this.wrongGuesses++;
      if (this.wrongGuesses >= this.MAX_WRONG) {
        this.gameOver = true;
        return 'lost';
      }
      return 'incorrect';
    }
  }

  /** @desc Checks whether all letters of the word have been revealed. */
  private isWordRevealed(): boolean {
    for (const char of this.normalizedWord) {
      if (char === ' ') continue;
      if (!this.guessedLetters.has(char)) return false;
    }
    return true;
  }

  /**
   * @desc Returns an array representing the current revealed state of the word.
   * Each element is the character if guessed (or space), otherwise '_'.
   */
  getRevealedWord(): string[] {
    return this.secretWord.split('').map((char) => {
      if (char === ' ') return ' ';
      const normCh = this.normalize(char);
      return this.guessedLetters.has(normCh) ? char : '_';
    });
  }

  /** @desc Returns the number of wrong guesses so far. */
  getWrongGuesses = (): number => this.wrongGuesses;

  /** @desc Returns the maximum allowed wrong guesses. */
  getMaxWrong = (): number => this.MAX_WRONG;

  /** @desc Returns the set of already-guessed (normalized) letters. */
  getGuessedLetters = (): Set<string> => this.guessedLetters;

  /** @desc Returns whether the game is over. */
  isGameOver = (): boolean => this.gameOver;

  /** @desc Returns whether the player has won. */
  isWon = (): boolean => this.won;

  /** @desc Returns the secret word (revealed at game over). */
  getSecretWord = (): string => this.secretWord;
}
