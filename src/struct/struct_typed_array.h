/*
File:   struct_typed_array.h
Author: Taylor Robbins
Date:   03\28\2025
Description:
	** Defines macros that help generate a VarArray-like structure and API for a
	** type using a single macro invocation. This allows each structure and API
	** to be truly type aware and safe, but it also requires each type that is going
	** to have an array for it be defined ONLY once, and the generated code can be
	** a bit hard to debug. Generally we prefer using VarArray instead of these typed
	** arrays but sometimes these typed arrays are more useful. Also the clay.h layout
	** library uses these arrays pretty extensively
*/

// Usage: Doing DECLARE_AND_IMPLEMENT_TYPED_ARRAY(int, ArrayInt); will generate the following API
//  (declaration and implementation, use DECLARE_TYPED_ARRAY and IMPLEMENT_TYPED_ARRAY if you want to separate declaration for a header and implementation for a source file)
// void     ArrayInt_Free(ArrayInt* array, Arena* arena);
// ArrayInt ArrayInt_Init(uxx initialCapacity, Arena* arena);
// int*     ArrayInt_Get(ArrayInt* array, uxx index);
// int      ArrayInt_GetValue(ArrayInt* array, uxx index);
// int*     ArrayInt_Add(ArrayInt* array, int item);
// int*     ArrayIntSlice_Get(ArrayIntSlice* slice, uxx index);
// int      ArrayInt_RemoveSwapback(ArrayInt* array, uxx index);
// void     ArrayInt_Set(ArrayInt* array, uxx index, int value);

#ifndef _STRUCT_TYPED_ARRAY_H
#define _STRUCT_TYPED_ARRAY_H

#include "base/base_defines_check.h"
#include "base/base_typedefs.h"
#include "base/base_macros.h"
#include "base/base_assert.h"
#include "mem/mem_arena.h"

// +--------------------------------------------------------------+
// |                            Macros                            |
// +--------------------------------------------------------------+
// The below functions define array bounds checking and convenience functions for a provided type.
#define DECLARE_TYPED_ARRAY_FUNCTIONS_DECOR(elementType, arrayStructName, functionDecor)         \
functionDecor void arrayStructName##_Free(arrayStructName* array, Arena* arena);                 \
functionDecor arrayStructName arrayStructName##_Init(uxx initialCapacity, Arena* arena);         \
functionDecor elementType* arrayStructName##_Get(arrayStructName* array, uxx index);             \
functionDecor elementType arrayStructName##_GetValue(arrayStructName* array, uxx index);         \
functionDecor elementType* arrayStructName##_Add(arrayStructName* array, elementType item);      \
functionDecor elementType* arrayStructName##Slice_Get(arrayStructName##Slice* slice, uxx index); \
functionDecor elementType arrayStructName##_RemoveSwapback(arrayStructName* array, uxx index);   \
functionDecor void arrayStructName##_Set(arrayStructName* array, uxx index, elementType value);
//TODO: Redo this API: 
//  Free_##arrayStructName
//  Init_##arrayStructName
//  Empty_##arrayStructName
//  Grow_##arrayStructName
//  Get_##arrayStructName
//  GetValue_##arrayStructName
//  InsertItems_##arrayStructName
//  InsertItem_##arrayStructName
//  AddItems_##arrayStructName
//  AddItem_##arrayStructName
//  InsertValues_##arrayStructName
//  InsertValue_##arrayStructName
//  AddValues_##arrayStructName
//  AddValue_##arrayStructName
//  Append_##arrayStructName
//  RemoveItems_##arrayStructName
//  RemoveItem_##arrayStructName
//  RemoveItemsSwap_##arrayStructName
//  RemoveItemSwap_##arrayStructName
//  PopItems_##arrayStructName
//  PopItem_##arrayStructName
//  FirstItem_##arrayStructName
//  LastItem_##arrayStructName
//  FirstValue_##arrayStructName
//  LastValue_##arrayStructName
//  GetSlice_##arrayStructName
//  GetSlice_##arrayStructName##Slice
//  Get_##arrayStructName##Slice
//  GetValue_##arrayStructName##Slice

#define IMPLEMENT_TYPED_ARRAY_FUNCTIONS_DECOR(elementType, arrayStructName, functionDecor)                 \
elementType arrayStructName##_DEFAULT = ZEROED;                                                            \
functionDecor void arrayStructName##_Free(arrayStructName* array, Arena* arena)                            \
{                                                                                                          \
	NotNull(array);                                                                                        \
	NotNull(arena);                                                                                        \
	if (array->items != nullptr)                                                                           \
	{                                                                                                      \
		if (CanArenaFree(arena)) { FreeArray(elementType, arena, array->allocLength, array->items); }      \
		array->items = nullptr;                                                                            \
	}                                                                                                      \
	array->allocLength = 0;                                                                                \
	array->length = 0;                                                                                     \
}                                                                                                          \
functionDecor arrayStructName arrayStructName##_Init(uxx initialCapacity, Arena* arena)                    \
{                                                                                                          \
	return NEW_STRUCT(arrayStructName) {                                                                   \
		.length = 0,                                                                                       \
		.allocLength = initialCapacity,                                                                    \
		.items = AllocArray(elementType, arena, initialCapacity)                                           \
	};                                                                                                     \
}                                                                                                          \
functionDecor elementType* arrayStructName##_Get(arrayStructName* array, uxx index)                        \
{                                                                                                          \
	return TypedArrayRangeCheck(index, array->length) ? &array->items[index] : &arrayStructName##_DEFAULT; \
}                                                                                                          \
functionDecor elementType arrayStructName##_GetValue(arrayStructName* array, uxx index)                    \
{                                                                                                          \
	return TypedArrayRangeCheck(index, array->length) ? array->items[index] : arrayStructName##_DEFAULT;   \
}                                                                                                          \
functionDecor elementType* arrayStructName##_Add(arrayStructName* array, elementType item)                 \
{                                                                                                          \
	if (TypedArrayCapacityCheck(array->length, array->allocLength))                                        \
	{                                                                                                      \
		array->items[array->length++] = item;                                                              \
		return &array->items[array->length - 1];                                                           \
	}                                                                                                      \
	return &arrayStructName##_DEFAULT;                                                                     \
}                                                                                                          \
functionDecor elementType* arrayStructName##Slice_Get(arrayStructName##Slice* slice, uxx index)            \
{                                                                                                          \
    return TypedArrayRangeCheck(index, slice->length) ? &slice->items[index] : &arrayStructName##_DEFAULT; \
}                                                                                                          \
functionDecor elementType arrayStructName##_RemoveSwapback(arrayStructName* array, uxx index)              \
{                                                                                                          \
	if (TypedArrayRangeCheck(index, array->length))                                                        \
	{                                                                                                      \
		array->length--;                                                                                   \
		elementType removed = array->items[index];                                                         \
		array->items[index] = array->items[array->length];                                                 \
		return removed;                                                                                    \
	}                                                                                                      \
	return arrayStructName##_DEFAULT;                                                                      \
}                                                                                                          \
functionDecor void arrayStructName##_Set(arrayStructName* array, uxx index, elementType value)             \
{                                                                                                          \
	if (TypedArrayRangeCheck(index, array->allocLength))                                                   \
	{                                                                                                      \
		array->items[index] = value;                                                                       \
		array->length = index < array->length ? array->length : index + 1;                                 \
	}                                                                                                      \
}

//TODO: Somehow we should make it so we can add semicolon after this macro and not have the compiler complain! This would make our syntax highlighting better in Sublime
#define DECLARE_TYPED_ARRAY_DECOR(elementType, arrayStructName, functionDecor)   \
typedef plex                                                                     \
{                                                                                \
    uxx length;                                                                  \
    uxx allocLength;                                                             \
    elementType* items;                                                          \
} arrayStructName;                                                               \
typedef plex                                                                     \
{                                                                                \
    uxx length;                                                                  \
    elementType* items;                                                          \
} arrayStructName##Slice;                                                        \
DECLARE_TYPED_ARRAY_FUNCTIONS_DECOR(elementType, arrayStructName, functionDecor)

#define IMPLEMENT_TYPED_ARRAY_DECOR(elementType, arrayStructName, functionDecor)   \
IMPLEMENT_TYPED_ARRAY_FUNCTIONS_DECOR(elementType, arrayStructName, functionDecor)

#define DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(elementType, arrayStructName, functionDecor) \
DECLARE_TYPED_ARRAY_DECOR(elementType, arrayStructName, functionDecor)                       \
IMPLEMENT_TYPED_ARRAY_DECOR(elementType, arrayStructName, functionDecor)

#define DECLARE_TYPED_ARRAY_FUNCTIONS(type, arrayStructName)            DECLARE_TYPED_ARRAY_FUNCTIONS_DECOR(type, arrayStructName, )
#define IMPLEMENT_TYPED_ARRAY_FUNCTIONS(type, arrayStructName)          IMPLEMENT_TYPED_ARRAY_FUNCTIONS_DECOR(type, arrayStructName, )
#define DECLARE_TYPED_ARRAY(elementType, arrayStructName)               DECLARE_TYPED_ARRAY_DECOR(elementType, arrayStructName, )
#define IMPLEMENT_TYPED_ARRAY(elementType, arrayStructName)             IMPLEMENT_TYPED_ARRAY_DECOR(elementType, arrayStructName, )
#define DECLARE_AND_IMPLEMENT_TYPED_ARRAY(elementType, arrayStructName) DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(elementType, arrayStructName, )

// +--------------------------------------------------------------+
// |                 Header Function Declarations                 |
// +--------------------------------------------------------------+
#if !PIG_CORE_IMPLEMENTATION
	bool TypedArrayRangeCheck(uxx index, uxx length);
	bool TypedArrayCapacityCheck(uxx length, uxx allocLength);
	DECLARE_TYPED_ARRAY(unsigned int, ArrayUInt)
	DECLARE_TYPED_ARRAY(int,          ArrayInt)
	DECLARE_TYPED_ARRAY(i8,           ArrayI8)
	DECLARE_TYPED_ARRAY(i16,          ArrayI16)
	DECLARE_TYPED_ARRAY(i32,          ArrayI32)
	DECLARE_TYPED_ARRAY(i64,          ArrayI64)
	DECLARE_TYPED_ARRAY(ixx,          ArrayIXX)
	DECLARE_TYPED_ARRAY(u8,           ArrayU8)
	DECLARE_TYPED_ARRAY(u16,          ArrayU16)
	DECLARE_TYPED_ARRAY(u32,          ArrayU32)
	DECLARE_TYPED_ARRAY(u64,          ArrayU64)
	DECLARE_TYPED_ARRAY(uxx,          ArrayUXX)
	DECLARE_TYPED_ARRAY(bool,         ArrayBool)
	DECLARE_TYPED_ARRAY(char,         ArrayChar)
	DECLARE_TYPED_ARRAY(void*,        ArrayPntr)
	DECLARE_TYPED_ARRAY(char*,        ArrayCharPntr)
#endif

// +--------------------------------------------------------------+
// |                   Function Implementations                   |
// +--------------------------------------------------------------+
#if PIG_CORE_IMPLEMENTATION

PEXP bool TypedArrayRangeCheck(uxx index, uxx length)
{
	if (index < length) { return true; }
	AssertMsg(index < length, "Clay attempted to make an out of bounds array access. This is an internal error and is likely a bug.");
	return false;
}

PEXP bool TypedArrayCapacityCheck(uxx length, uxx allocLength)
{
	if (length < allocLength) { return true; }
	AssertMsg(length < allocLength, "Clay attempted to make an out of bounds array access. This is an internal error and is likely a bug.");
	return false;
}

// +--------------------------------------------------------------+
// |                      Basic Array Types                       |
// +--------------------------------------------------------------+

// |          ArrayUInt           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(unsigned int, ArrayUInt, PEXP)
// |           ArrayInt           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(int,          ArrayInt,  PEXP)

// |           ArrayI8            |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(i8,  ArrayI8,  PEXP)
// |           ArrayI16           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(i16, ArrayI16, PEXP)
// |           ArrayI32           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(i32, ArrayI32, PEXP)
// |           ArrayI64           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(i64, ArrayI64, PEXP)
// |           ArrayIXX           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(ixx, ArrayIXX, PEXP)
// |           ArrayU8            |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(u8,  ArrayU8,  PEXP)
// |           ArrayU16           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(u16, ArrayU16, PEXP)
// |           ArrayU32           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(u32, ArrayU32, PEXP)
// |           ArrayU64           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(u64, ArrayU64, PEXP)
// |           ArrayUXX           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(uxx, ArrayUXX, PEXP)

// |          ArrayBool           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(bool,  ArrayBool, PEXP)
// |          ArrayChar           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(char,  ArrayChar, PEXP)
// |          ArrayPntr           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(void*, ArrayPntr, PEXP)
// |        ArrayCharPntr         |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(char*, ArrayCharPntr, PEXP)
typedef ArrayCharPntr ArrayCStr;

#endif //PIG_CORE_IMPLEMENTATION

#endif //  _STRUCT_TYPED_ARRAY_H

#if defined(_STRUCT_STRING_H) && defined(_STRUCT_TYPED_ARRAY_H)
#include "cross/cross_string_and_typed_array.h"
#endif
