/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 27 2026
 * @desc View - Builds the DOM and exposes rendering methods. Never touches the model.
 */

/** @classdesc View class for the Hangman game. Owns all DOM construction and rendering. */
export class HangmanView {
  private readonly canvas: HTMLCanvasElement;
  private readonly context: CanvasRenderingContext2D;
  private readonly wordDisplay: HTMLDivElement;
  private readonly lettersGrid: HTMLDivElement;
  private readonly messageBox: HTMLDivElement;
  private readonly newGameBtn: HTMLButtonElement;

  private onLetterGuess: ((letter: string) => void) | null = null;
  private onNewGame: (() => void) | null = null;

  /** @desc Builds the full page DOM following the Lissajous project conventions. */
  constructor() {
    document.documentElement.style.cssText = `height:100%;margin:0;padding:0;overflow:hidden;`;
    document.body.style.cssText = `
      height:100%;margin:0;padding:0;
      display:flex;flex-direction:column;overflow:hidden;box-sizing:border-box;
    `;

    // Header
    const header = document.createElement('header');
    header.innerHTML = `
      <h1>Hangman</h1>
      <a href="../index.html">⌂ Home</a>
    `;
    document.body.appendChild(header);

    // Main body
    const bodyDiv = document.createElement('div');
    bodyDiv.id = 'mainDiv';
    bodyDiv.className = 'columns';
    bodyDiv.style.cssText = `flex:1 1 0;min-height:0;margin:0;`;
    document.body.appendChild(bodyDiv);

    // Canvas column
    const canvasDiv = document.createElement('div');
    canvasDiv.className = 'column is-one-third';
    canvasDiv.style.cssText = `
      display:flex;flex-direction:column;align-items:center;
      justify-content:center;padding:1rem;min-height:0;
    `;
    bodyDiv.appendChild(canvasDiv);

    this.canvas = document.createElement('canvas');
    this.canvas.width = 300;
    this.canvas.height = 340;
    this.canvas.style.cssText = `max-width:100%;max-height:100%;`;
    canvasDiv.appendChild(this.canvas);
    this.context = this.canvas.getContext('2d')!;

    // Right column
    const rightDiv = document.createElement('div');
    rightDiv.className = 'column';
    rightDiv.style.cssText = `
      display:flex;flex-direction:column;align-items:center;
      justify-content:center;padding:1.5rem;gap:1.5rem;min-height:0;overflow-y:auto;
    `;
    bodyDiv.appendChild(rightDiv);

    // Word display
    this.wordDisplay = document.createElement('div');
    this.wordDisplay.id = 'wordDisplay';
    this.wordDisplay.style.cssText = `
      display:flex;flex-wrap:wrap;gap:0.5rem;justify-content:center;
    `;
    rightDiv.appendChild(this.wordDisplay);

    // Message box
    this.messageBox = document.createElement('div');
    this.messageBox.id = 'messageBox';
    this.messageBox.style.cssText = `
      font-size:1.1rem;font-weight:bold;min-height:1.6rem;
      color:#5c068c;font-family:'Courier New',monospace;
    `;
    rightDiv.appendChild(this.messageBox);

    // Letters grid
    this.lettersGrid = document.createElement('div');
    this.lettersGrid.id = 'lettersGrid';
    this.lettersGrid.style.cssText = `
      display:flex;flex-wrap:wrap;gap:0.4rem;justify-content:center;max-width:480px;
    `;
    rightDiv.appendChild(this.lettersGrid);
    this.buildLetterButtons();

    // New game button
    this.newGameBtn = document.createElement('button');
    this.newGameBtn.textContent = 'Nueva partida';
    this.newGameBtn.className = 'button';
    this.newGameBtn.style.cssText = `
      background:#5c068c;color:#fff;border:none;border-radius:4px;
      padding:0.5rem 1.5rem;font-family:'Courier New',monospace;
      font-size:0.9rem;cursor:pointer;transition:background 0.2s;
    `;
    this.newGameBtn.addEventListener('mouseenter', () => {
      this.newGameBtn.style.background = '#7a0ab8';
    });
    this.newGameBtn.addEventListener('mouseleave', () => {
      this.newGameBtn.style.background = '#5c068c';
    });
    this.newGameBtn.addEventListener('click', () => {
      if (this.onNewGame) this.onNewGame();
    });
    rightDiv.appendChild(this.newGameBtn);

    // Footer
    const footer = document.createElement('footer');
    footer.innerHTML = `
      <p>Programación de Aplicaciones Interactivas</p>
      <p>Grado en Ingeniería Informática</p>
    `;
    document.body.appendChild(footer);
  }

  /** @desc Creates one button per letter of the Spanish alphabet. */
  private buildLetterButtons(): void {
    const LETTERS = 'ABCDEFGHIJKLMNÑOPQRSTUVWXYZ'.split('');
    this.lettersGrid.innerHTML = '';
    for (const letter of LETTERS) {
      const btn = document.createElement('button');
      btn.textContent = letter;
      btn.dataset['letter'] = letter;
      btn.className = 'button is-small';
      btn.style.cssText = `
        background:#111;color:#ccc;border:2px solid #5c068c;
        border-radius:4px;width:2.2rem;height:2.2rem;
        font-family:'Courier New',monospace;font-size:0.85rem;
        cursor:pointer;transition:background 0.15s,color 0.15s,opacity 0.15s;
      `;
      btn.addEventListener('mouseenter', () => {
        if (!btn.disabled) { btn.style.background = '#5c068c'; btn.style.color = '#fff'; }
      });
      btn.addEventListener('mouseleave', () => {
        if (!btn.disabled) { btn.style.background = '#111'; btn.style.color = '#ccc'; }
      });
      btn.addEventListener('click', () => {
        if (this.onLetterGuess) this.onLetterGuess(letter);
      });
      this.lettersGrid.appendChild(btn);
    }
  }

  /**
   * @desc Renders the word slots with current revealed letters.
   * @param revealed - Array of chars (letter or '_') for each position.
   */
  renderWord(revealed: string[]): void {
    this.wordDisplay.innerHTML = '';
    for (const char of revealed) {
      const slot = document.createElement('div');
      if (char === ' ') {
        slot.style.cssText = `width:1.5rem;`;
      } else {
        slot.textContent = char === '_' ? '' : char;
        slot.style.cssText = `
          width:2rem;height:2.4rem;border-bottom:2px solid #ccc;
          display:flex;align-items:flex-end;justify-content:center;
          font-size:1.3rem;font-weight:bold;color:#ccc;
          font-family:'Courier New',monospace;
        `;
      }
      this.wordDisplay.appendChild(slot);
    }
  }

  /**
   * @desc Marks a letter button as used (correct or incorrect).
   * @param letter - Normalized letter to disable.
   * @param correct - Whether the guess was correct.
   */
  markLetter(letter: string, correct: boolean): void {
    const btn = this.lettersGrid.querySelector<HTMLButtonElement>(
      `button[data-letter="${letter}"]`
    );
    if (!btn) return;
    btn.disabled = true;
    btn.style.opacity = '0.45';
    btn.style.cursor = 'default';
    btn.style.background = correct ? '#1a6b1a' : '#6b1a1a';
    btn.style.color = '#fff';
    btn.style.borderColor = correct ? '#1a6b1a' : '#6b1a1a';
  }

  /** @desc Resets all letter buttons to their initial state. */
  resetLetters(): void {
    const buttons = this.lettersGrid.querySelectorAll<HTMLButtonElement>('button');
    for (let i = 0; i < buttons.length; i++) {
      const btn = buttons[i];
      btn.disabled = false;
      btn.style.opacity = '1';
      btn.style.cursor = 'pointer';
      btn.style.background = '#111';
      btn.style.color = '#ccc';
      btn.style.borderColor = '#5c068c';
    }
  }

  /**
   * @desc Shows a message in the message box.
   * @param text - Text to display.
   * @param color - CSS color string.
   */
  showMessage(text: string, color: string = '#5c068c'): void {
    this.messageBox.textContent = text;
    this.messageBox.style.color = color;
  }

  /** @desc Clears the message box. */
  clearMessage(): void {
    this.messageBox.textContent = '';
  }

  /**
   * @desc Draws the hangman canvas for a given number of wrong guesses.
   * @param wrongGuesses - Number of wrong guesses (0–6).
   */
  drawHangman(wrongGuesses: number): void {
    const W = this.canvas.width;
    const H = this.canvas.height;
    this.context.clearRect(0, 0, W, H);

    this.context.strokeStyle = '#ccc';
    this.context.lineWidth = 3;
    this.context.lineCap = 'round';

    // Gallows
    this.context.beginPath();
    this.context.moveTo(20, H - 20);
    this.context.lineTo(W - 20, H - 20);
    this.context.moveTo(70, H - 20);
    this.context.lineTo(70, 20);
    this.context.moveTo(70, 20);
    this.context.lineTo(200, 20);
    this.context.moveTo(200, 20);
    this.context.lineTo(200, 60);
    this.context.stroke();

    if (wrongGuesses < 1) return;
    // Head
    this.context.beginPath();
    this.context.arc(200, 80, 20, 0, Math.PI * 2);
    this.context.stroke();

    if (wrongGuesses < 2) return;
    // Body
    this.context.beginPath();
    this.context.moveTo(200, 100); this.context.lineTo(200, 190);
    this.context.stroke();

    if (wrongGuesses < 3) return;
    // Left arm
    this.context.beginPath();
    this.context.moveTo(200, 120); this.context.lineTo(160, 155);
    this.context.stroke();

    if (wrongGuesses < 4) return;
    // Right arm
    this.context.beginPath();
    this.context.moveTo(200, 120); this.context.lineTo(240, 155);
    this.context.stroke();

    if (wrongGuesses < 5) return;
    // Left leg
    this.context.beginPath();
    this.context.moveTo(200, 190); this.context.lineTo(160, 240);
    this.context.stroke();

    if (wrongGuesses < 6) return;
    // Right leg
    this.context.beginPath();
    this.context.moveTo(200, 190); this.context.lineTo(240, 240);
    this.context.stroke();
  }

  /**
   * @desc Registers the callback for when a letter button is clicked.
   * @param callback - Callback receiving the guessed letter.
   */
  setOnLetterGuess(callback: (letter: string) => void): void { this.onLetterGuess = callback; }

  /**
   * @desc Registers the callback for when the "Nueva partida" button is clicked.
   * @param callback - Callback with no arguments.
   */
  setOnNewGame(callback: () => void): void { this.onNewGame = callback; }
}
