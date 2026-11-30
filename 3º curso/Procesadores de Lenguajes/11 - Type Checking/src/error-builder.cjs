/**
 * Centralized error building and reporting
 * 
 * This module provides consistent error creation across all analysis phases:
 * - Parsing (future)
 * - Scope Analysis
 * - Type Checking
 * 
 * Design: All errors follow the same shape for consistency
 */

/**
 * Create a standardized error object
 * @param {string} message - Error message
 * @param {Object} location - Location info from AST node (node.loc)
 * @param {string} type - Error type: 'Scope', 'Type', 'Parse', etc.
 * @param {Object} extraProps - Additional properties specific to error type
 * @returns {Object} Standardized error object
 */
function createError(message, location, type = 'Error', extraProps = {}) {
  return {
    type,
    message,
    location: normalizeLocation(location),
    ...extraProps
  };
}

/**
 * Normalize location info to consistent format
 * Handles various location object formats from parsers
 * @param {Object} location - Location object from parser or AST node
 * @returns {Object|null} Normalized location or null if missing
 */
function normalizeLocation(location) {
  if (!location) return null;
  if (location.start) {
    return { line: location.start.line, column: location.start.column };
  }
  if (location.first_line !== undefined) {
    return { line: location.first_line, column: location.first_column };
  }
  return null;
}

/**
 * Helper to create binary operation error
 * Used for all operator type errors (arithmetic, comparison, logical)
 * @param {string} operator - The operator being used
 * @param {string} leftDesc - Type description of left operand
 * @param {string} rightDesc - Type description of right operand
 * @param {string} reason - Why this operation is invalid
 * @returns {string} Formatted error message
 */
function formatBinaryOpError(operator, leftDesc, rightDesc, reason) {
  return `Operator '${operator}' cannot be applied to '${leftDesc}' and '${rightDesc}': ${reason}`;
}

function formatTypeMismatch(expected, actual, context) {
  return `Type mismatch in ${context}: cannot assign '${actual}' to '${expected}'`;
}

/**
 * Standardized error collector class
 * Used by all analysis phases (Scope, Type, etc.)
 */
class ErrorCollector {
  constructor(phaseType = 'Analysis') {
    this.phaseType = phaseType;
    this.errors = [];
  }

  /**
   * Add an error to the collection
   * @param {string} message - Error message
   * @param {Object} location - AST node location
   * @param {Object} extraProps - Additional properties
   */
  addError(message, location, extraProps = {}) {
    this.errors.push(createError(message, location, this.phaseType, extraProps));
  }

  /**
   * Check if there are any errors
   * @returns {boolean}
   */
  hasErrors() {
    return this.errors.length > 0;
  }

  /**
   * Get all collected errors
   * @returns {Array}
   */
  getErrors() {
    return this.errors;
  }

  /** Clear all errors  */
  clear() {
    this.errors = [];
  }
}

module.exports = {
  createError,
  normalizeLocation,
  formatBinaryOpError,
  formatTypeMismatch,
  ErrorCollector,
};
