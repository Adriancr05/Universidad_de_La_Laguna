export function format(name: string, number: number): string {
  let suffix: string;
  switch (number % 20) {
    case 1: suffix = 'st'; break;
    case 2: suffix = 'nd'; break;
    case 3: suffix = 'rd'; break;
    default: suffix = 'th';
  }
  return `${name}, you are the ${number}${suffix} customer we serve today. Thank you!`;
}
