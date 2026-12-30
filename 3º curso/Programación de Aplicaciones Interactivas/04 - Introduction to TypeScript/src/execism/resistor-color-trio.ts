export function decodedResistorValue(colors: string[]): string {
  const firstNumber: number = colorToNumber.findIndex(color => color === colors[0]);
  const secondNumber: number = colorToNumber.findIndex(color => color === colors[1]);
  const zeros: string = '0'.repeat(colorToNumber.findIndex(color => color === colors[2]));
  const finalNumber: number = Number(`${firstNumber}${secondNumber}${zeros}`);
  if (finalNumber / 1000 === 0 || finalNumber % 1000 !== 0) {
    return `${finalNumber} ohms`;
  } else if (finalNumber / 1000000 === 0 || finalNumber % 1000000 !== 0) {
    return `${finalNumber / 1000} kiloohms`;
  } else if (finalNumber / 1000000000 === 0 || finalNumber % 1000000000 !== 0) {
    return `${finalNumber / 1000000} megaohms`;
  } else {
    return `${finalNumber / 1000000000} gigaohms`;
  }
}

export const colorToNumber: string[] = [
  'black',
  'brown',
  'red',
  'orange',
  'yellow',
  'green',
  'blue',
  'violet',
  'grey',
  'white'
]
