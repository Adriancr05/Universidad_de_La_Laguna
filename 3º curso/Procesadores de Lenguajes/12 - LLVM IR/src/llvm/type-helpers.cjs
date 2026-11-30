// Funciones auxiliares para tipos y formatos LLVM

function dragonTypeToLLVM(dragonType) {
  if (!dragonType) return 'i32';
  if (dragonType.dimensions && dragonType.dimensions.length > 0) {
    return dragonArrayTypeToLLVM(dragonType);
  }
  switch (dragonType.baseType) {
    case 'int':    return 'i32';
    case 'float':  return 'double';
    case 'bool':   return 'i1';
    case 'char':   return 'i8*';
    default:       return 'i32';
  }
}

function dragonArrayTypeToLLVM(dragonType) {
  if (!dragonType || !dragonType.dimensions || dragonType.dimensions.length === 0) {
    return dragonTypeToLLVM(dragonType);
  }
  // Recursively build: [dim0 x [dim1 x ... baseType]]
  let base;
  switch (dragonType.baseType) {
    case 'int':   base = 'i32'; break;
    case 'float': base = 'double'; break;
    case 'bool':  base = 'i1'; break;
    case 'char':  base = 'i8*'; break;
    default:      base = 'i32';
  }
  // Build from innermost dimension outward
  let result = base;
  for (let i = dragonType.dimensions.length - 1; i >= 0; i--) {
    result = `[${dragonType.dimensions[i]} x ${result}]`;
  }
  return result;
}

function getFormatStringConst(dragonType) {
  if (!dragonType) return '@.str.i32';
  if (dragonType.baseType === 'float') return '@.str.double';
  if (dragonType.baseType === 'char')  return '@.str.char';
  if (dragonType.baseType === 'bool')  return '@.str.char'; // booleans printed as strings
  return '@.str.i32';
}

function generateModuleStub(sourceFile) {
  return `; ModuleID = '${sourceFile}'
source_filename = "${sourceFile}"

; Standard declarations
declare i32 @printf(i8*, ...)
declare i32 @sprintf(i8*, i8*, ...)
declare i8* @strcpy(i8*, i8*)
declare i8* @strcat(i8*, i8*)
declare i64 @strlen(i8*)
declare i8* @malloc(i64)
declare void @free(i8*)
declare i32 @memcmp(i8*, i8*, i64)

; LLVM polymorphic intrinsics for memory operations: LLVM encodes the chosen type variant directly in the intrinsic name.
; Address space: p0i8 : Pointer to address space 0, pointing to i8 (8-bit integer/byte)
; p = pointer0 = address space 0 (default address space) i8 = pointee type (8-bit integer) i64 : The size/length argument is 64-bit integer
declare void @llvm.memset.p0i8.i64(i8*, i8, i64, i1) ; Used to fill memory with a specific byte value, often for array initialization

; String constants for print (will be populated when needed)
@.str.i32 = private unnamed_addr constant [4 x i8] c"%d\\0A\\00", align 1
@.str.double = private unnamed_addr constant [4 x i8] c"%f\\0A\\00", align 1
@.str.char = private unnamed_addr constant [4 x i8] c"%s\\0A\\00", align 1
; String constants for sprintf (no newline)
@.str.i32.noline = private unnamed_addr constant [3 x i8] c"%d\\00", align 1
@.str.double.noline = private unnamed_addr constant [3 x i8] c"%f\\00", align 1
@.str.empty = private unnamed_addr constant [1 x i8] c"\\00", align 1

; Support for boolean string representation
@.str.false = private unnamed_addr constant [6 x i8] c"false\\00", align 1
@.str.true  = private unnamed_addr constant [5 x i8] c"true\\00", align 1

; pointer array: const char* names[] = {"false", "true"}
@.bool.names = private unnamed_addr constant [2 x i8*] [
    i8* getelementptr inbounds ([6 x i8], [6 x i8]* @.str.false, i64 0, i64 0),
    i8* getelementptr inbounds ([5 x i8], [5 x i8]* @.str.true,  i64 0, i64 0)
], align 8
`;
}

// Emits code to coerce a value to the target type if necessary
function coerceValueForStore(ctx, targetType, sourceValue, sourceType) {
  if (targetType.baseType === 'float' && sourceType && sourceType.baseType === 'int') {
    const castTmp = ctx.nextTemp();
    ctx.emit(`  ${castTmp} = sitofp i32 ${sourceValue} to double`);
    return { value: castTmp, type: { baseType: 'float', dimensions: [] } };
  }
  // bool (i1) stored into int (i32): zero-extend
  if (targetType.baseType === 'int' && sourceType && sourceType.baseType === 'bool') {
    const castTmp = ctx.nextTemp();
    ctx.emit(`  ${castTmp} = zext i1 ${sourceValue} to i32`);
    return { value: castTmp, type: { baseType: 'int', dimensions: [] } };
  }
  // int (i32) stored into bool (i1): truncate
  if (targetType.baseType === 'bool' && sourceType && sourceType.baseType === 'int') {
    const castTmp = ctx.nextTemp();
    ctx.emit(`  ${castTmp} = trunc i32 ${sourceValue} to i1`);
    return { value: castTmp, type: { baseType: 'bool', dimensions: [] } };
  }
  return { value: sourceValue, type: sourceType };
}

module.exports = {
  coerceValueForStore,
  dragonTypeToLLVM,
  dragonArrayTypeToLLVM,
  getFormatStringConst,
  generateModuleStub
};
