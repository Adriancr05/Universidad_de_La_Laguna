const path = require('path');
const run = require('../src/common/run.js');
const transpile = require('../src/common/transpile.js');

const fixture = (fileName) => path.join(__dirname, 'fixtures', fileName);
const parserFlavor = process.env.PARSER_IMPL === 'll' ? 'Top Down (LL)' : 'Bottom Up (LR)';

describe(`Tests running for the ${parserFlavor} compiler`, () => {
  let logSpy;

  beforeEach(() => {
    logSpy = jest.spyOn(console, 'log').mockImplementation(() => {});
  });

  afterEach(() => {
    logSpy.mockRestore();
  });

  test('evaluates left-associative subtraction', () => {
    run(fixture('test2.calc'));
    expect(logSpy).toHaveBeenCalledWith(0);
  });

  test('respects factorial precedence before subtraction', () => {
    run(fixture('test1.calc'));
    expect(logSpy).toHaveBeenCalledWith(5);
  });

  test('handles unary minus on literals', () => {
    run(fixture('test4.calc'));
    expect(logSpy).toHaveBeenCalledWith(-6);
  });

  test('handles power and factorial', () => {
      run(fixture('test-power-power.calc'));
      expect(logSpy).toHaveBeenCalledWith(68719476736); // 2!**3!**2! = 2**6**2 = 2**36 = 68719476736
  });

  test('injects helper functions only as needed', () => {
    const arithmeticOnly = transpile(fixture('test2.calc'));
    expect(arithmeticOnly).not.toContain('support-lib.js');

    const factorialOnly = transpile(fixture('test-fact-fact.calc'));
    expect(factorialOnly).toContain('support-lib.js');
    expect(factorialOnly).toContain('factorial(');
    expect(factorialOnly).not.toContain('power(');

    const combinedHelpers = transpile(fixture('test-exp-fact.calc'));
    expect(combinedHelpers).toContain('support-lib.js');
    expect(combinedHelpers).toContain('factorial(');
    expect(combinedHelpers).toContain('power(');
  });

  test('throws an error', () => {
      expect(() => run(fixture('test-err.calc'))).toThrow();
  });

  test('evaluates trigonometric functions sin and cos', () => {
    run(fixture('test-trig.calc'));
    expect(logSpy).toHaveBeenCalledWith(Math.sin(1) + Math.cos(0)); // sin(1) + cos(0) ≈ 1.8414709848078965
  });
});
