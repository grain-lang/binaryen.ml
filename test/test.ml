open Binaryen

(* Testing colors enable *)
let _ = assert (Settings.are_colors_enabled () == true)
let _ = Settings.set_colors_enabled false
let _ = assert (Settings.are_colors_enabled () == false)
let _ = Settings.set_colors_enabled true

(* Testing debug_info enable *)
let _ = assert (Settings.get_debug_info () == false)
let _ = Settings.set_debug_info true
let _ = assert (Settings.get_debug_info () == true)
let _ = Settings.set_debug_info false

(* Testing traps_never_happen enable *)
let _ = assert (Settings.get_traps_never_happen () == false)
let _ = Settings.set_traps_never_happen true
let _ = assert (Settings.get_traps_never_happen () == true)
let _ = Settings.set_traps_never_happen false

(* Testing closed_world enable *)
let _ = assert (Settings.get_closed_world () == false)
let _ = Settings.set_closed_world true
let _ = assert (Settings.get_closed_world () == true)
let _ = Settings.set_closed_world false

(* Testing low_memory_unused enable *)
let _ = assert (Settings.get_low_memory_unused () == false)
let _ = Settings.set_low_memory_unused true
let _ = assert (Settings.get_low_memory_unused () == true)
let _ = Settings.set_low_memory_unused false

(* Testing zero_filled_memory enable *)
let _ = assert (Settings.get_zero_filled_memory () == false)
let _ = Settings.set_zero_filled_memory true
let _ = assert (Settings.get_zero_filled_memory () == true)
let _ = Settings.set_zero_filled_memory false

(* Testing fast_math enable *)
let _ = assert (Settings.get_fast_math () == false)
let _ = Settings.set_fast_math true
let _ = assert (Settings.get_fast_math () == true)
let _ = Settings.set_fast_math false

(* Testing generate_stack_ir enable *)
let _ = assert (Settings.get_generate_stack_ir () == false)
let _ = Settings.set_generate_stack_ir true
let _ = assert (Settings.get_generate_stack_ir () == true)
let _ = Settings.set_generate_stack_ir false

(* Testing optimize_stack_ir enable *)
let _ = assert (Settings.get_optimize_stack_ir () == false)
let _ = Settings.set_optimize_stack_ir true
let _ = assert (Settings.get_optimize_stack_ir () == true)
let _ = Settings.set_optimize_stack_ir false

(* Testing pass_argument *)
let _ = assert (Settings.get_pass_argument "theKey" = None)
let _ = Settings.set_pass_argument "theKey" "theValue"
let _ = assert (Settings.get_pass_argument "theKey" = Some "theValue")
let _ = Settings.clear_pass_arguments ()
let _ = assert (Settings.get_pass_argument "theKey" = None)

(* Testing skip_pass *)
let _ = assert (Settings.has_pass_to_skip "thePass" == false)
let _ = Settings.add_pass_to_skip "thePass"
let _ = assert (Settings.has_pass_to_skip "thePass" == true)
let _ = Settings.clear_passes_to_skip ()
let _ = assert (Settings.has_pass_to_skip "thePass" == false)

(* Testing allow_inlining_functions_with_loops enable *)
let _ = assert (Settings.get_allow_inlining_functions_with_loops () == false)
let _ = Settings.set_allow_inlining_functions_with_loops true
let _ = assert (Settings.get_allow_inlining_functions_with_loops () == true)
let _ = Settings.set_allow_inlining_functions_with_loops false
let wasm_mod = Module.create ()
let _ = Module.set_features wasm_mod [ Module.Feature.all ]
let import_wasm_mod = Module.create ()

(* Testing pass_argument *)
let _ = assert (Settings.get_pass_argument "theKey" = None)
let _ = Settings.set_pass_argument "theKey" "theValue"
let _ = assert (Settings.get_pass_argument "theKey" = Some "theValue")
let _ = Settings.set_pass_argument "theKey" "theValue2"
let _ = assert (Settings.get_pass_argument "theKey" = Some "theValue2")

let _ =
  Import.add_memory_import import_wasm_mod "internal_name" "external_name"
    "external_base_name" true

let _ =
  assert (
    Import.memory_import_get_module import_wasm_mod "internal_name"
    = "external_name")

let _ =
  assert (
    Import.memory_import_get_base import_wasm_mod "internal_name"
    = "external_base_name")

let _ = assert (Memory.is_shared import_wasm_mod "internal_name" = true)
let _ = assert (Memory.is_64 import_wasm_mod "internal_name" = false)

(* Testing Return.get_value *)
let _ =
  assert (
    Option.is_some
      (Expression.Return.get_value
         (Expression.Return.make wasm_mod
            (Expression.Const.make wasm_mod (Literal.int32 0l)))))

let _ =
  assert (
    Option.is_none
      (Expression.Return.get_value
         (Expression.Return.make wasm_mod (Expression.Null.make ()))))

(* Create function type for i32 (i32, i32) *)
let params () = Type.create [| Type.int32; Type.int32 |]
let results = Type.int32
let x () = Expression.Local_get.make wasm_mod 0 Type.int32
let y () = Expression.Local_get.make wasm_mod 1 Type.int32

let load =
  Expression.Load.make wasm_mod 4 ~signed:false 0 0 Type.int32 (y ()) "0"

let select =
  Expression.Select.make wasm_mod
    (Expression.Const.make wasm_mod (Literal.int32 1l))
    (x ()) load

let bin = Expression.Binary.make wasm_mod Op.add_int32 select (y ())

let if_ =
  Expression.If.make wasm_mod
    (Expression.Const.make wasm_mod (Literal.int32 0l))
    (Expression.Unreachable.make wasm_mod)
    (Expression.Null.make ())

let _ = assert (Expression.If.get_if_false if_ = None)

(* SIMD *)

let v128 v = Expression.Const.make wasm_mod (Literal.vec128 v)

let simd =
  Expression.Block.make wasm_mod (Some "simd")
    [
      Expression.Drop.make wasm_mod (v128 (0l, 0l, 0l, 0l));
      Expression.Drop.make wasm_mod
        (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl));
      Expression.Drop.make wasm_mod
        (Expression.SIMD_extract.make wasm_mod Op.extract_lane_vec_i64x2
           (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl))
           0);
      Expression.Drop.make wasm_mod
        (Expression.SIMD_replace.make wasm_mod Op.replace_lane_vec_i8x16
           (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl))
           7 (x ()));
      Expression.Drop.make wasm_mod
        (Expression.SIMD_shuffle.make wasm_mod
           (v128 (0l, 0l, 0l, 0l))
           (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl))
           [| 0; 16; 1; 17; 2; 18; 3; 19; 4; 20; 5; 21; 6; 22; 7; 23 |]);
      Expression.Drop.make wasm_mod
        (Expression.Unary.make wasm_mod Op.any_true_vec128
           (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl)));
      Expression.Drop.make wasm_mod
        (Expression.Binary.make wasm_mod Op.and_vec128
           (v128 (0l, 0l, 0l, 0l))
           (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl)));
      Expression.Drop.make wasm_mod
        (Expression.SIMD_ternary.make wasm_mod Op.bitselect_vec128
           (v128 (0l, 0l, 0l, 0l))
           (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl))
           (v128 (1l, 1l, 1l, 1l)));
      Expression.Drop.make wasm_mod
        (Expression.SIMD_shift.make wasm_mod Op.shl_vec_i16x8
           (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl))
           (x ()));
      Expression.Drop.make wasm_mod
        (Expression.SIMD_load.make wasm_mod Op.load64_splat_vec128 4 8 (x ())
           "0");
      Expression.Drop.make wasm_mod
        (Expression.SIMD_load_store_lane.make wasm_mod Op.load32_lane_vec128 4 4
           3 (x ())
           (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl))
           "0");
      Expression.SIMD_load_store_lane.make wasm_mod Op.store64_lane_vec128 4 8 1
        (x ())
        (v128 (0x12345678l, 0x87654321l, 0xdeadbeefl, 0xdeadbeefl))
        "0";
    ]

let add =
  Expression.Block.make wasm_mod ~return_type:Type.int32 (Some "add")
    [ simd; if_; bin ]

let _ = assert (Expression.Block.get_name add = Some "add")

(* Create the add function *)
let _adder = Function.add_function wasm_mod "adder" (params ()) results [||] add

let call_adder =
  Expression.Call_indirect.make wasm_mod "table"
    (Expression.Const.make wasm_mod (Literal.int32 0l))
    [
      Expression.Const.make wasm_mod (Literal.int32 3l);
      Expression.Const.make wasm_mod (Literal.int32 5l);
    ]
    (params ()) Type.int32

let start =
  Function.add_function wasm_mod "start" Type.none Type.none [||]
    (Expression.Block.make wasm_mod ~return_type:Type.none (Some "start")
       [
         Expression.Memory_init.make wasm_mod "world"
           (Expression.Const.make wasm_mod (Literal.int32 2048l))
           (Expression.Const.make wasm_mod (Literal.int32 0l))
           (Expression.Const.make wasm_mod (Literal.int32 5l))
           "0";
         Expression.Drop.make wasm_mod call_adder;
       ])

let _ = Export.add_function_export wasm_mod "adder" "adder"
let _ = Table.add_table wasm_mod "table" 1 1 Type.funcref None

let adder_type =
  let builder = Type_builder.make 1 in
  Type_builder.set_signature_type builder 0 (params ()) results;
  match Type_builder.build_and_dispose builder with
  | Ok [ ty ] -> ty
  | _ -> failwith "failed to build type"

let funcref_expr1 = Expression.Ref.func wasm_mod "adder" adder_type

let _ =
  Expression.Table.set wasm_mod "table"
    (Expression.Const.make wasm_mod (Literal.int32 0l))
    funcref_expr1

let funcref_expr2 =
  Expression.Table.get wasm_mod "table"
    (Expression.Const.make wasm_mod (Literal.int32 0l))
    Type.funcref

let _ = Expression.print funcref_expr2
let table_size = Expression.Table.size wasm_mod "table"
let _ = Expression.print table_size
let table_name = Expression.Table_size.get_table table_size
let _ = Expression.Table_size.set_table table_size table_name
let null_ref = Expression.Ref.null wasm_mod (Heap_type.func ())

let table_grow =
  Expression.Table.grow wasm_mod "table" null_ref
    (Expression.Const.make wasm_mod (Literal.int32 0l))

let _ = Expression.print table_grow

let _ =
  Global.add_global wasm_mod "max_int64" Type.int64 false
    (Expression.Const.make wasm_mod (Literal.int64 Int64.max_int))

let _ =
  Global.add_global wasm_mod "max_int64_mut" Type.int64 true
    (Expression.Const.make wasm_mod (Literal.int64 Int64.max_int))

let _ =
  Global.add_global wasm_mod "test_float64_bits" Type.float64 false
    (Expression.Const.make wasm_mod (Literal.float64_bits 0x3FF3AE147AE147AEL))

let _ =
  Table.add_active_element_segment wasm_mod "table" "elem" [ "adder" ]
    (Expression.Const.make wasm_mod (Literal.int32 0l))

let _ = Function.set_start wasm_mod start
let start_func = Function.get_start wasm_mod
let _ = assert (Function.get_name start_func = "start")

let segment : Binaryen.Memory.segment =
  let data = Bytes.of_string "hello" in
  let kind =
    Binaryen.Memory.Active
      { offset = Expression.Const.make wasm_mod (Literal.int32 0l) }
  in
  let size = Bytes.length data in
  { name = "hello"; data; kind; size }

let passive_segment : Binaryen.Memory.segment =
  let data = Bytes.of_string "world" in
  let kind = Binaryen.Memory.Passive in
  let size = Bytes.length data in
  { name = "world"; data; kind; size }

let _ = assert (Memory.has_memory wasm_mod = false)

let _ =
  Memory.set_memory wasm_mod 1 Memory.unlimited "memory"
    [ segment; passive_segment ]
    false false "0"

let _ = assert (Memory.has_memory wasm_mod = true)
let _ = assert (Memory.get_initial wasm_mod "0" = 1)
let _ = assert (Memory.has_max wasm_mod "0" = false)
let _ = assert (Memory.get_max wasm_mod "0" = Memory.unlimited)
let max_memory_wasm_mod = Module.create ()
let _ = Memory.set_memory max_memory_wasm_mod 1 2 "memory" [] false false "0"
let _ = assert (Memory.has_max max_memory_wasm_mod "0" = true)
let _ = assert (Memory.get_max max_memory_wasm_mod "0" = 2)

(* Data_segment.get_num_segments *)
let _ = assert (Data_segment.get_num_segments wasm_mod = 2)

(* Data_segment.get_segment *)
let segment_hello = Data_segment.get_segment wasm_mod "hello"
let segment_world = Data_segment.get_segment wasm_mod "world"
let _ = assert (segment_hello <> None)
let _ = assert (segment_world <> None)
let _ = assert (Data_segment.get_segment wasm_mod "nonexistent" = None)
let segment_hello = Option.get segment_hello
let segment_world = Option.get segment_world

(* Data_segment.get_segment_by_index *)
let _ =
  assert (
    Data_segment.get_segment_name wasm_mod
      (Data_segment.get_segment_by_index wasm_mod 0)
    = "hello")

(* Data_segment.get_segment_name *)
let _ = assert (Data_segment.get_segment_name wasm_mod segment_hello = "hello")

(* Data_segment.get_segment_byte_offset *)
let _ =
  assert (Data_segment.get_segment_byte_offset wasm_mod segment_world = None)

(* Data_segment.get_segment_byte_length *)
let _ = assert (Data_segment.get_segment_byte_length segment_hello = 5)

(* Data_segment.get_segment_passive *)
let _ = assert (Data_segment.get_segment_passive segment_hello = false)

(* Data_segment.get_segment_data *)
let _ =
  assert (
    Bytes.equal
      (Data_segment.get_segment_data wasm_mod segment_world)
      (Bytes.of_string "world"))

(* Call_ref *)
let thunk_type =
  let builder = Type_builder.make 1 in
  Type_builder.set_signature_type builder 0 Type.none Type.none;
  match Type_builder.build_and_dispose builder with
  | Ok [ ty ] -> ty
  | _ -> failwith "failed to build type"

let _ =
  Expression.Call_ref.make wasm_mod
    (Expression.Ref.func wasm_mod "start" thunk_type)
    [] Type.none

let _ = Tag.add_tag wasm_mod "foo" Type.int32 Type.none
let _ = Tag.add_tag wasm_mod "bar" Type.int32 Type.none

(* Exception handling *)
let body =
  Expression.Throw.make wasm_mod "foo"
    [ Expression.Const.make wasm_mod (Literal.int32 1l) ]

let try_catch_1 =
  Expression.Try.make wasm_mod (Some "tc1") body
    [
      ( "foo",
        Expression.Block.make wasm_mod None
          [
            Expression.Drop.make wasm_mod
              (Expression.Pop.make wasm_mod Type.int32);
            Expression.Const.make wasm_mod (Literal.int32 2l);
          ] );
      ( "bar",
        Expression.Block.make wasm_mod None
          [
            Expression.Drop.make wasm_mod
              (Expression.Pop.make wasm_mod Type.int32);
            Expression.Const.make wasm_mod (Literal.int32 3l);
          ] );
    ]
    None

let _ = assert (Expression.Try.get_name try_catch_1 = Some "tc1")
let _ = Expression.Try.set_name try_catch_1 "renamed_tc1"
let _ = assert (Expression.Try.get_name try_catch_1 = Some "renamed_tc1")
let _ = Expression.Try.set_name try_catch_1 "tc1"

let _ =
  assert (
    Expression.get_kind (Expression.Try.get_body try_catch_1)
    = Expression.get_kind body)

let _ = assert (Expression.Try.get_num_catch_tags try_catch_1 = 2)
let _ = assert (Expression.Try.get_num_catch_bodies try_catch_1 = 2)

let try_catch_2 =
  Expression.Try.make wasm_mod (Some "tc2")
    (Expression.Throw.make wasm_mod "foo"
       [ Expression.Const.make wasm_mod (Literal.int32 1l) ])
    [
      ( "foo",
        Expression.Block.make wasm_mod None
          [
            Expression.Drop.make wasm_mod
              (Expression.Pop.make wasm_mod Type.int32);
          ] );
      ( "bar",
        Expression.Block.make wasm_mod None
          [
            Expression.Drop.make wasm_mod
              (Expression.Pop.make wasm_mod Type.int32);
          ] );
    ]
    None

let _ = assert (Expression.Try.get_name try_catch_2 = Some "tc2")

(* Test catch_all *)
let try_catch_all_1 =
  Expression.Try.make wasm_mod (Some "tc3")
    (Expression.Const.make wasm_mod (Literal.int32 1l))
    [
      ( "foo",
        Expression.Block.make wasm_mod None
          [
            Expression.Drop.make wasm_mod
              (Expression.Pop.make wasm_mod Type.int32);
            Expression.Const.make wasm_mod (Literal.int32 2l);
          ] );
    ]
    (Some (Expression.Const.make wasm_mod (Literal.int32 3l)))

let try_table_block =
  Expression.Block.make wasm_mod (Some "tt_catch_dest")
    [
      Expression.Try_table.make wasm_mod
        (Expression.Throw.make wasm_mod "foo"
           [ Expression.Const.make wasm_mod (Literal.int32 1l) ])
        [ (None, "tt_catch_dest", false) ];
    ]

let try_table = Expression.Block.get_child_at try_table_block 0
let _ = assert (Expression.get_kind try_table = Expression.TryTable)
let _ = assert (Expression.Try_table.get_num_catches try_table = 1)
let _ = assert (Expression.Try_table.get_catch_tag_at try_table 0 = None)

let _ =
  assert (Expression.Try_table.get_catch_dest_at try_table 0 = "tt_catch_dest")

let _ = assert (Expression.Try_table.is_catch_ref_at try_table 0 = false)
let _ = assert (Expression.Try_table.has_catch_all try_table = true)

let try_table_scratch =
  Expression.Try_table.make wasm_mod
    (Expression.Nop.make wasm_mod)
    [ (Some "foo", "d0", false); (Some "bar", "d1", true); (None, "d2", true) ]

let _ = assert (Expression.Try_table.get_num_catches try_table_scratch = 3)

let _ =
  assert (Expression.Try_table.get_catch_tag_at try_table_scratch 0 = Some "foo")

let _ =
  assert (Expression.Try_table.get_catch_tag_at try_table_scratch 2 = None)

let _ =
  assert (Expression.Try_table.is_catch_ref_at try_table_scratch 0 = false)

let _ = assert (Expression.Try_table.is_catch_ref_at try_table_scratch 1 = true)
let _ = assert (Expression.Try_table.has_catch_all try_table_scratch = true)

let sent_type_arity index =
  Type.expand (Expression.Try_table.get_sent_type_at try_table_scratch index)
  |> Array.length

let _ = assert (sent_type_arity 0 = 1)
let _ = assert (sent_type_arity 1 = 2)

let i32_exnref_sent_type =
  Expression.Try_table.get_sent_type_at try_table_scratch 1

let _ =
  Expression.Try_table.set_catch_tag_at try_table_scratch 0 (Some "bar")
    Type.int32

let _ =
  assert (Expression.Try_table.get_catch_tag_at try_table_scratch 0 = Some "bar")

let _ =
  Expression.Try_table.set_catch_ref_at try_table_scratch 0 true
    i32_exnref_sent_type

let _ = assert (Expression.Try_table.is_catch_ref_at try_table_scratch 0 = true)
let _ = assert (sent_type_arity 0 = 2)

let _ =
  assert (
    Expression.Try_table.append_catch try_table_scratch (Some "foo") "d3" false
      Type.int32
    = 3)

let _ = assert (Expression.Try_table.get_num_catches try_table_scratch = 4)
let _ = assert (Expression.Try_table.remove_catch_at try_table_scratch 3 = "d3")
let _ = assert (Expression.Try_table.get_num_catches try_table_scratch = 3)

let throw_ref_null =
  Expression.Throw_ref.make wasm_mod
    (Expression.Ref.null wasm_mod (Heap_type.noexn ()))

let _ = assert (Expression.get_kind throw_ref_null = Expression.ThrowRef)

(* Create an imported "write" function i32 (externref, i32, i32) *)
(* Similar to the example here: https://bytecodealliance.org/articles/reference-types-in-wasmtime *)

let _ =
  Import.add_function_import wasm_mod "write" "future-wasi" "write"
    (Type.create [| Type.anyref; Type.int32; Type.int32 |])
    Type.int32

(* Create a function that calls the imported write function *)
let _ =
  Function.add_function wasm_mod "hello" Type.anyref Type.int32 [||]
    (Expression.Call.make wasm_mod "write"
       [
         Expression.Local_get.make wasm_mod 0 Type.anyref;
         Expression.Const.make wasm_mod (Literal.int32 0l);
         Expression.Const.make wasm_mod (Literal.int32 1l);
       ]
       Type.int32)

(* Create a function with try *)
let _ =
  Function.add_function wasm_mod "try" Type.none Type.none [||]
    (Expression.Block.make wasm_mod (Some "blk")
       [
         Expression.Drop.make wasm_mod try_catch_1;
         try_catch_2;
         Expression.Drop.make wasm_mod try_catch_all_1;
       ])

let _ =
  Function.add_function wasm_mod "try_table" Type.none Type.none [||]
    (Expression.Block.make wasm_mod (Some "tt_blk")
       [ try_table_block; throw_ref_null ])

let _ = Export.add_function_export wasm_mod "hello" "hello"
let _ = Export.add_function_export wasm_mod "try" "try"
let _ = Export.add_function_export wasm_mod "try_table" "try_table"
let _ = Module.validate wasm_mod

(* Create a function that does gc *)
let _ =
  let array_u8_type =
    let builder = Type_builder.make 1 in
    Type_builder.set_array_type builder 0 Type.int32 Packed_type.int8 true;
    match Type_builder.build_and_dispose builder with
    | Ok [ ty ] -> ty
    | _ -> failwith "failed to make array type"
  in
  let list_type =
    let builder = Type_builder.make 1 in
    let temp_heap_type = Type_builder.get_temp_heap_type builder 0 in
    let temp_ref_type =
      Type_builder.get_temp_ref_type builder temp_heap_type true
    in
    Type_builder.set_struct_type builder 0
      [
        Type_builder.
          {
            type_ = Type.i31ref;
            packed_type = Packed_type.not_packed;
            mutable_ = false;
          };
        Type_builder.
          {
            type_ = temp_ref_type;
            packed_type = Packed_type.not_packed;
            mutable_ = false;
          };
      ];
    match Type_builder.build_and_dispose builder with
    | Ok [ ty ] -> ty
    | _ -> failwith "failed to make list type"
  in
  let i32 v = Expression.Const.make wasm_mod (Literal.int32 v) in
  let i31 v = Expression.I31.make wasm_mod (i32 v) in
  let cons first rest =
    Expression.Struct.new_ wasm_mod (Some [ first; rest ]) list_type
  in
  let empty () = Expression.Ref.null wasm_mod list_type in
  Function.add_function wasm_mod "gc" Type.anyref
    (Type.create [| Type.anyref; Type.anyref |])
    [|
      Type.from_heap_type array_u8_type false;
      Type.from_heap_type list_type false;
    |]
    (Expression.Block.make wasm_mod (Some "gc_block")
       [
         Expression.Local_set.make wasm_mod 1
           (Expression.Array.new_fixed wasm_mod array_u8_type
              [ i32 0l; i32 255l ]);
         Expression.Array.set wasm_mod
           (Expression.Local_get.make wasm_mod 1
              (Type.from_heap_type array_u8_type false))
           (i32 1l) (i32 42l);
         Expression.Local_set.make wasm_mod 2
           (cons
              (Expression.Ref.cast wasm_mod
                 (Expression.Local_get.make wasm_mod 0 Type.anyref)
                 Type.i31ref)
              (cons (i31 1l) (cons (i31 2l) (cons (i31 3l) (empty ())))));
         Expression.Tuple_make.make wasm_mod
           [
             Expression.Local_get.make wasm_mod 1
               (Type.from_heap_type array_u8_type false);
             Expression.Local_get.make wasm_mod 2
               (Type.from_heap_type list_type false);
           ];
       ])

let _ = Export.add_function_export wasm_mod "gc" "gc"
let _ = assert (Module.validate wasm_mod == 1)

(* Test Heap_type.set_type_name and Heap_type.set_field_name *)
let list_type =
  let builder = Type_builder.make 1 in
  let temp_heap_type = Type_builder.get_temp_heap_type builder 0 in
  let temp_ref_type =
    Type_builder.get_temp_ref_type builder temp_heap_type true
  in
  Type_builder.set_struct_type builder 0
    [
      Type_builder.
        {
          type_ = Type.i31ref;
          packed_type = Packed_type.not_packed;
          mutable_ = false;
        };
      Type_builder.
        {
          type_ = temp_ref_type;
          packed_type = Packed_type.not_packed;
          mutable_ = false;
        };
    ];
  match Type_builder.build_and_dispose builder with
  | Ok [ ty ] -> ty
  | _ -> failwith "failed to make list type"

let _ = Heap_type.set_type_name wasm_mod list_type "List"
let _ = Heap_type.set_field_name wasm_mod list_type 0 "head"
let _ = Heap_type.set_field_name wasm_mod list_type 1 "tail"

(* Shouldn't actually do anything since we aren't doing function renames *)
let _ = Module.update_maps wasm_mod

(* Finally, we print 3 versions of the module to be checked against test.expected *)

(* 1. Print the the module as-is *)

let _ = Module.print wasm_mod

(* 2. Optimize, then print the module *)

let _ = Module.optimize wasm_mod
let _ = Module.print wasm_mod

(* 3. Copy previous module bytes into new module, validate, and print *)

let byts, no_sourcemap = Module.write wasm_mod None
let _ = assert (no_sourcemap = None)
let _, sourcemap = Module.write wasm_mod (Some "test.wasm.map")

let _ =
  assert (
    sourcemap = Some {|{"version":3,"sources":[],"names":[],"mappings":""}|})

let new_mod = Module.read byts

let new_mod_with_features =
  Module.read_with_features byts [ Module.Feature.all ]

let _ =
  Module.run_passes new_mod
    [
      Passes.generate_global_effects;
      Passes.name_types;
      Passes.merge_similar_functions;
      Passes.spill_pointers;
      Passes.gufa;
      Passes.gufa_optimizing;
      Passes.reorder_globals;
      Passes.optimize_casts;
      Passes.multi_memory_lowering;
      Passes.monomorphize;
      Passes.signext_lowering;
      Passes.discard_global_effects;
      Passes.strip_eh;
    ]

let _ =
  Module.set_features new_mod
    [
      Module.Feature.mvp;
      Module.Feature.atomics;
      Module.Feature.mutable_globals;
      Module.Feature.nontrapping_fp_to_int;
      Module.Feature.simd128;
      Module.Feature.bulk_memory;
      Module.Feature.sign_ext;
      Module.Feature.exception_handling;
      Module.Feature.tail_call;
      Module.Feature.reference_types;
      Module.Feature.multivalue;
      Module.Feature.gc;
      Module.Feature.memory64;
      Module.Feature.relaxed_simd;
      Module.Feature.extended_const;
      Module.Feature.strings;
      Module.Feature.multi_memory;
      Module.Feature.stack_switching;
      Module.Feature.shared_everything;
      Module.Feature.fp16;
      Module.Feature.bulk_memory_opt;
      Module.Feature.call_indirect_overlong;
      Module.Feature.all;
    ]

let _ = assert (Module.validate new_mod == 1)
let _ = Module.print new_mod
let _ = Module.print_stack_ir new_mod
let _ = Module.validate new_mod_with_features

(* Dispose the modules 👋 *)

let _ = Module.dispose wasm_mod
let _ = Module.dispose new_mod
let _ = Module.dispose new_mod_with_features
