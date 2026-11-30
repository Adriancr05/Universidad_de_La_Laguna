/**
 * TYPE SYSTEM DESIGN
 * 
 * This module defines the Dragon type system with a key design principle:
 * Type EQUALITY vs. ASSIGNABILITY (see type-promotions.cjs for the complement)
 * 
 * - sameType(a, b): Strict equality - base types must match EXACTLY
 *   Used for type annotations, symbol table lookups, etc.
 * 
 * - canAssign() [in type-promotions.cjs]: Loose compatibility - allows int→float
 *   Used for assignments, comparisons, etc.
 */

// Type constants: immutable by design to prevent accidental corruption.
// These are sentinels used throughout the type checking system.
const INT = Object.freeze({ baseType: 'int', dimensions: Object.freeze([]) });
const FLOAT = Object.freeze({ baseType: 'float', dimensions: Object.freeze([]) });
const BOOL = Object.freeze({ baseType: 'bool', dimensions: Object.freeze([]) });
const CHAR = Object.freeze({ baseType: 'char', dimensions: Object.freeze([]) });
const ERROR_TYPE = Object.freeze({ baseType: 'ERROR_TYPE', dimensions: Object.freeze([]) });
const EMPTY = Object.freeze({ baseType: 'empty', dimensions: Object.freeze([]) });

/**
 * Create a type object from a baseType string and a dimensions array.
 * Not frozen (unlike the constants) because callers may need mutable objects.
 */
function makeArrayType(baseType, dimensions) {
  return { baseType, dimensions: [...dimensions] };
}

/**
 * Strict structural equality: both baseType AND every dimension must match exactly.
 * Used for type annotations, symbol-table lookups and array equality validation.
 * int ≠ float here — use canAssign() in type-promotions.cjs for widening checks.
 */
function sameType(a, b) {
  if (!a || !b) return false;
  if (a.baseType !== b.baseType) return false;
  const da = a.dimensions || [];
  const db = b.dimensions || [];
  if (da.length !== db.length) return false;
  for (let i = 0; i < da.length; i++) {
    if (da[i] !== db[i]) return false;
  }
  return true;
}

/** True for int or float, regardless of dimensions. */
function isNumeric(t) {
  return t && (t.baseType === 'int' || t.baseType === 'float');
}

/** True for scalar int or float (no array dimensions). */
function isScalarNumeric(t) {
  return isNumeric(t) && (!t.dimensions || t.dimensions.length === 0);
}

/** True when there are no array dimensions (scalar). */
function isScalar(t) {
  return t && (!t.dimensions || t.dimensions.length === 0);
}

/**
 * True for types that are valid with relational operators (<, >, <=, >=).
 * Valid: scalar int, scalar float, scalar char — each only with its own kind
 * (char↔char, numeric↔numeric).  bool and arrays are never comparable.
 */
function isComparable(t) {
  if (!t || !isScalar(t)) return false;
  return t.baseType === 'int' || t.baseType === 'float' || t.baseType === 'char';
}

function isErrorType(t) {
  return t && t.baseType === 'ERROR_TYPE';
}

/** Human-readable type string: 'int', 'float[10]', 'char[2][3]', etc. */
function typeToString(t) {
  if (!t) return 'unknown';
  const dims = (t.dimensions && t.dimensions.length > 0)
    ? t.dimensions.map(d => `[${d}]`).join('')
    : '';
  return `${t.baseType}${dims}`;
}

module.exports = {
  INT,
  FLOAT,
  BOOL,
  CHAR,
  EMPTY,
  ERROR_TYPE,
  sameType,
  makeArrayType,
  isNumeric,
  isScalarNumeric,
  isScalar,
  isComparable,
  isErrorType,
  typeToString
};
