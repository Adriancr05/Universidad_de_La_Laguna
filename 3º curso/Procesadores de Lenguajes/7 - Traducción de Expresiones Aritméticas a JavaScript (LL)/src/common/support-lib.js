const power = (n,m) => Math.pow(n, m) 
const factorial = n => (n === 0) ? 1 : n * factorial(n - 1)

module.exports = {
  power,
  factorial,
};