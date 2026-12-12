type t

type kind =
  | Invalid
  | Nop
  | Block
  | If
  | Loop
  | Break
  | Switch
  | Call
  | CallIndirect
  | LocalGet
  | LocalSet
  | GlobalGet
  | GlobalSet
  | Load
  | Store
  | AtomicRMW
  | AtomicCmpxchg
  | AtomicWait
  | AtomicNotify
  | AtomicFence
  | SIMDExtract
  | SIMDReplace
  | SIMDShuffle
  | SIMDTernary
  | SIMDShift
  | SIMDLoad
  | SIMDLoadStoreLane
  | MemoryInit
  | DataDrop
  | MemoryCopy
  | MemoryFill
  | Const
  | Unary
  | Binary
  | Select
  | Drop
  | Return
  | MemorySize
  | MemoryGrow
  | Unreachable
  | Pop
  | RefNull
  | RefIs
  | RefFunc
  | RefEq
  | Try
  | Throw
  | Rethrow
  | TryTable
  | ThrowRef
  | TupleMake
  | TupleExtract
  | I31New
  | I31Get
  | CallRef
  | RefTest
  | RefCast
  | BrOn
  | StructNew
  | StructGet
  | StructSet
  | ArrayNew
  | ArrayGet
  | ArraySet
  | ArrayLen
  | RefAs

val get_kind : t -> kind
val print : t -> unit
val finalize : t -> unit
val copy : t -> Module.t -> t

(* Expression operations *)

module Block : sig
  val make : ?return_type:Type.t -> Module.t -> string option -> t list -> t
  val get_name : t -> string option
  val set_name : t -> string -> unit
  val get_num_children : t -> int
  val get_child_at : t -> int -> t
  val set_child_at : t -> int -> t -> unit
  val append_child : t -> t -> int
  val insert_child_at : t -> int -> t -> unit
  val remove_child_at : t -> int -> t
end

module If : sig
  val make : Module.t -> t -> t -> t -> t
  val get_condition : t -> t
  val set_condition : t -> t -> unit
  val get_if_true : t -> t
  val set_if_true : t -> t -> unit
  val get_if_false : t -> t option
  val set_if_false : t -> t -> unit
end

module Loop : sig
  val make : Module.t -> string -> t -> t
  val get_name : t -> string
  val set_name : t -> string -> unit
  val get_body : t -> t
  val set_body : t -> t -> unit
end

module Break : sig
  val make : Module.t -> string -> t -> t -> t
  val get_name : t -> string
  val set_name : t -> string -> unit
  val get_condition : t -> t option
  val set_condition : t -> t -> unit
  val get_value : t -> t option
  val set_value : t -> t -> unit
end

module Switch : sig
  val make : Module.t -> string list -> string -> t -> t -> t
  val get_num_names : t -> int
  val get_name_at : t -> int -> string
  val set_name_at : t -> int -> string -> unit
  val append_name : t -> string -> int
  val insert_name_at : t -> int -> string -> unit
  val remove_name_at : t -> int -> string
  val get_default_name : t -> string option
  val set_default_name : t -> string -> unit
  val get_condition : t -> t
  val set_condition : t -> t -> unit
  val get_value : t -> t option
  val set_value : t -> t -> unit
end

module Call : sig
  val make : Module.t -> string -> t list -> Type.t -> t
  val make_return : Module.t -> string -> t list -> Type.t -> t
  val get_target : t -> string
  val set_target : t -> string -> unit
  val get_num_operands : t -> int
  val get_operand_at : t -> int -> t
  val set_operand_at : t -> int -> t -> unit
  val append_operand : t -> t -> int
  val insert_operand_at : t -> int -> t -> unit
  val remove_operand_at : t -> int -> t
  val is_return : t -> bool
  val set_return : t -> bool -> unit
end

module Call_indirect : sig
  val make : Module.t -> string -> t -> t list -> Type.t -> Type.t -> t
  val make_return : Module.t -> string -> t -> t list -> Type.t -> Type.t -> t
  val get_target : t -> t
  val set_target : t -> t -> unit
  val get_table : t -> string
  val set_table : t -> string -> unit
  val get_num_operands : t -> int
  val get_operand_at : t -> int -> t
  val set_operand_at : t -> int -> t -> unit
  val append_operand : t -> t -> int
  val insert_operand_at : t -> int -> t -> unit
  val remove_operand_at : t -> int -> t
  val is_return : t -> bool
  val set_return : t -> bool -> unit
end

module Call_ref : sig
  val make : Module.t -> t -> t list -> Type.t -> t
  val make_return : Module.t -> t -> t list -> Type.t -> t
  val get_target : t -> t
  val set_target : t -> t -> unit
  val get_num_operands : t -> int
  val get_operand_at : t -> int -> t
  val set_operand_at : t -> int -> t -> unit
  val append_operand : t -> t -> int
  val insert_operand_at : t -> int -> t -> unit
  val remove_operand_at : t -> int -> t
  val is_return : t -> bool
  val set_return : t -> bool -> unit
end

module Local_get : sig
  val make : Module.t -> int -> Type.t -> t
end

module Local_set : sig
  val make : Module.t -> int -> t -> t
  val get_value : t -> t
  val set_value : t -> t -> unit
end

module Local_tee : sig
  val make : Module.t -> int -> t -> Type.t -> t
end

module Global_get : sig
  val make : Module.t -> string -> Type.t -> t
  val get_name : t -> string
  val set_name : t -> string -> unit
end

module Global_set : sig
  val make : Module.t -> string -> t -> t
  val get_name : t -> string
  val set_name : t -> string -> unit
  val get_value : t -> t
  val set_value : t -> t -> unit
end

module Load : sig
  val make :
    Module.t -> int -> ?signed:bool -> int -> int -> Type.t -> t -> string -> t

  val get_ptr : t -> t
  val set_ptr : t -> t -> unit
end

module Store : sig
  val make : Module.t -> int -> int -> int -> t -> t -> Type.t -> string -> t
  val get_ptr : t -> t
  val set_ptr : t -> t -> unit
  val get_value : t -> t
  val set_value : t -> t -> unit
end

module Const : sig
  val make : Module.t -> Literal.t -> t
end

module Unary : sig
  val make : Module.t -> Op.t -> t -> t
  val get_value : t -> t
  val set_value : t -> t -> unit
end

module Binary : sig
  val make : Module.t -> Op.t -> t -> t -> t
  val get_left : t -> t
  val set_left : t -> t -> unit
  val get_right : t -> t
  val set_right : t -> t -> unit
end

module Select : sig
  val make : Module.t -> t -> t -> t -> t
  val get_if_true : t -> t
  val set_if_true : t -> t -> unit
  val get_if_false : t -> t
  val set_if_false : t -> t -> unit
  val get_condition : t -> t
  val set_condition : t -> t -> unit
end

module Drop : sig
  val make : Module.t -> t -> t
  val get_value : t -> t
  val set_value : t -> t -> unit
end

module Return : sig
  val make : Module.t -> t -> t
  val get_value : t -> t option
  val set_value : t -> t -> unit
end

module Memory_size : sig
  val make : Module.t -> string -> bool -> t
end

module Memory_grow : sig
  val make : Module.t -> t -> string -> bool -> t
  val get_delta : t -> t
  val set_delta : t -> t -> unit
end

module Memory_init : sig
  val make : Module.t -> string -> t -> t -> t -> string -> t
  val get_segment : t -> string
  val set_segment : t -> string -> unit
  val get_dest : t -> t
  val set_dest : t -> t -> unit
  val get_offset : t -> t
  val set_offset : t -> t -> unit
  val get_size : t -> t
  val set_size : t -> t -> unit
end

module Data_drop : sig
  val make : Module.t -> string -> t
  val get_segment : t -> string
  val set_segment : t -> string -> unit
end

module Memory_copy : sig
  val make : Module.t -> t -> t -> t -> string -> string -> t
  val get_dest : t -> t
  val set_dest : t -> t -> unit
  val get_source : t -> t
  val set_source : t -> t -> unit
  val get_size : t -> t
  val set_size : t -> t -> unit
end

module Memory_fill : sig
  val make : Module.t -> t -> t -> t -> string -> t
  val get_dest : t -> t
  val set_dest : t -> t -> unit
  val get_value : t -> t
  val set_value : t -> t -> unit
  val get_size : t -> t
  val set_size : t -> t -> unit
end

module Tuple_make : sig
  val make : Module.t -> t list -> t
  val get_num_operands : t -> int
  val get_operand_at : t -> int -> t
  val set_operand_at : t -> int -> t -> unit
  val append_operand : t -> t -> int
  val insert_operand_at : t -> int -> t -> unit
  val remove_operand_at : t -> int -> t
end

module Tuple_extract : sig
  val make : Module.t -> t -> int -> t
  val get_tuple : t -> t
  val set_tuple : t -> t -> unit
end

module Nop : sig
  val make : Module.t -> t
end

module Unreachable : sig
  val make : Module.t -> t
end

module Pop : sig
  val make : Module.t -> Type.t -> t
end

module SIMD_extract : sig
  val make : Module.t -> Op.t -> t -> int -> t
end

module SIMD_replace : sig
  val make : Module.t -> Op.t -> t -> int -> t -> t
end

module SIMD_shuffle : sig
  val make : Module.t -> t -> t -> int array -> t
end

module SIMD_ternary : sig
  val make : Module.t -> Op.t -> t -> t -> t -> t
end

module SIMD_shift : sig
  val make : Module.t -> Op.t -> t -> t -> t
end

module SIMD_load : sig
  val make : Module.t -> Op.t -> int -> int -> t -> string -> t
end

module SIMD_load_store_lane : sig
  val make : Module.t -> Op.t -> int -> int -> int -> t -> t -> string -> t
end

module I31 : sig
  val make : Module.t -> t -> t
  (** Module, value *)

  val get : Module.t -> t -> bool -> t
  (** Module, i31, is_signed *)
end

module Null : sig
  val make : unit -> t
end

module Ref : sig
  val null : Module.t -> Heap_type.t -> t
  (** Module, type *)

  val is_null : Module.t -> t -> t
  (** Module, value *)

  val as_ : Module.t -> Op.t -> t -> t
  (** Module, op, value *)

  val func : Module.t -> string -> Heap_type.t -> t
  (** Module, func, type *)

  val eq : Module.t -> t -> t -> t
  (** Module, left, right *)

  val test : Module.t -> t -> Type.t -> t
  (** Module, value, type *)

  val cast : Module.t -> t -> Type.t -> t
  (** Module, value, type *)
end

module BrOn : sig
  val make : Module.t -> Op.t -> string -> t -> Type.t -> t
  (** Module, op, label, value, type *)
end

module Struct : sig
  val new_ : Module.t -> t list option -> Heap_type.t -> t
  (** Mdoule, operands, type *)

  val get : Module.t -> int -> t -> Type.t -> bool -> t
  (** Module, index, struct, type, signed *)

  val set : Module.t -> int -> t -> t -> t
  (** Module, index, struct, value *)
end

module Array : sig
  val new_ : Module.t -> Heap_type.t -> t -> t -> t
  (** Module, type, size, init *)

  val new_data : Module.t -> Heap_type.t -> string -> t -> t -> t
  (** Module, type, data name, offset, size *)

  val new_elem : Module.t -> Heap_type.t -> string -> t -> t -> t
  (** Module, type, seg, offset, size *)

  val new_fixed : Module.t -> Heap_type.t -> t list -> t
  (** Module, type, values *)

  val get : Module.t -> t -> t -> Type.t -> bool -> t
  (** Module, array, index, type, signed *)

  val set : Module.t -> t -> t -> t -> t
  (** Module, array, index, value *)

  val len : Module.t -> t -> t
  (** Module, array *)

  val fill : Module.t -> t -> t -> t -> t -> t
  (** Module, array, index, value, offset *)

  val copy : Module.t -> t -> t -> t -> t -> t -> t
  (** Module, dest, dest index, src, src index, length *)

  val init_data : Module.t -> string -> t -> t -> t -> t -> t
  (** Module, name, ref, index, offset, size *)

  val init_elem : Module.t -> string -> t -> t -> t -> t -> t
  (** Module, seg, ref, index, offset, size *)
end

module String : sig
  val make : Module.t -> string -> t
  (** Module, value *)
end

(** Bindings for `try` instruction. *)
module Try : sig
  val make :
    Module.t -> string option -> t -> (string * t) list -> t option -> t
  (** Module, name, body, catch clauses, catch all *)

  val get_name : t -> string option
  (** expr *)

  val set_name : t -> string -> unit
  (** expr, name *)

  val get_body : t -> t
  (** expr *)

  val set_body : t -> t -> unit
  (** expr, bodyExpr *)

  val get_num_catch_tags : t -> int
  (** expr *)

  val get_num_catch_bodies : t -> int
  (** expr *)

  val get_catch_tag_at : t -> int -> string
  (** expr, index *)

  val set_catch_tag_at : t -> int -> string -> unit
  (** expr, index, catchTag *)

  val append_catch_tag : t -> string -> int
  (** expr, catchTag *)

  val insert_catch_tag_at : t -> int -> string -> unit
  (** expr, index, catchTag *)

  val remove_catch_tag_at : t -> int -> string
  (** expr, index *)

  val get_catch_body_at : t -> int -> t
  (** expr, index *)

  val set_catch_body_at : t -> int -> t -> unit
  (** expr, index, catchExpr *)

  val append_catch_body : t -> t -> int
  (** expr, catchExpr *)

  val insert_catch_body_at : t -> int -> t -> unit
  (** expr, index, catchExpr *)

  val remove_catch_body_at : t -> int -> t
  (** expr, index *)

  val has_catch_all : t -> bool
  (** expr *)
end

module Throw : sig
  val make : Module.t -> string -> t list -> t
  (** Module, tag, operands *)

  val get_tag : t -> string
  (** expr *)

  val set_tag : t -> string -> unit
  (** expr, tagName *)

  val get_num_operands : t -> int
  (** expr *)

  val get_operand_at : t -> int -> t
  (** expr, index *)

  val set_operand_at : t -> int -> t -> unit
  (** expr, index, operandExpr *)

  val append_operand : t -> t -> int
  (** expr, operandExpr *)

  val insert_operand_at : t -> int -> t -> unit
  (** expr, index, operandExpr *)

  val remove_operand_at : t -> int -> t
  (** expr, index *)
end

module Try_table : sig
  val make : Module.t -> t -> (string option * string * bool) list -> t
  (** Module, body, catch clauses *)

  val get_body : t -> t
  (** expr *)

  val set_body : t -> t -> unit
  (** expr, bodyExpr *)

  val get_num_catches : t -> int
  (** expr *)

  val get_catch_tag_at : t -> int -> string option
  (** expr, index *)

  val set_catch_tag_at : t -> int -> string option -> Type.t -> unit
  (** expr, index, catchTag, sentType *)

  val get_catch_dest_at : t -> int -> string
  (** expr, index *)

  val set_catch_dest_at : t -> int -> string -> unit
  (** expr, index, catchDest *)

  val is_catch_ref_at : t -> int -> bool
  (** expr, index *)

  val set_catch_ref_at : t -> int -> bool -> Type.t -> unit
  (** expr, index, catchRef, sentType *)

  val get_sent_type_at : t -> int -> Type.t
  (** expr, index *)

  val append_catch : t -> string option -> string -> bool -> Type.t -> int
  (** expr, catchTag, catchDest, catchRef, sentType *)

  val insert_catch_at :
    t -> int -> string option -> string -> bool -> Type.t -> unit
  (** expr, index, catchTag, catchDest, catchRef, sentType *)

  val remove_catch_at : t -> int -> string
  (** expr, index *)

  val has_catch_all : t -> bool
  (** expr *)
end

module Throw_ref : sig
  val make : Module.t -> t -> t
  (** Module, exnref *)

  val get_exnref : t -> t
  (** expr *)

  val set_exnref : t -> t -> unit
  (** expr, exnrefExpr *)
end

module Table : sig
  val get : Module.t -> string -> t -> Type.t -> t
  (** Module, name, index, type *)

  val set : Module.t -> string -> t -> t -> t
  (** Module, name, index, value *)

  val size : Module.t -> string -> t
  (** Module, name *)

  val grow : Module.t -> string -> t -> t -> t
  (** Module, name, value, delta *)
end

module Table_get : sig
  val get_table : t -> string
  (** Gets the name of the table being accessed by a `Table.get` expression. *)

  val set_table : t -> string -> unit
  (** Gets the name of the table being accessed by a `Table.get` expression. *)

  val get_index : t -> t
  (** Gets the index expression of a `Table.get` expression. *)

  val set_index : t -> t -> unit
  (** Gets the index expression of a `Table.get` expression. *)
end

module Table_set : sig
  val get_table : t -> string
  (** Gets the name of the table being accessed by a `Table.set` expression. *)

  val set_table : t -> string -> unit
  (** Sets the name of the table being accessed by a `Table.set` expression. *)

  val get_index : t -> t
  (** Gets the index expression of a `Table.set` expression. *)

  val set_index : t -> t -> unit
  (** Sets the index expression of a `Table.set` expression. *)

  val get_value : t -> t
  (** Gets the value expression of a `Table.set` expression. *)

  val set_value : t -> t -> unit
  (** Sets the value expression of a `Table.set` expression. *)
end

module Table_size : sig
  val get_table : t -> string
  (** Gets the name of the table being accessed by a `Table.size` expression. *)

  val set_table : t -> string -> unit
  (** Sets the name of the table being accessed by a `Table.size` expression. *)
end

module Table_grow : sig
  val get_table : t -> string
  (** Gets the name of the table being accessed by a `Table.grow` expression. *)

  val set_table : t -> string -> unit
  (** Gets the name of the table being accessed by a `Table.grow` expression. *)

  val get_value : t -> t
  (** Gets the value expression of a `Table.grow` expression. *)

  val set_value : t -> t -> unit
  (** Sets the value expression of a `Table.grow` expression. *)

  val get_delta : t -> t
  (** Gets the delta of a `Table.grow` expression. *)

  val set_delta : t -> t -> unit
  (** Sets the delta of a `Table.grow` expression. *)
end
