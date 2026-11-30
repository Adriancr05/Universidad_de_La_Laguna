// Helpers para emitir instrucciones LLVM IR comunes y evitar duplicación

function isCharScalar(type) {
  return type && type.baseType === 'char' && (!type.dimensions || type.dimensions.length === 0);
}

function emitStrcpy(ctx, dest, src) {
  const tmp = ctx.nextTemp();
  ctx.emit(`  ${tmp} = call i8* @strcpy(i8* ${dest}, i8* ${src})`);
  return tmp;
}

function emitStrcat(ctx, dest, src) {
  const tmp = ctx.nextTemp();
  ctx.emit(`  ${tmp} = call i8* @strcat(i8* ${dest}, i8* ${src})`);
  return tmp;
}

function emitMalloc(ctx, size) {
  const tmp = ctx.nextTemp();
  ctx.emit(`  ${tmp} = call i8* @malloc(i64 ${size})`);
  return tmp;
}

function emitStrlen(ctx, ptr) {
  const tmp = ctx.nextTemp();
  ctx.emit(`  ${tmp} = call i64 @strlen(i8* ${ptr})`);
  return tmp;
}

function emitGEPString(ctx, globalName, len) {
  const tmp = ctx.nextTemp();
  ctx.emit(`  ${tmp} = getelementptr inbounds [${len} x i8], [${len} x i8]* ${globalName}, i64 0, i64 0`);
  return tmp;
}

function emitPrintf(ctx, fmtPtr, value, valueType) {
  const tmp = ctx.nextTemp();
  ctx.emit(`  ${tmp} = call i32 (i8*, ...) @printf(i8* ${fmtPtr}, ${valueType} ${value})`);
  return tmp;
}

module.exports = {
  isCharScalar,
  emitStrcpy,
  emitStrcat,
  emitMalloc,
  emitStrlen,
  emitGEPString,
  emitPrintf,
};
