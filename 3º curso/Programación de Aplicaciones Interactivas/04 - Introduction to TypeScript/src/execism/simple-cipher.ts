export class SimpleCipher {
  private readonly key: string;
  private readonly alphabet = ['a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j',
                               'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't',
                               'u', 'v', 'w', 'x', 'y', 'z'];

  constructor(key?: string) {
    if (key) {
      this.key = key;
    } else {
      let generatedKey = '';
      for (let i = 0; i < 100; i++) {
        generatedKey += this.alphabet[Math.floor(Math.random() * this.alphabet.length)];
      }
      this.key = generatedKey;
    }
  }

  encode(rotation: string): string {
    let result: string = '';
    for (let i = 0; i < rotation.length; i++) {
      const indexKey: number = this.alphabet.indexOf(this.key[i % this.key.length]);
      const indexRotation: number = this.alphabet.indexOf(rotation[i]);
      result += this.alphabet[(indexRotation + indexKey) % 26];
    }
    return result;
  }

  decode(rotation: string): string {
    let result: string = '';
    for (let i = 0; i < rotation.length; i++) {
      const indexKey: number = this.alphabet.indexOf(this.key[i % this.key.length]);
      const indexRotation: number = this.alphabet.indexOf(rotation[i]);
      let index: number = indexRotation - indexKey;
      if (index < 0) index += 26;
      result += this.alphabet[index];
    }
    return result;  
  }
}
