export function decodedValue(colors: string[]): number {
  return Number(String(colorToNumber.findIndex(color => color === colors[0])) +
                String(colorToNumber.findIndex(color => color === colors[1])));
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
