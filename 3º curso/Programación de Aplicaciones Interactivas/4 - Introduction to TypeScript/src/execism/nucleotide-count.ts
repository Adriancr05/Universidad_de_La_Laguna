export function nucleotideCounts(sequence: string): { [key: string]: number } {
  let result: { [key: string]: number } = {'A': 0, 'C': 0, 'G': 0, 'T': 0};
  for (const nucleotide of sequence) {
    if (nucleotide !== 'A' && nucleotide !== 'C' &&
        nucleotide !== 'G' && nucleotide !== 'T') {
      throw new Error('Invalid nucleotide in strand');
    }
    result[nucleotide]++;
  }
  return result;
}
