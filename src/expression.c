#define CAML_NAME_SPACE
#include <caml/mlvalues.h>
#include <caml/fail.h>
#include <caml/memory.h>
#include <caml/alloc.h>

#include "binaryen-c.h"
#include "ocaml_helpers.h"

CAMLprim value
caml_binaryen_expression_get_id(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  CAMLreturn(Val_int(BinaryenExpressionGetId(expr)));
}

CAMLprim value
caml_binaryen_null_expression(value unit) {
  CAMLparam1(unit);
  CAMLreturn(alloc_BinaryenExpressionRef(NULL));
}

CAMLprim value
caml_binaryen_block(value _module, value _name, value _children, value _ty) {
  CAMLparam4(_module, _name, _children, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char *name;
  if (Is_none(_name)) {
    name = NULL;
  } else {
    name = Safe_String_val(Some_val(_name));
  }
  _children = array_of_list(_children);
  int childLen = array_length(_children);
  BinaryenExpressionRef children[childLen];
  for (int i = 0; i < childLen; i++) {
    children[i] = BinaryenExpressionRef_val(Field(_children, i));
  }
  BinaryenType ty = BinaryenType_val(_ty);
  BinaryenExpressionRef block = BinaryenBlock(module, name, children, childLen, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(block));
}

CAMLprim value
caml_binaryen_if(value _module, value _cond, value _tru, value _fals) {
  CAMLparam4(_module, _cond, _tru, _fals);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef cond = BinaryenExpressionRef_val(_cond);
  BinaryenExpressionRef tru = BinaryenExpressionRef_val(_tru);
  BinaryenExpressionRef fals = BinaryenExpressionRef_val(_fals);
  BinaryenExpressionRef exp = BinaryenIf(module, cond, tru, fals);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_loop(value _module, value _name, value _body) {
  CAMLparam3(_module, _name, _body);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef body = BinaryenExpressionRef_val(_body);
  BinaryenExpressionRef exp = BinaryenLoop(module, name, body);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_break(value _module, value _name, value _cond, value _res) {
  CAMLparam4(_module, _name, _cond, _res);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef cond = BinaryenExpressionRef_val(_cond);
  BinaryenExpressionRef res = BinaryenExpressionRef_val(_res);
  BinaryenExpressionRef exp = BinaryenBreak(module, name, cond, res);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_switch(value _module, value _names, value _defaultName, value _cond, value _val) {
  CAMLparam5(_module, _names, _defaultName, _cond, _val);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  _names = array_of_list(_names);
  int namesLen = array_length(_names);
  const char* names[namesLen];
  for (int i = 0; i < namesLen; i++) {
    names[i] = Safe_String_val(Field(_names, i));
  }
  char* defaultName = Safe_String_val(_defaultName);
  BinaryenExpressionRef cond = BinaryenExpressionRef_val(_cond);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_val);
  BinaryenExpressionRef exp = BinaryenSwitch(module, names, namesLen, defaultName, cond, val);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_call(value _module, value _name, value _params, value _retty) {
  CAMLparam4(_module, _name, _params, _retty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  _params = array_of_list(_params);
  int paramsLen = array_length(_params);
  BinaryenExpressionRef params[paramsLen];
  for (int i = 0; i < paramsLen; i++) {
    params[i] = BinaryenExpressionRef_val(Field(_params, i));
  }
  BinaryenType retty = BinaryenType_val(_retty);
  BinaryenExpressionRef exp = BinaryenCall(module, name, params, paramsLen, retty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_call_indirect(value _module, value _table, value _target, value _params, value _paramsty, value _retty) {
  CAMLparam5(_module, _table, _target, _params, _paramsty);
  CAMLxparam1(_retty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* table = Safe_String_val(_table);
  BinaryenExpressionRef target = BinaryenExpressionRef_val(_target);
  _params = array_of_list(_params);
  int paramsLen = array_length(_params);
  BinaryenExpressionRef params[paramsLen];
  for (int i = 0; i < paramsLen; i++) {
    params[i] = BinaryenExpressionRef_val(Field(_params, i));
  }
  BinaryenType paramsty = BinaryenType_val(_paramsty);
  BinaryenType retty = BinaryenType_val(_retty);
  BinaryenExpressionRef exp = BinaryenCallIndirect(module, table, target, params, paramsLen, paramsty, retty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}
CAMLprim value
caml_binaryen_call_indirect__bytecode(value * argv) {
  return caml_binaryen_call_indirect(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

CAMLprim value
caml_binaryen_call_ref(value _module, value _target, value _params, value _ty) {
  CAMLparam4(_module, _target, _params, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef target = BinaryenExpressionRef_val(_target);
  _params = array_of_list(_params);
  int paramsLen = array_length(_params);
  BinaryenExpressionRef params[paramsLen];
  for (int i = 0; i < paramsLen; i++) {
    params[i] = BinaryenExpressionRef_val(Field(_params, i));
  }
  BinaryenType ty = BinaryenType_val(_ty);
  BinaryenExpressionRef exp = BinaryenCallRef(module, target, params, paramsLen, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_return_call_ref(value _module, value _target, value _params, value _ty) {
  CAMLparam4(_module, _target, _params, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef target = BinaryenExpressionRef_val(_target);
  _params = array_of_list(_params);
  int paramsLen = array_length(_params);
  BinaryenExpressionRef params[paramsLen];
  for (int i = 0; i < paramsLen; i++) {
    params[i] = BinaryenExpressionRef_val(Field(_params, i));
  }
  BinaryenType ty = BinaryenType_val(_ty);
  BinaryenExpressionRef exp = BinaryenReturnCallRef(module, target, params, paramsLen, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_return_call(value _module, value _name, value _params, value _retty) {
  CAMLparam4(_module, _name, _params, _retty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  _params = array_of_list(_params);
  int paramsLen = array_length(_params);
  BinaryenExpressionRef params[paramsLen];
  for (int i = 0; i < paramsLen; i++) {
    params[i] = BinaryenExpressionRef_val(Field(_params, i));
  }
  BinaryenType retty = BinaryenType_val(_retty);
  BinaryenExpressionRef exp = BinaryenReturnCall(module, name, params, paramsLen, retty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_return_call_indirect(value _module, value _table, value _target, value _params, value _paramsty, value _retty) {
  CAMLparam5(_module, _table, _target, _params, _paramsty);
  CAMLxparam1(_retty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* table = Safe_String_val(_table);
  BinaryenExpressionRef target = BinaryenExpressionRef_val(_target);
  _params = array_of_list(_params);
  int paramsLen = array_length(_params);
  BinaryenExpressionRef params[paramsLen];
  for (int i = 0; i < paramsLen; i++) {
    params[i] = BinaryenExpressionRef_val(Field(_params, i));
  }
  BinaryenType paramsty = BinaryenType_val(_paramsty);
  BinaryenType retty = BinaryenType_val(_retty);
  BinaryenExpressionRef exp = BinaryenReturnCallIndirect(module, table, target, params, paramsLen, paramsty, retty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}
CAMLprim value
caml_binaryen_return_call_indirect__bytecode(value * argv) {
  return caml_binaryen_return_call_indirect(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

CAMLprim value
caml_binaryen_local_get(value _module, value _slot, value _ty) {
  CAMLparam3(_module, _slot, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  int slot = Int_val(_slot);
  BinaryenType ty = BinaryenType_val(_ty);
  BinaryenExpressionRef exp = BinaryenLocalGet(module, slot, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_local_set(value _module, value _slot, value _val) {
  CAMLparam3(_module, _slot, _val);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  int slot = Int_val(_slot);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_val);
  BinaryenExpressionRef exp = BinaryenLocalSet(module, slot, val);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_local_tee(value _module, value _slot, value _val, value _ty) {
  CAMLparam4(_module, _slot, _val, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  int slot = Int_val(_slot);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_val);
  BinaryenType ty = BinaryenType_val(_ty);
  BinaryenExpressionRef exp = BinaryenLocalTee(module, slot, val, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_global_get(value _module, value _name, value _ty) {
  CAMLparam3(_module, _name, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenType ty = BinaryenType_val(_ty);
  BinaryenExpressionRef exp = BinaryenGlobalGet(module, name, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_global_set(value _module, value _name, value _val) {
  CAMLparam3(_module, _name, _val);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_val);
  BinaryenExpressionRef exp = BinaryenGlobalSet(module, name, val);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_load(value _module, value _bytes, value _signed_, value _offset, value _align, value _ty, value _ptr, value _memoryName) {
  CAMLparam5(_module, _bytes, _signed_, _offset, _align);
  CAMLxparam3(_ty, _ptr, _memoryName);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  int bytes = Int_val(_bytes);
  int8_t signed_ = Bool_val(_signed_);
  int offset = Int_val(_offset);
  int align = Int_val(_align);
  BinaryenType ty = BinaryenType_val(_ty);
  BinaryenExpressionRef ptr = BinaryenExpressionRef_val(_ptr);
  char* memoryName = Safe_String_val(_memoryName);
  BinaryenExpressionRef exp = BinaryenLoad(module, bytes, signed_, offset, align, ty, ptr, memoryName);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}
CAMLprim value
caml_binaryen_load__bytecode(value * argv) {
  return caml_binaryen_load(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7]);
}

CAMLprim value
caml_binaryen_store(value _module, value _bytes, value _offset, value _align, value _ptr, value _val, value _ty, value _memoryName) {
  CAMLparam5(_module, _bytes, _offset, _align, _ptr);
  CAMLxparam3(_val, _ty, _memoryName);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  int bytes = Int_val(_bytes);
  int offset = Int_val(_offset);
  int align = Int_val(_align);
  BinaryenExpressionRef ptr = BinaryenExpressionRef_val(_ptr);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_val);
  BinaryenType ty = BinaryenType_val(_ty);
  char* memoryName = Safe_String_val(_memoryName);
  BinaryenExpressionRef exp = BinaryenStore(module, bytes, offset, align, ptr, val, ty, memoryName);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}
CAMLprim value
caml_binaryen_store__bytecode(value * argv) {
  return caml_binaryen_store(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7]);
}

CAMLprim value
caml_binaryen_const(value _module, value _lit) {
  CAMLparam2(_module, _lit);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  struct BinaryenLiteral lit = BinaryenLiteral_val(_lit);
  BinaryenExpressionRef exp = BinaryenConst(module, lit);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_unary(value _module, value _op, value _p) {
  CAMLparam3(_module, _op, _p);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  BinaryenExpressionRef p = BinaryenExpressionRef_val(_p);
  BinaryenExpressionRef exp = BinaryenUnary(module, op, p);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_binary(value _module, value _op, value _p1, value _p2) {
  CAMLparam4(_module, _op, _p1, _p2);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  BinaryenExpressionRef p1 = BinaryenExpressionRef_val(_p1);
  BinaryenExpressionRef p2 = BinaryenExpressionRef_val(_p2);
  BinaryenExpressionRef exp = BinaryenBinary(module, op, p1, p2);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_select(value _module, value _cond, value _tru, value _fals) {
  CAMLparam4(_module, _cond, _tru, _fals);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef cond = BinaryenExpressionRef_val(_cond);
  BinaryenExpressionRef tru = BinaryenExpressionRef_val(_tru);
  BinaryenExpressionRef fals = BinaryenExpressionRef_val(_fals);
  BinaryenExpressionRef exp = BinaryenSelect(module, cond, tru, fals);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_drop(value _module, value _p1) {
  CAMLparam2(_module, _p1);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef p1 = BinaryenExpressionRef_val(_p1);
  BinaryenExpressionRef exp = BinaryenDrop(module, p1);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_return(value _module, value _p1) {
  CAMLparam2(_module, _p1);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef p1 = BinaryenExpressionRef_val(_p1);
  BinaryenExpressionRef exp = BinaryenReturn(module, p1);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_memory_size(value _module, value _memoryName, value _memoryIs64) {
  CAMLparam3(_module, _memoryName, _memoryIs64);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* memoryName = Safe_String_val(_memoryName);
  bool memoryIs64 = Bool_val(_memoryIs64);
  BinaryenExpressionRef exp = BinaryenMemorySize(module, memoryName, memoryIs64);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_memory_grow(value _module, value _delta, value _memoryName, value _memoryIs64) {
  CAMLparam4(_module, _delta, _memoryName, _memoryIs64);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef delta = BinaryenExpressionRef_val(_delta);
  char* memoryName = Safe_String_val(_memoryName);
  bool memoryIs64 = Bool_val(_memoryIs64);
  BinaryenExpressionRef exp = BinaryenMemoryGrow(module, delta, memoryName, memoryIs64);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_nop(value _module) {
  CAMLparam1(_module);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef exp = BinaryenNop(module);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_unreachable(value _module) {
  CAMLparam1(_module);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef exp = BinaryenUnreachable(module);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_simd_extract(value _module, value _op, value _vec, value _index) {
  CAMLparam4(_module, _op, _vec, _index);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  BinaryenExpressionRef vec = BinaryenExpressionRef_val(_vec);
  uint8_t index = Int_val(_index);
  BinaryenExpressionRef exp = BinaryenSIMDExtract(module, op, vec, index);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_simd_replace(value _module, value _op, value _vec, value _index, value _val) {
  CAMLparam5(_module, _op, _vec, _index, _val);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  BinaryenExpressionRef vec = BinaryenExpressionRef_val(_vec);
  uint8_t index = Int_val(_index);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_val);
  BinaryenExpressionRef exp = BinaryenSIMDReplace(module, op, vec, index, val);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_simd_shuffle(value _module, value _left, value _right, value _mask) {
  CAMLparam4(_module, _left, _right, _mask);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef left = BinaryenExpressionRef_val(_left);
  BinaryenExpressionRef right = BinaryenExpressionRef_val(_right);
  uint8_t mask[16];
  for (int i = 0; i < 16; i++) {
    mask[i] = Int_val(Field(_mask, i));
  }
  BinaryenExpressionRef exp = BinaryenSIMDShuffle(module, left, right, mask);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_simd_ternary(value _module, value _op, value _a, value _b, value _c) {
  CAMLparam5(_module, _op, _a, _b, _c);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  BinaryenExpressionRef a = BinaryenExpressionRef_val(_a);
  BinaryenExpressionRef b = BinaryenExpressionRef_val(_b);
  BinaryenExpressionRef c = BinaryenExpressionRef_val(_c);
  BinaryenExpressionRef exp = BinaryenSIMDTernary(module, op, a, b, c);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_simd_shift(value _module, value _op, value _vec, value _shift) {
  CAMLparam4(_module, _op, _vec, _shift);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  BinaryenExpressionRef vec = BinaryenExpressionRef_val(_vec);
  BinaryenExpressionRef shift = BinaryenExpressionRef_val(_shift);
  BinaryenExpressionRef exp = BinaryenSIMDShift(module, op, vec, shift);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_simd_load(value _module, value _op, value _offset, value _align, value _ptr, value _memoryName) {
  CAMLparam5(_module, _op, _offset, _align, _ptr);
  CAMLxparam1(_memoryName);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  uint32_t offset = Int_val(_offset);
  uint32_t align = Int_val(_align);
  BinaryenExpressionRef ptr = BinaryenExpressionRef_val(_ptr);
  char* memoryName = Safe_String_val(_memoryName);
  BinaryenExpressionRef exp = BinaryenSIMDLoad(module, op, offset, align, ptr, memoryName);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}
CAMLprim value
caml_binaryen_simd_load__bytecode(value * argv) {
  return caml_binaryen_simd_load(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

CAMLprim value
caml_binaryen_simd_load_store_lane(value _module, value _op, value _offset, value _align, value _index, value _ptr, value _vec, value _memoryName) {
  CAMLparam5(_module, _op, _offset, _align, _index);
  CAMLxparam3(_ptr, _vec, _memoryName);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  uint32_t offset = Int_val(_offset);
  uint32_t align = Int_val(_align);
  uint8_t index = Int_val(_index);
  BinaryenExpressionRef ptr = BinaryenExpressionRef_val(_ptr);
  BinaryenExpressionRef vec = BinaryenExpressionRef_val(_vec);
  char* memoryName = Safe_String_val(_memoryName);
  BinaryenExpressionRef exp = BinaryenSIMDLoadStoreLane(module, op, offset, align, index, ptr, vec, memoryName);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}
CAMLprim value
caml_binaryen_simd_load_store_lane__bytecode(value * argv) {
  return caml_binaryen_simd_load_store_lane(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7]);
}

CAMLprim value
caml_binaryen_memory_init(value _module, value _segment, value _dest, value _offset, value _size, value _memoryName) {
  CAMLparam5(_module, _segment, _dest, _offset, _size);
  CAMLxparam1(_memoryName);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* segment = Safe_String_val(_segment);
  BinaryenExpressionRef dest = BinaryenExpressionRef_val(_dest);
  BinaryenExpressionRef offset = BinaryenExpressionRef_val(_offset);
  BinaryenExpressionRef size = BinaryenExpressionRef_val(_size);
  char* memoryName = Safe_String_val(_memoryName);
  BinaryenExpressionRef exp = BinaryenMemoryInit(module, segment, dest, offset, size, memoryName);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}
CAMLprim value
caml_binaryen_memory_init__bytecode(value * argv) {
  return caml_binaryen_memory_init(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

CAMLprim value
caml_binaryen_data_drop(value _module, value _segment) {
  CAMLparam2(_module, _segment);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* segment = Safe_String_val(_segment);
  BinaryenExpressionRef exp = BinaryenDataDrop(module, segment);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_memory_copy(value _module, value _dest, value _source, value _size, value _destMemory, value _sourceMemory) {
  CAMLparam5(_module, _dest, _source, _size, _destMemory);
  CAMLxparam1(_sourceMemory);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef dest = BinaryenExpressionRef_val(_dest);
  BinaryenExpressionRef source = BinaryenExpressionRef_val(_source);
  BinaryenExpressionRef size = BinaryenExpressionRef_val(_size);
  char* destMemory = Safe_String_val(_destMemory);
  char* sourceMemory = Safe_String_val(_sourceMemory);
  BinaryenExpressionRef exp = BinaryenMemoryCopy(module, dest, source, size, destMemory, sourceMemory);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}
CAMLprim value
caml_binaryen_memory_copy__bytecode(value * argv) {
  return caml_binaryen_memory_copy(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

CAMLprim value
caml_binaryen_memory_fill(value _module, value _dest, value _val, value _size, value _memoryName) {
  CAMLparam5(_module, _dest, _val, _size, _memoryName);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef dest = BinaryenExpressionRef_val(_dest);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_val);
  BinaryenExpressionRef size = BinaryenExpressionRef_val(_size);
  char* memoryName = Safe_String_val(_memoryName);
  BinaryenExpressionRef exp = BinaryenMemoryFill(module, dest, val, size, memoryName);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_tuple_make(value _module, value _operands) {
  CAMLparam2(_module, _operands);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  _operands = array_of_list(_operands);
  int operandsLen = array_length(_operands);
  BinaryenExpressionRef operands[operandsLen];
  for (int i = 0; i < operandsLen; i++) {
    operands[i] = BinaryenExpressionRef_val(Field(_operands, i));
  }
  BinaryenExpressionRef exp = BinaryenTupleMake(module, operands, operandsLen);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_tuple_extract(value _module, value _tuple, value _index) {
  CAMLparam3(_module, _tuple, _index);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef tuple = BinaryenExpressionRef_val(_tuple);
  int index = Int_val(_index);
  BinaryenExpressionRef exp = BinaryenTupleExtract(module, tuple, index);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_pop(value _module, value _ty) {
  CAMLparam2(_module, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenType ty = BinaryenType_val(_ty);
  BinaryenExpressionRef exp = BinaryenPop(module, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_ref_i31(value _module, value _val) {
  CAMLparam2(_module, _val);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_val);
  BinaryenExpressionRef exp = BinaryenRefI31(module, val);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_i31_get(value _module, value _val, value _signed) {
  CAMLparam3(_module, _val, _signed);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_val);
  bool isSigned = Bool_val(_signed);
  BinaryenExpressionRef exp = BinaryenI31Get(module, val, isSigned);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_ref_test(value _module, value _ref, value _castType) {
  CAMLparam3(_module, _ref, _castType);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenType castType = BinaryenType_val(_castType);
  BinaryenExpressionRef exp = BinaryenRefTest(module, ref, castType);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_ref_cast(value _module, value _ref, value _castType) {
  CAMLparam3(_module, _ref, _castType);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenType castType = BinaryenType_val(_castType);
  BinaryenExpressionRef exp = BinaryenRefCast(module, ref, castType);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_br_on(value _module, value _op, value _name, value _ref, value _castType) {
  CAMLparam5(_module, _op, _name, _ref, _castType);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenType castType = BinaryenType_val(_castType);
  BinaryenExpressionRef exp = BinaryenBrOn(module, op, name, ref, castType);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_expression_id_invalid(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenInvalidId()));
}

CAMLprim value
caml_binaryen_expression_id_nop(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenNopId()));
}
CAMLprim value
caml_binaryen_expression_id_block(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenBlockId()));
}
CAMLprim value
caml_binaryen_expression_id_if(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenIfId()));
}
CAMLprim value
caml_binaryen_expression_id_loop(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenLoopId()));
}
CAMLprim value
caml_binaryen_expression_id_break(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenBreakId()));
}
CAMLprim value
caml_binaryen_expression_id_switch(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenSwitchId()));
}
CAMLprim value
caml_binaryen_expression_id_call(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenCallId()));
}
CAMLprim value
caml_binaryen_expression_id_call_indirect(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenCallIndirectId()));
}
CAMLprim value
caml_binaryen_expression_id_local_get(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenLocalGetId()));
}
CAMLprim value
caml_binaryen_expression_id_local_set(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenLocalSetId()));
}
CAMLprim value
caml_binaryen_expression_id_global_get(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenGlobalGetId()));
}
CAMLprim value
caml_binaryen_expression_id_global_set(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenGlobalSetId()));
}
CAMLprim value
caml_binaryen_expression_id_load(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenLoadId()));
}
CAMLprim value
caml_binaryen_expression_id_store(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenStoreId()));
}
CAMLprim value
caml_binaryen_expression_id_atomic_rmw(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenAtomicRMWId()));
}
CAMLprim value
caml_binaryen_expression_id_atomic_cmpxchg(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenAtomicCmpxchgId()));
}
CAMLprim value
caml_binaryen_expression_id_atomic_wait(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenAtomicWaitId()));
}
CAMLprim value
caml_binaryen_expression_id_atomic_notify(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenAtomicNotifyId()));
}
CAMLprim value
caml_binaryen_expression_id_atomic_fence(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenAtomicFenceId()));
}
CAMLprim value
caml_binaryen_expression_id_simd_extract(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenSIMDExtractId()));
}
CAMLprim value
caml_binaryen_expression_id_simd_replace(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenSIMDReplaceId()));
}
CAMLprim value
caml_binaryen_expression_id_simd_shuffle(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenSIMDShuffleId()));
}
CAMLprim value
caml_binaryen_expression_id_simd_ternary(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenSIMDTernaryId()));
}
CAMLprim value
caml_binaryen_expression_id_simd_shift(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenSIMDShiftId()));
}
CAMLprim value
caml_binaryen_expression_id_simd_load(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenSIMDLoadId()));
}
CAMLprim value
caml_binaryen_expression_id_simd_load_store_lane(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenSIMDLoadStoreLaneId()));
}
CAMLprim value
caml_binaryen_expression_id_memory_init(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenMemoryInitId()));
}
CAMLprim value
caml_binaryen_expression_id_data_drop(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenDataDropId()));
}
CAMLprim value
caml_binaryen_expression_id_memory_copy(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenMemoryCopyId()));
}
CAMLprim value
caml_binaryen_expression_id_memory_fill(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenMemoryFillId()));
}
CAMLprim value
caml_binaryen_expression_id_const(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenConstId()));
}
CAMLprim value
caml_binaryen_expression_id_unary(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenUnaryId()));
}
CAMLprim value
caml_binaryen_expression_id_binary(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenBinaryId()));
}
CAMLprim value
caml_binaryen_expression_id_select(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenSelectId()));
}
CAMLprim value
caml_binaryen_expression_id_drop(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenDropId()));
}
CAMLprim value
caml_binaryen_expression_id_return(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenReturnId()));
}
CAMLprim value
caml_binaryen_expression_id_memory_size(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenMemorySizeId()));
}
CAMLprim value
caml_binaryen_expression_id_memory_grow(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenMemoryGrowId()));
}
CAMLprim value
caml_binaryen_expression_id_unreachable(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenUnreachableId()));
}
CAMLprim value
caml_binaryen_expression_id_pop(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenPopId()));
}
CAMLprim value
caml_binaryen_expression_id_ref_null(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenRefNullId()));
}
CAMLprim value
caml_binaryen_expression_id_ref_is_null(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenRefIsNullId()));
}
CAMLprim value
caml_binaryen_expression_id_ref_as(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenRefAsId()));
}
CAMLprim value
caml_binaryen_expression_id_ref_func(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenRefFuncId()));
}
CAMLprim value
caml_binaryen_expression_id_ref_eq(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenRefEqId()));
}
CAMLprim value
caml_binaryen_expression_id_try(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenTryId()));
}
CAMLprim value
caml_binaryen_expression_id_throw(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenThrowId()));
}
CAMLprim value
caml_binaryen_expression_id_rethrow(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenRethrowId()));
}
CAMLprim value
caml_binaryen_expression_id_try_table(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenTryTableId()));
}
CAMLprim value
caml_binaryen_expression_id_throw_ref(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenThrowRefId()));
}
CAMLprim value
caml_binaryen_expression_id_tuple_make(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenTupleMakeId()));
}
CAMLprim value
caml_binaryen_expression_id_tuple_extract(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenTupleExtractId()));
}
CAMLprim value
caml_binaryen_expression_id_ref_i31(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenRefI31Id()));
}
CAMLprim value
caml_binaryen_expression_id_i31_get(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenI31GetId()));
}
CAMLprim value
caml_binaryen_expression_id_call_ref(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenCallRefId()));
}
CAMLprim value
caml_binaryen_expression_id_ref_test(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenRefTestId()));
}
CAMLprim value
caml_binaryen_expression_id_ref_cast(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenRefCastId()));
}
CAMLprim value
caml_binaryen_expression_id_br_on(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenBrOnId()));
}
CAMLprim value
caml_binaryen_expression_id_struct_new(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenStructNewId()));
}
CAMLprim value
caml_binaryen_expression_id_struct_get(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenStructGetId()));
}
CAMLprim value
caml_binaryen_expression_id_struct_set(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenStructSetId()));
}
CAMLprim value
caml_binaryen_expression_id_array_new(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenArrayNewId()));
}
CAMLprim value
caml_binaryen_expression_id_array_get(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenArrayGetId()));
}
CAMLprim value
caml_binaryen_expression_id_array_set(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenArraySetId()));
}
CAMLprim value
caml_binaryen_expression_id_array_len(value unit) {
  CAMLparam1(unit);
  CAMLreturn(Val_int(BinaryenArrayLenId()));
}

// Expression operations

CAMLprim value
caml_binaryen_expression_print(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionPrint(exp);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_expression_finalize(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionFinalize(exp);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_expression_copy(value _exp, value _module) {
  CAMLparam1(_exp);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef exp = BinaryenExpressionCopy(BinaryenExpressionRef_val(_exp), module);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

// Block operations

CAMLprim value
caml_binaryen_block_get_name(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenBlockGetName(exp);
  if (name == NULL) {
    CAMLreturn(Val_none);
  } else {
    CAMLreturn(caml_alloc_some(caml_copy_string(name)));
  }
}

CAMLprim value
caml_binaryen_block_set_name(value _exp, value _name) {
  CAMLparam2(_exp, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* name = Safe_String_val(_name);
  BinaryenBlockSetName(exp, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_block_get_num_children(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(Val_int(BinaryenBlockGetNumChildren(exp)));
}

CAMLprim value
caml_binaryen_block_get_child_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenBlockGetChildAt(exp, index)));
}

CAMLprim value
caml_binaryen_block_set_child_at(value _exp, value _index, value _child) {
  CAMLparam3(_exp, _index, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  BinaryenBlockSetChildAt(exp, index, child);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_block_append_child(value _exp, value _child) {
  CAMLparam2(_exp, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  CAMLreturn(Val_int(BinaryenBlockAppendChild(exp, child)));
}

CAMLprim value
caml_binaryen_block_insert_child_at(value _exp, value _index, value _child) {
  CAMLparam3(_exp, _index, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  BinaryenBlockInsertChildAt(exp, index, child);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_block_remove_child_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenBlockRemoveChildAt(exp, index)));
}

// If operations

CAMLprim value
caml_binaryen_if_get_condition(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenIfGetCondition(exp)));
}

CAMLprim value
caml_binaryen_if_set_condition(value _exp, value _cond) {
  CAMLparam2(_exp, _cond);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef cond = BinaryenExpressionRef_val(_cond);
  BinaryenIfSetCondition(exp, cond);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_if_get_if_true(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenIfGetIfTrue(exp)));
}

CAMLprim value
caml_binaryen_if_set_if_true(value _exp, value _child) {
  CAMLparam2(_exp, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  BinaryenIfSetIfTrue(exp, child);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_if_get_if_false(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef ifFalse = BinaryenIfGetIfFalse(exp);
  if (ifFalse == NULL) {
    CAMLreturn(Val_none);
  } else {
    CAMLreturn(caml_alloc_some(alloc_BinaryenExpressionRef(ifFalse)));
  }
}

CAMLprim value
caml_binaryen_if_set_if_false(value _exp, value _child) {
  CAMLparam2(_exp, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  BinaryenIfSetIfFalse(exp, child);
  CAMLreturn(Val_unit);
}

// Loop operations

CAMLprim value
caml_binaryen_loop_get_name(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenLoopGetName(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_loop_set_name(value _exp, value _name) {
  CAMLparam2(_exp, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* name = Safe_String_val(_name);
  BinaryenLoopSetName(exp, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_loop_get_body(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenLoopGetBody(exp)));
}

CAMLprim value
caml_binaryen_loop_set_body(value _exp, value _child) {
  CAMLparam2(_exp, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  BinaryenLoopSetBody(exp, child);
  CAMLreturn(Val_unit);
}

// Break operations

CAMLprim value
caml_binaryen_break_get_name(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenBreakGetName(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_break_set_name(value _exp, value _name) {
  CAMLparam2(_exp, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* name = Safe_String_val(_name);
  BinaryenBreakSetName(exp, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_break_get_condition(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef cond = BinaryenBreakGetCondition(exp);
  if (cond == NULL) {
    CAMLreturn(Val_none);
  } else {
    CAMLreturn(caml_alloc_some(alloc_BinaryenExpressionRef(cond)));
  }
}

CAMLprim value
caml_binaryen_break_set_condition(value _exp, value _child) {
  CAMLparam2(_exp, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  BinaryenBreakSetCondition(exp, child);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_break_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenBreakGetValue(exp);
  if (val == NULL) {
    CAMLreturn(Val_none);
  } else {
    CAMLreturn(caml_alloc_some(alloc_BinaryenExpressionRef(val)));
  }
}

CAMLprim value
caml_binaryen_break_set_value(value _exp, value _child) {
  CAMLparam2(_exp, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  BinaryenBreakSetValue(exp, child);
  CAMLreturn(Val_unit);
}

// Switch operations

CAMLprim value
caml_binaryen_switch_get_num_names(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(Val_int(BinaryenSwitchGetNumNames(exp)));
}

CAMLprim value
caml_binaryen_switch_get_name_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  const char* name = BinaryenSwitchGetNameAt(exp, index);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_switch_set_name_at(value _exp, value _index, value _name) {
  CAMLparam3(_exp, _index, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  char* name = Safe_String_val(_name);
  BinaryenSwitchSetNameAt(exp, index, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_switch_append_name(value _exp, value _name) {
  CAMLparam2(_exp, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* name = Safe_String_val(_name);
  CAMLreturn(Val_int(BinaryenSwitchAppendName(exp, name)));
}

CAMLprim value
caml_binaryen_switch_insert_name_at(value _exp, value _index, value _name) {
  CAMLparam3(_exp, _index, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  char* name = Safe_String_val(_name);
  BinaryenSwitchInsertNameAt(exp, index, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_switch_remove_name_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  const char* name = BinaryenSwitchRemoveNameAt(exp, index);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_switch_get_default_name(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenSwitchGetDefaultName(exp);
  if (name == NULL) {
    CAMLreturn(Val_none);
  }
  CAMLreturn(caml_alloc_some(caml_copy_string(name)));
}

CAMLprim value
caml_binaryen_switch_set_default_name(value _exp, value _name) {
  CAMLparam2(_exp, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* name = Safe_String_val(_name);
  BinaryenSwitchSetDefaultName(exp, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_switch_get_condition(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenSwitchGetCondition(exp)));
}

CAMLprim value
caml_binaryen_switch_set_condition(value _exp, value _child) {
  CAMLparam2(_exp, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  BinaryenSwitchSetCondition(exp, child);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_switch_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenSwitchGetValue(exp);
  if (val == NULL) {
    CAMLreturn(Val_none);
  } else {
    CAMLreturn(caml_alloc_some(alloc_BinaryenExpressionRef(val)));
  }
}

CAMLprim value
caml_binaryen_switch_set_value(value _exp, value _child) {
  CAMLparam2(_exp, _child);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef child = BinaryenExpressionRef_val(_child);
  BinaryenSwitchSetValue(exp, child);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_get_target(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenCallGetTarget(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_call_set_target(value _exp, value _name) {
  CAMLparam2(_exp, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* name = Safe_String_val(_name);
  BinaryenCallSetTarget(exp, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_get_num_operands(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(Val_int(BinaryenCallGetNumOperands(exp)));
}

CAMLprim value
caml_binaryen_call_get_operand_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenCallGetOperandAt(exp, index)));
}

CAMLprim value
caml_binaryen_call_set_operand_at(value _exp, value _index, value _operand) {
  CAMLparam3(_exp, _index, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  BinaryenCallSetOperandAt(exp, index, operand);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_append_operand(value _exp, value _operand) {
  CAMLparam2(_exp, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  CAMLreturn(Val_int(BinaryenCallAppendOperand(exp, operand)));
}

CAMLprim value
caml_binaryen_call_insert_operand_at(value _exp, value _index, value _operand) {
  CAMLparam3(_exp, _index, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  BinaryenCallInsertOperandAt(exp, index, operand);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_remove_operand_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenCallRemoveOperandAt(exp, index)));
}

CAMLprim value
caml_binaryen_call_is_return(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(Val_bool(BinaryenCallIsReturn(exp)));
}

CAMLprim value
caml_binaryen_call_set_return(value _exp, value _isReturn) {
  CAMLparam2(_exp, _isReturn);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  int isReturn = Bool_val(_isReturn);
  BinaryenCallSetReturn(exp, isReturn);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_indirect_get_target(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenCallIndirectGetTarget(exp)));
}

CAMLprim value
caml_binaryen_call_indirect_set_target(value _exp, value _target) {
  CAMLparam2(_exp, _target);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef target = BinaryenExpressionRef_val(_target);
  BinaryenCallIndirectSetTarget(exp, target);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_indirect_get_table(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenCallIndirectGetTable(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_call_indirect_set_table(value _exp, value _name) {
  CAMLparam2(_exp, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* name = Safe_String_val(_name);
  BinaryenCallIndirectSetTable(exp, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_indirect_get_num_operands(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(Val_int(BinaryenCallIndirectGetNumOperands(exp)));
}

CAMLprim value
caml_binaryen_call_indirect_get_operand_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenCallIndirectGetOperandAt(exp, index)));
}

CAMLprim value
caml_binaryen_call_indirect_set_operand_at(value _exp, value _index, value _operand) {
  CAMLparam3(_exp, _index, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  BinaryenCallIndirectSetOperandAt(exp, index, operand);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_indirect_append_operand(value _exp, value _operand) {
  CAMLparam2(_exp, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  CAMLreturn(Val_int(BinaryenCallIndirectAppendOperand(exp, operand)));
}

CAMLprim value
caml_binaryen_call_indirect_insert_operand_at(value _exp, value _index, value _operand) {
  CAMLparam3(_exp, _index, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  BinaryenCallIndirectInsertOperandAt(exp, index, operand);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_indirect_remove_operand_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenCallIndirectRemoveOperandAt(exp, index)));
}

CAMLprim value
caml_binaryen_call_indirect_is_return(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(Val_bool(BinaryenCallIndirectIsReturn(exp)));
}

CAMLprim value
caml_binaryen_call_indirect_set_return(value _exp, value _isReturn) {
  CAMLparam2(_exp, _isReturn);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  int isReturn = Bool_val(_isReturn);
  BinaryenCallIndirectSetReturn(exp, isReturn);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_ref_get_target(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef target = BinaryenCallRefGetTarget(exp);
  CAMLreturn(alloc_BinaryenExpressionRef(target));
}

CAMLprim value
caml_binaryen_call_ref_set_target(value _exp, value _target) {
  CAMLparam2(_exp, _target);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef target = BinaryenExpressionRef_val(_target);
  BinaryenCallRefSetTarget(exp, target);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_ref_get_num_operands(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(Val_int(BinaryenCallRefGetNumOperands(exp)));
}

CAMLprim value
caml_binaryen_call_ref_get_operand_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenCallRefGetOperandAt(exp, index)));
}

CAMLprim value
caml_binaryen_call_ref_set_operand_at(value _exp, value _index, value _operand) {
  CAMLparam3(_exp, _index, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  BinaryenCallRefSetOperandAt(exp, index, operand);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_ref_append_operand(value _exp, value _operand) {
  CAMLparam2(_exp, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  CAMLreturn(Val_int(BinaryenCallRefAppendOperand(exp, operand)));
}

CAMLprim value
caml_binaryen_call_ref_insert_operand_at(value _exp, value _index, value _operand) {
  CAMLparam3(_exp, _index, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  BinaryenCallRefInsertOperandAt(exp, index, operand);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_call_ref_remove_operand_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenCallRefRemoveOperandAt(exp, index)));
}

CAMLprim value
caml_binaryen_call_ref_is_return(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(Val_bool(BinaryenCallRefIsReturn(exp)));
}

CAMLprim value
caml_binaryen_call_ref_set_return(value _exp, value _isReturn) {
  CAMLparam2(_exp, _isReturn);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  int isReturn = Bool_val(_isReturn);
  BinaryenCallRefSetReturn(exp, isReturn);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_local_set_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenLocalSetGetValue(exp)));
}

CAMLprim value
caml_binaryen_local_set_set_value(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenLocalSetSetValue(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_global_get_get_name(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenGlobalGetGetName(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_global_get_set_name(value _exp, value _name) {
  CAMLparam2(_exp, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* name = Safe_String_val(_name);
  BinaryenGlobalGetSetName(exp, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_global_set_get_name(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenGlobalSetGetName(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_global_set_set_name(value _exp, value _name) {
  CAMLparam2(_exp, _name);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* name = Safe_String_val(_name);
  BinaryenGlobalSetSetName(exp, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_global_set_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenGlobalSetGetValue(exp)));
}

CAMLprim value
caml_binaryen_global_set_set_value(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenGlobalSetSetValue(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_grow_get_delta(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryGrowGetDelta(exp)));
}

CAMLprim value
caml_binaryen_memory_grow_set_delta(value _exp, value _delta) {
  CAMLparam2(_exp, _delta);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef delta = BinaryenExpressionRef_val(_delta);
  BinaryenMemoryGrowSetDelta(exp, delta);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_load_get_ptr(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenLoadGetPtr(exp)));
}

CAMLprim value
caml_binaryen_load_set_ptr(value _exp, value _ptr) {
  CAMLparam2(_exp, _ptr);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef ptr = BinaryenExpressionRef_val(_ptr);
  BinaryenLoadSetPtr(exp, ptr);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_store_get_ptr(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenStoreGetPtr(exp)));
}

CAMLprim value
caml_binaryen_store_set_ptr(value _exp, value _ptr) {
  CAMLparam2(_exp, _ptr);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef ptr = BinaryenExpressionRef_val(_ptr);
  BinaryenStoreSetPtr(exp, ptr);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_store_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenStoreGetValue(exp)));
}

CAMLprim value
caml_binaryen_store_set_value(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenStoreSetValue(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_unary_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenUnaryGetValue(exp)));
}

CAMLprim value
caml_binaryen_unary_set_value(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenUnarySetValue(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_binary_get_left(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenBinaryGetLeft(exp)));
}

CAMLprim value
caml_binaryen_binary_set_left(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenBinarySetLeft(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_binary_get_right(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenBinaryGetRight(exp)));
}

CAMLprim value
caml_binaryen_binary_set_right(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenBinarySetRight(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_select_get_if_true(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenSelectGetIfTrue(exp)));
}

CAMLprim value
caml_binaryen_select_set_if_true(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenSelectSetIfTrue(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_select_get_if_false(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenSelectGetIfFalse(exp)));
}

CAMLprim value
caml_binaryen_select_set_if_false(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenSelectSetIfFalse(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_select_get_condition(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenSelectGetCondition(exp)));
}

CAMLprim value
caml_binaryen_select_set_condition(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenSelectSetCondition(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_drop_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenDropGetValue(exp)));
}

CAMLprim value
caml_binaryen_drop_set_value(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenDropSetValue(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_return_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenReturnGetValue(exp);
  if (val == NULL) {
    CAMLreturn(Val_none);
  } else {
    CAMLreturn(caml_alloc_some(alloc_BinaryenExpressionRef(val)));
  }
}

CAMLprim value
caml_binaryen_return_set_value(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenReturnSetValue(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_init_get_segment(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(caml_copy_string(BinaryenMemoryInitGetSegment(exp)));
}

CAMLprim value
caml_binaryen_memory_init_set_segment(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* val = Safe_String_val(_value);
  BinaryenMemoryInitSetSegment(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_init_get_dest(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryInitGetDest(exp)));
}

CAMLprim value
caml_binaryen_memory_init_set_dest(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenMemoryInitSetDest(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_init_get_offset(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryInitGetOffset(exp)));
}

CAMLprim value
caml_binaryen_memory_init_set_offset(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenMemoryInitSetOffset(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_init_get_size(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryInitGetSize(exp)));
}

CAMLprim value
caml_binaryen_memory_init_set_size(value _expr, value _segment) {
  CAMLparam2(_expr, _segment);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenExpressionRef segment = BinaryenExpressionRef_val(_segment);
  BinaryenMemoryInitSetSize(expr, segment);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_data_drop_get_segment(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  CAMLreturn(caml_copy_string(BinaryenDataDropGetSegment(expr)));
}

CAMLprim value
caml_binaryen_data_drop_set_segment(value _expr, value _segment) {
  CAMLparam2(_expr, _segment);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  char* segment = Safe_String_val(_segment);
  BinaryenDataDropSetSegment(expr, segment);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_copy_get_dest(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryCopyGetDest(exp)));
}

CAMLprim value
caml_binaryen_memory_copy_set_dest(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenMemoryCopySetDest(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_copy_get_source(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryCopyGetSource(exp)));
}

CAMLprim value
caml_binaryen_memory_copy_set_source(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenMemoryCopySetSource(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_copy_get_size(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryCopyGetSize(exp)));
}

CAMLprim value
caml_binaryen_memory_copy_set_size(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenMemoryCopySetSize(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_fill_get_dest(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryFillGetDest(exp)));
}

CAMLprim value
caml_binaryen_memory_fill_set_dest(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenMemoryFillSetDest(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_fill_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryFillGetValue(exp)));
}

CAMLprim value
caml_binaryen_memory_fill_set_value(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenMemoryFillSetValue(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_memory_fill_get_size(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenMemoryFillGetSize(exp)));
}

CAMLprim value
caml_binaryen_memory_fill_set_size(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenMemoryFillSetSize(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_tuple_make_get_num_operands(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(Val_int(BinaryenTupleMakeGetNumOperands(exp)));
}

CAMLprim value
caml_binaryen_tuple_make_get_operand_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenTupleMakeGetOperandAt(exp, index)));
}

CAMLprim value
caml_binaryen_tuple_make_set_operand_at(value _exp, value _index, value _operand) {
  CAMLparam3(_exp, _index, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  BinaryenTupleMakeSetOperandAt(exp, index, operand);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_tuple_make_append_operand(value _exp, value _operand) {
  CAMLparam2(_exp, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  CAMLreturn(Val_int(BinaryenTupleMakeAppendOperand(exp, operand)));
}

CAMLprim value
caml_binaryen_tuple_make_insert_operand_at(value _exp, value _index, value _operand) {
  CAMLparam3(_exp, _index, _operand);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operand = BinaryenExpressionRef_val(_operand);
  BinaryenTupleMakeInsertOperandAt(exp, index, operand);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_tuple_make_remove_operand_at(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenIndex index = Int_val(_index);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenTupleMakeRemoveOperandAt(exp, index)));
}

CAMLprim value
caml_binaryen_tuple_extract_get_tuple(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  CAMLreturn(alloc_BinaryenExpressionRef(BinaryenTupleExtractGetTuple(exp)));
}

CAMLprim value
caml_binaryen_tuple_extract_set_tuple(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenTupleExtractSetTuple(exp, val);
  CAMLreturn(Val_unit);
}

// Ref operations
CAMLprim value
caml_binaryen_ref_null(value _module, value _ty) {
  CAMLparam2(_module, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenHeapType ty = BinaryenHeapType_val(_ty);
  BinaryenExpressionRef exp = BinaryenRefNull(module, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_ref_is_null(value _module, value _value) {
  CAMLparam2(_module, _value);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenExpressionRef exp = BinaryenRefIsNull(module, val);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_ref_as(value _module, value _op, value _value) {
  CAMLparam3(_module, _op, _value);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenOp op = BinaryenOp_val(_op);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenExpressionRef exp = BinaryenRefAs(module, op, val);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_ref_func(value _module, value _name, value _ty) {
  CAMLparam3(_module, _name, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenHeapType ty = BinaryenHeapType_val(_ty);
  BinaryenExpressionRef exp = BinaryenRefFunc(module, name, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_ref_eq(value _module, value _left, value _right) {
  CAMLparam3(_module, _left, _right);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef left = BinaryenExpressionRef_val(_left);
  BinaryenExpressionRef right = BinaryenExpressionRef_val(_right);
  BinaryenExpressionRef exp = BinaryenRefEq(module, left, right);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

// Struct operations

CAMLprim value
caml_binaryen_struct_new(value _module, value _operands, value _type) {
  CAMLparam3(_module, _operands, _type);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenHeapType type = BinaryenHeapType_val(_type);
  if (Is_some(_operands)) {
    _operands = array_of_list(Some_val(_operands));
    int operandsLen = array_length(_operands);
    BinaryenExpressionRef operands[operandsLen];
    for (int i = 0; i < operandsLen; i++) {
      operands[i] = BinaryenExpressionRef_val(Field(_operands, i));
    }
    BinaryenExpressionRef exp = BinaryenStructNew(module, operands, operandsLen, type);
    CAMLreturn(alloc_BinaryenExpressionRef(exp));
  } else {
    BinaryenExpressionRef exp = BinaryenStructNew(module, NULL, 0, type);
    CAMLreturn(alloc_BinaryenExpressionRef(exp));
  }
}

CAMLprim value
caml_binaryen_struct_get(value _module, value _index, value _ref, value _type, value _signed) {
  CAMLparam5(_module, _index, _ref, _type, _signed);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenType type = BinaryenType_val(_type);
  bool signed_ = Bool_val(_signed);
  BinaryenExpressionRef exp = BinaryenStructGet(module, index, ref, type, signed_);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_struct_set(value _module, value _index, value _ref, value _value) {
  CAMLparam4(_module, _index, _ref, _value);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenExpressionRef value_ = BinaryenExpressionRef_val(_value);
  BinaryenExpressionRef exp = BinaryenStructSet(module, index, ref, value_);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

// Array operations

CAMLprim value
caml_binaryen_array_new(value _module, value _type, value _size, value _init) {
  CAMLparam4(_module, _type, _size, _init);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenHeapType type = BinaryenHeapType_val(_type);
  BinaryenExpressionRef size = BinaryenExpressionRef_val(_size);
  BinaryenExpressionRef init = BinaryenExpressionRef_val(_init);
  BinaryenExpressionRef exp = BinaryenArrayNew(module, type, size, init);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_new_data(value _module, value _type, value _name, value _offset, value _size) {
  CAMLparam5(_module, _type, _name, _offset, _size);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenHeapType type = BinaryenHeapType_val(_type);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef offset = BinaryenExpressionRef_val(_offset);
  BinaryenExpressionRef size = BinaryenExpressionRef_val(_size);
  BinaryenExpressionRef exp = BinaryenArrayNewData(module, type, name, offset, size);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_new_elem(value _module, value _type, value _seg, value _offset, value _size) {
  CAMLparam5(_module, _type, _seg, _offset, _size);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenHeapType type = BinaryenHeapType_val(_type);
  char* seg = Safe_String_val(_seg);
  BinaryenExpressionRef offset = BinaryenExpressionRef_val(_offset);
  BinaryenExpressionRef size = BinaryenExpressionRef_val(_size);
  BinaryenExpressionRef exp = BinaryenArrayNewElem(module, type, seg, offset, size);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_new_fixed(value _module, value _type, value _values) {
  CAMLparam3(_module, _type, _values);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenHeapType type = BinaryenHeapType_val(_type);
  _values = array_of_list(_values);
  int valuesLen = array_length(_values);
  BinaryenExpressionRef values[valuesLen];
  for (int i = 0; i < valuesLen; i++) {
    values[i] = BinaryenExpressionRef_val(Field(_values, i));
  }
  BinaryenExpressionRef exp = BinaryenArrayNewFixed(module, type, values, valuesLen);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_get(value _module, value _ref, value _index, value _type, value _signed) {
  CAMLparam5(_module, _ref, _index, _type, _signed);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenExpressionRef index = BinaryenExpressionRef_val(_index);
  BinaryenType type = BinaryenType_val(_type);
  bool signed_ = Bool_val(_signed);
  BinaryenExpressionRef exp = BinaryenArrayGet(module, ref, index, type, signed_);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_set(value _module, value _ref, value _index, value _value) {
  CAMLparam4(_module, _ref, _index, _value);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenExpressionRef index = BinaryenExpressionRef_val(_index);
  BinaryenExpressionRef value_ = BinaryenExpressionRef_val(_value);
  BinaryenExpressionRef exp = BinaryenArraySet(module, ref, index, value_);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_len(value _module, value _ref) {
  CAMLparam2(_module, _ref);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenExpressionRef exp = BinaryenArrayLen(module, ref);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_copy(value _module, value _destRef, value _destIndex, value _srcRef, value _srcIndex, value _length) {
  CAMLparam5(_module, _destRef, _destIndex, _srcRef, _srcIndex);
  CAMLxparam1(_length);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef destRef = BinaryenExpressionRef_val(_destRef);
  BinaryenExpressionRef destIndex = BinaryenExpressionRef_val(_destIndex);
  BinaryenExpressionRef srcRef = BinaryenExpressionRef_val(_srcRef);
  BinaryenExpressionRef srcIndex = BinaryenExpressionRef_val(_srcIndex);
  BinaryenExpressionRef length = BinaryenExpressionRef_val(_length);
  BinaryenExpressionRef exp = BinaryenArrayCopy(module, destRef, destIndex, srcRef, srcIndex, length);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}
CAMLprim value
caml_binaryen_array_copy__bytecode(value * argv) {
  return caml_binaryen_array_copy(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

CAMLprim value
caml_binaryen_array_fill(value _module, value _ref, value _index, value _value, value _size) {
  CAMLparam5(_module, _ref, _index, _value, _size);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenExpressionRef index = BinaryenExpressionRef_val(_index);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenExpressionRef size = BinaryenExpressionRef_val(_size);
  BinaryenExpressionRef exp = BinaryenArrayFill(module, ref, index, val, size);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_init_data(value _module, value _name, value _ref, value _index, value _offset, value _size) {
  CAMLparam5(_module, _name, _ref, _index, _offset);
  CAMLxparam1(_size);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenExpressionRef index = BinaryenExpressionRef_val(_index);
  BinaryenExpressionRef offset = BinaryenExpressionRef_val(_offset);
  BinaryenExpressionRef size = BinaryenExpressionRef_val(_size);
  BinaryenExpressionRef exp = BinaryenArrayInitData(module, name, ref, index, offset, size);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_init_data__bytecode(value * argv) {
  return caml_binaryen_array_init_data(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

CAMLprim value
caml_binaryen_array_init_elem(value _module, value _seg, value _ref, value _index, value _offset, value _size) {
  CAMLparam5(_module, _seg, _ref, _index, _offset);
  CAMLxparam1(_size);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* seg = Safe_String_val(_seg);
  BinaryenExpressionRef ref = BinaryenExpressionRef_val(_ref);
  BinaryenExpressionRef index = BinaryenExpressionRef_val(_index);
  BinaryenExpressionRef offset = BinaryenExpressionRef_val(_offset);
  BinaryenExpressionRef size = BinaryenExpressionRef_val(_size);
  BinaryenExpressionRef exp = BinaryenArrayInitElem(module, seg, ref, index, offset, size);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_array_init_elem__bytecode(value * argv) {
  return caml_binaryen_array_init_elem(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

// Strings

CAMLprim value
caml_binaryen_string_const(value _module, value _val) {
  CAMLparam2(_module, _val);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* val = Safe_String_val(_val);
  BinaryenExpressionRef exp = BinaryenStringConst(module, val);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

// Exception handling operations
CAMLprim value
caml_binaryen_try(value _module, value _name, value _body, value _catchTags, value _catchBodies, value _delegateTarget) {
  CAMLparam5(_module, _name, _body, _catchTags, _catchBodies);
  CAMLxparam1(_delegateTarget);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char *name;
  if (Is_none(_name)) {
    name = NULL;
  } else {
    name = Safe_String_val(Some_val(_name));
  }
  BinaryenExpressionRef body = BinaryenExpressionRef_val(_body);
  _catchTags = array_of_list(_catchTags);
  int catchTagsLen = array_length(_catchTags);
  const char* catchTags[catchTagsLen];
  for (int i = 0; i < catchTagsLen; i++) {
    catchTags[i] = Safe_String_val(Field(_catchTags, i));
  }
  _catchBodies = array_of_list(_catchBodies);
  int catchBodiesLen = array_length(_catchBodies);
  BinaryenExpressionRef catchBodies[catchBodiesLen];
  for (int i = 0; i < catchBodiesLen; i++) {
    catchBodies[i] = BinaryenExpressionRef_val(Field(_catchBodies, i));
  }
  char *delegateTarget;
  if (Is_none(_delegateTarget)) {
    delegateTarget = NULL;
  } else {
    delegateTarget = Safe_String_val(Some_val(_delegateTarget));
  }
  BinaryenExpressionRef exp = BinaryenTry(
    module,
    name,
    body,
    catchTags,
    catchTagsLen,
    catchBodies,
    catchBodiesLen,
    delegateTarget
  );
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value caml_binaryen_try__bytecode(value * argv) {
  return caml_binaryen_try(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

CAMLprim value
caml_binaryen_throw(value _module, value _tag, value _operands) {
  CAMLparam3(_module, _tag, _operands);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char *tag = Safe_String_val(_tag);
  _operands = array_of_list(_operands);
  int operandsLen = array_length(_operands);
  BinaryenExpressionRef operands[operandsLen];
  for (int i = 0; i < operandsLen; i++) {
    operands[i] = BinaryenExpressionRef_val(Field(_operands, i));
  }
  BinaryenExpressionRef exp = BinaryenThrow(module, tag, operands, operandsLen);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_try_get_name(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  const char* name = BinaryenTryGetName(expr);
  if (name == NULL) {
    CAMLreturn(Val_none);
  } else {
    CAMLreturn(caml_alloc_some(caml_copy_string(name)));
  }
}

CAMLprim value
caml_binaryen_try_set_name(value _expr, value _name) {
  CAMLparam2(_expr, _name);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  const char* name = Safe_String_val(_name);
  BinaryenTrySetName(expr, name);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_get_body(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenExpressionRef binaryenRetVal = BinaryenTryGetBody(expr);
  CAMLreturn(alloc_BinaryenExpressionRef(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_set_body(value _expr, value _bodyExpr) {
  CAMLparam2(_expr, _bodyExpr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenExpressionRef bodyExpr = BinaryenExpressionRef_val(_bodyExpr);
  BinaryenTrySetBody(expr, bodyExpr);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_get_num_catch_tags(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex binaryenRetVal = BinaryenTryGetNumCatchTags(expr);
  CAMLreturn(Val_int(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_get_num_catch_bodies(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex binaryenRetVal = BinaryenTryGetNumCatchBodies(expr);
  CAMLreturn(Val_int(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_get_catch_tag_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* binaryenRetVal = BinaryenTryGetCatchTagAt(expr, index);
  CAMLreturn(caml_copy_string(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_set_catch_tag_at(value _expr, value _index, value _catchTag) {
  CAMLparam3(_expr, _index, _catchTag);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* catchTag = Safe_String_val(_catchTag);
  BinaryenTrySetCatchTagAt(expr, index, catchTag);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_append_catch_tag(value _expr, value _catchTag) {
  CAMLparam2(_expr, _catchTag);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  const char* catchTag = Safe_String_val(_catchTag);
  BinaryenIndex binaryenRetVal = BinaryenTryAppendCatchTag(expr, catchTag);
  CAMLreturn(Val_int(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_insert_catch_tag_at(value _expr, value _index, value _catchTag) {
  CAMLparam3(_expr, _index, _catchTag);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* catchTag = Safe_String_val(_catchTag);
  BinaryenTryInsertCatchTagAt(expr, index, catchTag);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_remove_catch_tag_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* binaryenRetVal = BinaryenTryRemoveCatchTagAt(expr, index);
  CAMLreturn(caml_copy_string(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_get_catch_body_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef binaryenRetVal = BinaryenTryGetCatchBodyAt(expr, index);
  CAMLreturn(alloc_BinaryenExpressionRef(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_set_catch_body_at(value _expr, value _index, value _catchExpr) {
  CAMLparam3(_expr, _index, _catchExpr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef catchExpr = BinaryenExpressionRef_val(_catchExpr);
  BinaryenTrySetCatchBodyAt(expr, index, catchExpr);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_append_catch_body(value _expr, value _catchExpr) {
  CAMLparam2(_expr, _catchExpr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenExpressionRef catchExpr = BinaryenExpressionRef_val(_catchExpr);
  BinaryenIndex binaryenRetVal = BinaryenTryAppendCatchBody(expr, catchExpr);
  CAMLreturn(Val_int(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_insert_catch_body_at(value _expr, value _index, value _catchExpr) {
  CAMLparam3(_expr, _index, _catchExpr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef catchExpr = BinaryenExpressionRef_val(_catchExpr);
  BinaryenTryInsertCatchBodyAt(expr, index, catchExpr);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_remove_catch_body_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef binaryenRetVal = BinaryenTryRemoveCatchBodyAt(expr, index);
  CAMLreturn(alloc_BinaryenExpressionRef(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_has_catch_all(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  bool binaryenRetVal = BinaryenTryHasCatchAll(expr);
  CAMLreturn(Val_bool(binaryenRetVal));
}

CAMLprim value
caml_binaryen_throw_get_tag(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  const char* binaryenRetVal = BinaryenThrowGetTag(expr);
  CAMLreturn(caml_copy_string(binaryenRetVal));
}

CAMLprim value
caml_binaryen_throw_set_tag(value _expr, value _tagName) {
  CAMLparam2(_expr, _tagName);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  const char* tagName = Safe_String_val(_tagName);
  BinaryenThrowSetTag(expr, tagName);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_throw_get_num_operands(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex binaryenRetVal = BinaryenThrowGetNumOperands(expr);
  CAMLreturn(Val_int(binaryenRetVal));
}

CAMLprim value
caml_binaryen_throw_get_operand_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef binaryenRetVal = BinaryenThrowGetOperandAt(expr, index);
  CAMLreturn(alloc_BinaryenExpressionRef(binaryenRetVal));
}

CAMLprim value
caml_binaryen_throw_set_operand_at(value _expr, value _index, value _operandExpr) {
  CAMLparam3(_expr, _index, _operandExpr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operandExpr = BinaryenExpressionRef_val(_operandExpr);
  BinaryenThrowSetOperandAt(expr, index, operandExpr);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_throw_append_operand(value _expr, value _operandExpr) {
  CAMLparam2(_expr, _operandExpr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenExpressionRef operandExpr = BinaryenExpressionRef_val(_operandExpr);
  BinaryenIndex binaryenRetVal = BinaryenThrowAppendOperand(expr, operandExpr);
  CAMLreturn(Val_int(binaryenRetVal));
}

CAMLprim value
caml_binaryen_throw_insert_operand_at(value _expr, value _index, value _operandExpr) {
  CAMLparam3(_expr, _index, _operandExpr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef operandExpr = BinaryenExpressionRef_val(_operandExpr);
  BinaryenThrowInsertOperandAt(expr, index, operandExpr);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_throw_remove_operand_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  BinaryenExpressionRef binaryenRetVal = BinaryenThrowRemoveOperandAt(expr, index);
  CAMLreturn(alloc_BinaryenExpressionRef(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_table(value _module, value _body, value _catchTags, value _catchDests, value _catchRefs) {
  CAMLparam5(_module, _body, _catchTags, _catchDests, _catchRefs);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef body = BinaryenExpressionRef_val(_body);
  _catchTags = array_of_list(_catchTags);
  _catchDests = array_of_list(_catchDests);
  _catchRefs = array_of_list(_catchRefs);
  int numCatches = array_length(_catchTags);
  const char* catchTags[numCatches];
  const char* catchDests[numCatches];
  bool catchRefs[numCatches];
  for (int i = 0; i < numCatches; i++) {
    value tagOpt = Field(_catchTags, i);
    if (Is_none(tagOpt)) {
      catchTags[i] = NULL;
    } else {
      catchTags[i] = Safe_String_val(Some_val(tagOpt));
    }
    catchDests[i] = Safe_String_val(Field(_catchDests, i));
    catchRefs[i] = Bool_val(Field(_catchRefs, i));
  }
  BinaryenExpressionRef exp = BinaryenTryTable(
    module, body, catchTags, catchDests, catchRefs, numCatches);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_throw_ref(value _module, value _exnref) {
  CAMLparam2(_module, _exnref);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  BinaryenExpressionRef exnref = BinaryenExpressionRef_val(_exnref);
  BinaryenExpressionRef exp = BinaryenThrowRef(module, exnref);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_try_table_get_body(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenExpressionRef binaryenRetVal = BinaryenTryTableGetBody(expr);
  CAMLreturn(alloc_BinaryenExpressionRef(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_table_set_body(value _expr, value _bodyExpr) {
  CAMLparam2(_expr, _bodyExpr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenExpressionRef bodyExpr = BinaryenExpressionRef_val(_bodyExpr);
  BinaryenTryTableSetBody(expr, bodyExpr);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_table_get_num_catches(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex binaryenRetVal = BinaryenTryTableGetNumCatches(expr);
  CAMLreturn(Val_int(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_table_get_catch_tag_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* tag = BinaryenTryTableGetCatchTagAt(expr, index);
  if (tag == NULL) {
    CAMLreturn(Val_none);
  } else {
    CAMLreturn(caml_alloc_some(caml_copy_string(tag)));
  }
}

CAMLprim value
caml_binaryen_try_table_set_catch_tag_at(value _expr, value _index, value _catchTag, value _sentType) {
  CAMLparam4(_expr, _index, _catchTag, _sentType);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* catchTag;
  if (Is_none(_catchTag)) {
    catchTag = NULL;
  } else {
    catchTag = Safe_String_val(Some_val(_catchTag));
  }
  BinaryenType sentType = BinaryenType_val(_sentType);
  BinaryenTryTableSetCatchTagAt(expr, index, catchTag, sentType);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_table_get_catch_dest_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* binaryenRetVal = BinaryenTryTableGetCatchDestAt(expr, index);
  CAMLreturn(caml_copy_string(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_table_set_catch_dest_at(value _expr, value _index, value _catchDest) {
  CAMLparam3(_expr, _index, _catchDest);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* catchDest = Safe_String_val(_catchDest);
  BinaryenTryTableSetCatchDestAt(expr, index, catchDest);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_table_is_catch_ref_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  bool binaryenRetVal = BinaryenTryTableIsCatchRefAt(expr, index);
  CAMLreturn(Val_bool(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_table_set_catch_ref_at(value _expr, value _index, value _catchRef, value _sentType) {
  CAMLparam4(_expr, _index, _catchRef, _sentType);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  bool catchRef = Bool_val(_catchRef);
  BinaryenType sentType = BinaryenType_val(_sentType);
  BinaryenTryTableSetCatchRefAt(expr, index, catchRef, sentType);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_try_table_append_catch(value _expr, value _catchTag, value _catchDest, value _catchRef, value _sentType) {
  CAMLparam5(_expr, _catchTag, _catchDest, _catchRef, _sentType);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  const char* catchTag;
  if (Is_none(_catchTag)) {
    catchTag = NULL;
  } else {
    catchTag = Safe_String_val(Some_val(_catchTag));
  }
  const char* catchDest = Safe_String_val(_catchDest);
  bool catchRef = Bool_val(_catchRef);
  BinaryenType sentType = BinaryenType_val(_sentType);
  BinaryenIndex binaryenRetVal = BinaryenTryTableAppendCatch(expr, catchTag, catchDest, catchRef, sentType);
  CAMLreturn(Val_int(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_table_insert_catch_at(value _expr, value _index, value _catchTag, value _catchDest, value _catchRef, value _sentType) {
  CAMLparam5(_expr, _index, _catchTag, _catchDest, _catchRef);
  CAMLxparam1(_sentType);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* catchTag;
  if (Is_none(_catchTag)) {
    catchTag = NULL;
  } else {
    catchTag = Safe_String_val(Some_val(_catchTag));
  }
  const char* catchDest = Safe_String_val(_catchDest);
  bool catchRef = Bool_val(_catchRef);
  BinaryenType sentType = BinaryenType_val(_sentType);
  BinaryenTryTableInsertCatchAt(expr, index, catchTag, catchDest, catchRef, sentType);
  CAMLreturn(Val_unit);
}
CAMLprim value
caml_binaryen_try_table_insert_catch_at__bytecode(value * argv) {
  return caml_binaryen_try_table_insert_catch_at(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

CAMLprim value
caml_binaryen_try_table_get_sent_type_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  BinaryenType binaryenRetVal = BinaryenTryTableGetSentTypeAt(expr, index);
  CAMLreturn(alloc_BinaryenType(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_table_remove_catch_at(value _expr, value _index) {
  CAMLparam2(_expr, _index);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenIndex index = Int_val(_index);
  const char* binaryenRetVal = BinaryenTryTableRemoveCatchAt(expr, index);
  CAMLreturn(caml_copy_string(binaryenRetVal));
}

CAMLprim value
caml_binaryen_try_table_has_catch_all(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  bool binaryenRetVal = BinaryenTryTableHasCatchAll(expr);
  CAMLreturn(Val_bool(binaryenRetVal));
}

CAMLprim value
caml_binaryen_throw_ref_get_exnref(value _expr) {
  CAMLparam1(_expr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenExpressionRef binaryenRetVal = BinaryenThrowRefGetExnref(expr);
  CAMLreturn(alloc_BinaryenExpressionRef(binaryenRetVal));
}

CAMLprim value
caml_binaryen_throw_ref_set_exnref(value _expr, value _exnrefExpr) {
  CAMLparam2(_expr, _exnrefExpr);
  BinaryenExpressionRef expr = BinaryenExpressionRef_val(_expr);
  BinaryenExpressionRef exnrefExpr = BinaryenExpressionRef_val(_exnrefExpr);
  BinaryenThrowRefSetExnref(expr, exnrefExpr);
  CAMLreturn(Val_unit);
}

// Table operations
CAMLprim value
caml_binaryen_table_get(value _module, value _name, value _index, value _ty) {
  CAMLparam4(_module, _name, _index, _ty);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef index = BinaryenExpressionRef_val(_index);
  BinaryenType ty = BinaryenType_val(_ty);
  BinaryenExpressionRef exp = BinaryenTableGet(module, name, index, ty);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_table_set(value _module, value _name, value _index, value _value) {
  CAMLparam4(_module, _name, _index, _value);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef index = BinaryenExpressionRef_val(_index);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenExpressionRef exp = BinaryenTableSet(module, name, index, val);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_table_size(value _module, value _name) {
  CAMLparam2(_module, _name);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef exp = BinaryenTableSize(module, name);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

CAMLprim value
caml_binaryen_table_grow(value _module, value _name, value _value, value _delta) {
  CAMLparam4(_module, _name, _value, _delta);
  BinaryenModuleRef module = BinaryenModuleRef_val(_module);
  char* name = Safe_String_val(_name);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenExpressionRef delta = BinaryenExpressionRef_val(_delta);
  BinaryenExpressionRef exp = BinaryenTableGrow(module, name, val, delta);
  CAMLreturn(alloc_BinaryenExpressionRef(exp));
}

// TableGet operations
CAMLprim value
caml_binaryen_tableget_get_table(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenTableGetGetTable(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_tableget_set_table(value _exp, value _table) {
  CAMLparam2(_exp, _table);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* table = Safe_String_val(_table);
  BinaryenTableGetSetTable(exp, table);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_tableget_get_index(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef index = BinaryenTableGetGetIndex(exp);
  CAMLreturn(alloc_BinaryenExpressionRef(index));
}

CAMLprim value
caml_binaryen_tableget_set_index(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef index = BinaryenExpressionRef_val(_index);
  BinaryenTableGetSetIndex(exp, index);
  CAMLreturn(Val_unit);
}

// TableSet operations
CAMLprim value
caml_binaryen_tableset_get_table(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenTableSetGetTable(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_tableset_set_table(value _exp, value _table) {
  CAMLparam2(_exp, _table);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* table = Safe_String_val(_table);
  BinaryenTableSetSetTable(exp, table);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_tableset_get_index(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef index = BinaryenTableSetGetIndex(exp);
  CAMLreturn(alloc_BinaryenExpressionRef(index));
}

CAMLprim value
caml_binaryen_tableset_set_index(value _exp, value _index) {
  CAMLparam2(_exp, _index);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef index = BinaryenExpressionRef_val(_index);
  BinaryenTableSetSetIndex(exp, index);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_tableset_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenTableSetGetValue(exp);
  CAMLreturn(alloc_BinaryenExpressionRef(val));
}

CAMLprim value
caml_binaryen_tableset_set_value(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenTableSetSetValue(exp, val);
  CAMLreturn(Val_unit);
}

// TableSize operations
CAMLprim value
caml_binaryen_tablesize_get_table(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenTableSizeGetTable(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_tablesize_set_table(value _exp, value _table) {
  CAMLparam2(_exp, _table);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* table = Safe_String_val(_table);
  BinaryenTableSizeSetTable(exp, table);
  CAMLreturn(Val_unit);
}

// TableGrow operations
CAMLprim value
caml_binaryen_tablegrow_get_table(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  const char* name = BinaryenTableGrowGetTable(exp);
  CAMLreturn(caml_copy_string(name));
}

CAMLprim value
caml_binaryen_tablegrow_set_table(value _exp, value _table) {
  CAMLparam2(_exp, _table);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  char* table = Safe_String_val(_table);
  BinaryenTableGrowSetTable(exp, table);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_tablegrow_get_value(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenTableGrowGetValue(exp);
  CAMLreturn(alloc_BinaryenExpressionRef(val));
}

CAMLprim value
caml_binaryen_tablegrow_set_value(value _exp, value _value) {
  CAMLparam2(_exp, _value);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef val = BinaryenExpressionRef_val(_value);
  BinaryenTableGrowSetValue(exp, val);
  CAMLreturn(Val_unit);
}

CAMLprim value
caml_binaryen_tablegrow_get_delta(value _exp) {
  CAMLparam1(_exp);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef delta = BinaryenTableGrowGetDelta(exp);
  CAMLreturn(alloc_BinaryenExpressionRef(delta));
}

CAMLprim value
caml_binaryen_tablegrow_set_delta(value _exp, value _delta) {
  CAMLparam2(_exp, _delta);
  BinaryenExpressionRef exp = BinaryenExpressionRef_val(_exp);
  BinaryenExpressionRef delta = BinaryenExpressionRef_val(_delta);
  BinaryenTableGrowSetDelta(exp, delta);
  CAMLreturn(Val_unit);
}
