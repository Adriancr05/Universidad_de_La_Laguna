export function toRna(strand: string): string {
  let result: string = '';
  for (let nucleotide of strand) {
    switch (nucleotide) {
      case 'G': result += 'C'; break;
      case 'C': result += 'G'; break;
      case 'T': result += 'A'; break;
      case 'A': result += 'U'; break;
      default: throw new Error('Invalid input DNA.')
    }
  }
  return result;
}
