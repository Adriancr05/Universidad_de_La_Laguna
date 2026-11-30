/**
 * Convierte un número representado como arreglo de dígitos
 * desde una base de entrada a una base de salida.
 * @param digits - Array de dígitos que representan el número en la base de entrada.
 *                 El dígito más significativo debe estar en la posición 0.
 * @param inputBase - Base en la que está representado el número original (>= 2).
 * @param outputBase - Base a la que se desea convertir el número (>= 2).
 * @returns Un array de dígitos que representan el número en la base de salida.
 */
export function convert(digits: number[], inputBase: number, outputBase: number): number[] {
  checkParams(digits, inputBase, outputBase);
  const number: number = calcNumber(digits, inputBase);
  return toBase(number, outputBase);
}

/**
 * Comprueba si los parámetros son correctos
 * @param digits - Array de dígitos que representan el número en la base de entrada.
 *                 El dígito más significativo debe estar en la posición 0.
 * @param inputBase - Base en la que está representado el número original (>= 2).
 * @param outputBase - Base a la que se desea convertir el número (>= 2).
 */
function checkParams(digits: number[], inputBase: number, outputBase: number): void {
  if (!Number.isInteger(inputBase) || inputBase < 2) throw new Error('Wrong input base');
  if (!Number.isInteger(outputBase) || outputBase < 2) throw new Error('Wrong output base');
  if (digits.length === 0) throw new Error('Input has wrong format');
  if (digits.length > 1 && digits[0] === 0) throw new Error('Input has wrong format');
  for (const digit of digits) {
    if (!Number.isInteger(digit) || digit < 0 || digit >= inputBase) {
      throw new Error('Input has wrong format');
    }
  }
}

/**
 * Convierte un array de dígitos en una base específica
 * a su equivalente en base 10.
 * @param digits - Array de dígitos en la base indicada.
 *                 El dígito más significativo debe estar en la posición 0.
 * @param inputBase - Base en la que están representados los dígitos (>= 2).
 * @returns El número equivalente en base 10.
 */
function calcNumber(digits: number[], inputBase: number): number {
  let result: number = 0;
  for (let i: number = 0; i < digits.length; i++) {
    result += digits[digits.length - i - 1] * inputBase ** i;
  }
  return result;
}

/**
 * Convierte un número en base 10 a un array de dígitos
 * en la base indicada.
 * @param number - Número en base 10 que se desea convertir.
 * @param outputBase - Base destino (>= 2).
 * @returns Un array de dígitos en la base indicada.
 *          El dígito más significativo estará en la posición 0.
 */
function toBase(number: number, outputBase: number): number[] {
  if (number === 0) return [0];
  let result: number[] = [];
  while (number > 0) {
    result.push(number % outputBase);
    number = Math.floor(number / outputBase);
  }
  return result.reverse();
}
