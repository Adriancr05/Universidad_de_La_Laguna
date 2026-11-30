const { INT, FLOAT, CHAR, isScalarNumeric } = require('./types.cjs');

/*
  promotionTable is the shared “base promotion matrix” for assignment 
  compatibility, and generic numeric result typing.
*/
const promotionTable = {
  'int->int':     true,
  'int->float':   true,
  'float->float': true,
  'bool->bool':   true,
  'char->char':   true,
};

const comparablePromotionTable = {
  'int-int':     { baseType: 'int',   dimensions: [] },
  'int-float':   { baseType: 'float', dimensions: [] },
  'float-int':   { baseType: 'float', dimensions: [] },
  'float-float': { baseType: 'float', dimensions: [] },
  'char-char':   { baseType: 'char',  dimensions: [] },
};

const additivePromotionTable = {
  'int-int':     { baseType: 'int',   dimensions: [] },
  'int-float':   { baseType: 'float', dimensions: [] },
  'float-int':   { baseType: 'float', dimensions: [] },
  'float-float': { baseType: 'float', dimensions: [] },
  'char-char':   { baseType: 'char',  dimensions: [] },
  'char-int':    { baseType: 'char',  dimensions: [] },
  'int-char':    { baseType: 'char',  dimensions: [] },
  'char-float':  { baseType: 'char',  dimensions: [] },
  'float-char':  { baseType: 'char',  dimensions: [] },
  'char-bool':   { baseType: 'char',  dimensions: [] },
  'bool-char':   { baseType: 'char',  dimensions: [] },
};

function resultType(a, b) {
  if (!a || !b) return null;
  if (!isScalarNumeric(a) || !isScalarNumeric(b)) return null;
  return (a.baseType === 'float' || b.baseType === 'float') ? FLOAT : INT;
}

function canAssign(target, source) {
  if (!target || !source) return false;
  const td = target.dimensions || [];
  const sd = source.dimensions || [];
  if (td.length !== sd.length) return false;
  for (let i = 0; i < td.length; i++) {
    if (td[i] !== sd[i]) return false;
  }
  if (td.length > 0) {
    return target.baseType === source.baseType;
  }
  return !!(promotionTable[`${source.baseType}->${target.baseType}`]);
}

function promoteComparable(left, right) {
  if (!left || !right) return null;
  return comparablePromotionTable[`${left.baseType}-${right.baseType}`] || null;
}

function promoteAdditive(left, right) {
  if (!left || !right) return null;
  return additivePromotionTable[`${left.baseType}-${right.baseType}`] || null;
}

module.exports = {
  resultType,
  canAssign,
  promoteComparable,
  promoteAdditive,

  // Tables are exported for testing purposes
  promotionTable,
  comparablePromotionTable,
  additivePromotionTable
};
