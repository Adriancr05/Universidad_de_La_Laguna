export function parse(phrase: string): string {
  let acronym: string = phrase[0].toLocaleUpperCase();
  for (let i: number = 1; i < phrase.length; i++) {
    if (phrase[i] === ' ' || phrase[i] === '-') {
      acronym += phrase[++i].toLocaleUpperCase();
      continue;
    }
    if (phrase[i] === ':') break;
    if (phrase[i] === ',') continue;
    if (phrase[i] === phrase[i].toLocaleUpperCase()) acronym += phrase[i];
  }
  return acronym;
}
