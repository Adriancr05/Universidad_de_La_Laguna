// Importar módulo de test y el módulo assert (nativos)
const test = require('node:test');
const assert = require('node:assert/strict');

// Definir una prueba que falla
test('Esta prueba falla', () => {
  assert.strictEqual(true, true);
});
