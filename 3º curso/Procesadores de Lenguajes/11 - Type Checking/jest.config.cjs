module.exports = {
  testEnvironment: 'node',
  roots: ['<rootDir>/__tests__'],
  testPathIgnorePatterns: ['<rootDir>/__tests__/test-helpers\\.js$'],
  verbose: false,
  collectCoverageFrom: [
    'bin/**/*.cjs',
    'src/**/*.cjs',
    'src/parser.cjs'
  ],
  coverageDirectory: 'coverage',
  coverageReporters: ['text', 'lcov', 'html']
};
