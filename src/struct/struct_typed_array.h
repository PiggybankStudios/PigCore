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
// void                       Free_ArrayInt(ArrayInt* array, Arena* arena);
// ArrayInt                   Init_ArrayInt(uxx initialCapacity, Arena* arena);
// void                      Empty_ArrayInt(ArrayInt* array);
// void                       Grow_ArrayInt(ArrayInt* array, uxx numItemsRequired);
// int*                        Get_ArrayInt(ArrayInt* array, uxx index);
// int                    GetValue_ArrayInt(ArrayInt* array, uxx index);
// void                   SetValue_ArrayInt(ArrayInt* array, uxx index, int value);
// int*                InsertItems_ArrayInt(ArrayInt* array, uxx index, uxx numItems);
// int*                 InsertItem_ArrayInt(ArrayInt* array, uxx index);
// int*                   AddItems_ArrayInt(ArrayInt* array, uxx numItems);
// int*                    AddItem_ArrayInt(ArrayInt* array);
// void               InsertValues_ArrayInt(ArrayInt* array, uxx index, uxx numValues, const int* values);
// void                InsertValue_ArrayInt(ArrayInt* array, uxx index, int value);
// void                  AddValues_ArrayInt(ArrayInt* array, uxx numValues, const int* values);
// void                   AddValue_ArrayInt(ArrayInt* array, int value);
// int*                     Append_ArrayInt(ArrayInt* dstArray, const ArrayInt* srcArray);
// void                RemoveItems_ArrayInt(ArrayInt* array, uxx index, uxx numItems);
// void                 RemoveItem_ArrayInt(ArrayInt* array, uxx index);
// void            RemoveItemsSwap_ArrayInt(ArrayInt* array, uxx index, uxx numItems);
// void             RemoveItemSwap_ArrayInt(ArrayInt* array, uxx index);
// void                   PopItems_ArrayInt(ArrayInt* array, uxx numItems);
// void                    PopItem_ArrayInt(ArrayInt* array);
// int*                  FirstItem_ArrayInt(ArrayInt* array);
// int*                   LastItem_ArrayInt(ArrayInt* array);
// int                  FirstValue_ArrayInt(ArrayInt* array);
// int                   LastValue_ArrayInt(ArrayInt* array);
// ArrayIntSlice          GetSlice_ArrayInt(ArrayInt* array, uxx startIndex, uxx endIndex);
// ArrayIntSlice     GetSlice_ArrayIntSlice(arrayStructNameSlice* slice, uxx startIndex, uxx endIndex);
// int*                   Get_ArrayIntSlice(arrayStructNameSlice* slice, uxx index);
// int               GetValue_ArrayIntSlice(arrayStructNameSlice* slice, uxx index);

#ifndef _STRUCT_TYPED_ARRAY_H
#define _STRUCT_TYPED_ARRAY_H

#include "base/base_defines_check.h"
#include "base/base_typedefs.h"
#include "base/base_macros.h"
#include "base/base_assert.h"
#include "mem/mem_arena.h"
#include "std/std_memset.h"

// +--------------------------------------------------------------+
// |                            Macros                            |
// +--------------------------------------------------------------+
// The below functions define array bounds checking and convenience functions for a provided type.
#define DECLARE_TYPED_ARRAY_FUNCTIONS_DECOR(elementType, arrayStructName, functionDecor)                                                      \
functionDecor void                       Free_##arrayStructName(arrayStructName* array, Arena* arena);                                        \
functionDecor arrayStructName            Init_##arrayStructName(uxx initialCapacity, Arena* arena);                                           \
functionDecor void                      Empty_##arrayStructName(arrayStructName* array);                                                      \
functionDecor bool                       Grow_##arrayStructName(arrayStructName* array, uxx numItemsRequired);                                \
functionDecor elementType*                Get_##arrayStructName(arrayStructName* array, uxx index);                                           \
functionDecor elementType            GetValue_##arrayStructName(arrayStructName* array, uxx index);                                           \
functionDecor void                   SetValue_##arrayStructName(arrayStructName* array, uxx index, elementType value);                        \
functionDecor elementType*        InsertItems_##arrayStructName(arrayStructName* array, uxx index, uxx numItems);                             \
functionDecor elementType*         InsertItem_##arrayStructName(arrayStructName* array, uxx index);                                           \
functionDecor elementType*           AddItems_##arrayStructName(arrayStructName* array, uxx numItems);                                        \
functionDecor elementType*            AddItem_##arrayStructName(arrayStructName* array);                                                      \
functionDecor elementType*       InsertValues_##arrayStructName(arrayStructName* array, uxx index, uxx numValues, const elementType* values); \
functionDecor elementType*        InsertValue_##arrayStructName(arrayStructName* array, uxx index, elementType value);                        \
functionDecor elementType*          AddValues_##arrayStructName(arrayStructName* array, uxx numValues, const elementType* values);            \
functionDecor elementType*           AddValue_##arrayStructName(arrayStructName* array, elementType value);                                   \
functionDecor elementType*             Append_##arrayStructName(arrayStructName* dstArray, const arrayStructName* srcArray);                  \
functionDecor void                RemoveItems_##arrayStructName(arrayStructName* array, uxx index, uxx numItems);                             \
functionDecor void                 RemoveItem_##arrayStructName(arrayStructName* array, uxx index);                                           \
functionDecor void            RemoveItemsSwap_##arrayStructName(arrayStructName* array, uxx index, uxx numItems);                             \
functionDecor elementType      RemoveItemSwap_##arrayStructName(arrayStructName* array, uxx index);                                           \
functionDecor void                   PopItems_##arrayStructName(arrayStructName* array, uxx numItems);                                        \
functionDecor void                    PopItem_##arrayStructName(arrayStructName* array);                                                      \
functionDecor elementType*          FirstItem_##arrayStructName(arrayStructName* array);                                                      \
functionDecor elementType*           LastItem_##arrayStructName(arrayStructName* array);                                                      \
functionDecor elementType          FirstValue_##arrayStructName(arrayStructName* array);                                                      \
functionDecor elementType           LastValue_##arrayStructName(arrayStructName* array);                                                      \
functionDecor arrayStructName##Slice GetSlice_##arrayStructName(arrayStructName* array, uxx startIndex, uxx endIndex);                        \
functionDecor arrayStructName##Slice GetSlice_##arrayStructName##Slice(arrayStructName##Slice* slice, uxx startIndex, uxx endIndex);          \
functionDecor elementType*                Get_##arrayStructName##Slice(arrayStructName##Slice* slice, uxx index);                             \
functionDecor elementType            GetValue_##arrayStructName##Slice(arrayStructName##Slice* slice, uxx index)

#define IMPLEMENT_TYPED_ARRAY_FUNCTIONS_DECOR(elementType, arrayStructName, functionDecor)                               \
elementType arrayStructName##_DEFAULT; /* Implemented at the end of the macro for semicolon reasons */                   \
functionDecor void Free_##arrayStructName(arrayStructName* array, Arena* arena)                                          \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(arena != nullptr || array->arena != nullptr);                                                                 \
	if (array->items != nullptr)                                                                                         \
	{                                                                                                                    \
		if (CanArenaFree(arena != nullptr ? arena : array->arena))                                                       \
		{                                                                                                                \
			FreeArray(elementType, (arena != nullptr ? arena : array->arena), array->allocLength, array->items);         \
		}                                                                                                                \
		array->items = nullptr;                                                                                          \
	}                                                                                                                    \
	array->allocLength = 0;                                                                                              \
	array->length = 0;                                                                                                   \
}                                                                                                                        \
functionDecor arrayStructName Init_##arrayStructName(uxx initialCapacity, Arena* arena)                                  \
{                                                                                                                        \
	AssertMsg(initialCapacity > 0 || arena != nullptr, "Must provide initialCapacity if arena is nullptr");              \
	return NEW_STRUCT(arrayStructName) {                                                                                 \
		.arena = arena,                                                                                                  \
		.length = 0,                                                                                                     \
		.allocLength = initialCapacity,                                                                                  \
		.items = AllocArray(elementType, arena, initialCapacity)                                                         \
	};                                                                                                                   \
}                                                                                                                        \
functionDecor void Empty_##arrayStructName(arrayStructName* array)                                                       \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	array->length = 0;                                                                                                   \
}                                                                                                                        \
functionDecor bool Grow_##arrayStructName(arrayStructName* array, uxx numItemsRequired)                                  \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	if (array->allocLength >= numItemsRequired) { return true; }                                                         \
	if (array->arena == nullptr) { return false; }                                                                       \
	uxx newAllocSize = array->length;                                                                                    \
	if (newAllocSize < 8) { newAllocSize = 8; }                                                                          \
	while (newAllocSize < numItemsRequired) { newAllocSize *= 2; }                                                       \
	elementType* newSpace = AllocArray(elementType, array->arena, newAllocSize);                                         \
	if (newSpace == nullptr) { return false; }                                                                           \
	if (array->length > 0) { MyMemCopy(newSpace, array->items, sizeof(elementType) * array->length); }                   \
	if (array->items != nullptr) { FreeArray(elementType, array->arena, array->allocLength, array->items); }             \
	array->items = newSpace;                                                                                             \
	array->allocLength = newAllocSize;                                                                                   \
	return true;                                                                                                         \
}                                                                                                                        \
functionDecor elementType* Get_##arrayStructName(arrayStructName* array, uxx index)                                      \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	return TypedArrayRangeCheck(index, array->length)                                                                    \
		? &array->items[index]                                                                                           \
		: &arrayStructName##_DEFAULT;                                                                                    \
}                                                                                                                        \
functionDecor elementType GetValue_##arrayStructName(arrayStructName* array, uxx index)                                  \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	return TypedArrayRangeCheck(index, array->length)                                                                    \
		? array->items[index]                                                                                            \
		: arrayStructName##_DEFAULT;                                                                                     \
}                                                                                                                        \
functionDecor void SetValue_##arrayStructName(arrayStructName* array, uxx index, elementType value)                      \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	if (TypedArrayRangeCheck(index, array->allocLength))                                                                 \
	{                                                                                                                    \
		array->items[index] = value;                                                                                     \
		array->length = index < array->length ? array->length : index + 1;                                               \
	}                                                                                                                    \
}                                                                                                                        \
elementType* InsertItems_##arrayStructName(arrayStructName* array, uxx index, uxx numItems)                              \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	if (TypedArrayRangeCheck(index, array->allocLength+1))                                                               \
	{                                                                                                                    \
		if (numItems == 0) { return &array->items[index]; }                                                              \
		if (array->length+numItems <= array->allocLength ||                                                              \
			Grow_##arrayStructName(array, array->length + numItems))                                                     \
		{                                                                                                                \
			if (index < array->length)                                                                                   \
			{                                                                                                            \
				MyMemMove(                                                                                               \
					&array->items[index],                                                                                \
					&array->items[index+numItems],                                                                       \
					sizeof(elementType) * (array->length - index)                                                        \
				);                                                                                                       \
			}                                                                                                            \
			array->length += numItems;                                                                                   \
			return &array->items[index];                                                                                 \
		}                                                                                                                \
	}                                                                                                                    \
	return nullptr;                                                                                                      \
}                                                                                                                        \
elementType* InsertItem_##arrayStructName(arrayStructName* array, uxx index)                                             \
{                                                                                                                        \
	return InsertItems_##arrayStructName(array, index, 1);                                                               \
}                                                                                                                        \
elementType* AddItems_##arrayStructName(arrayStructName* array, uxx numItems)                                            \
{                                                                                                                        \
	return InsertItems_##arrayStructName(array, array->length, numItems);                                                \
}                                                                                                                        \
elementType* AddItem_##arrayStructName(arrayStructName* array)                                                           \
{                                                                                                                        \
	return AddItems_##arrayStructName(array, 1);                                                                         \
}                                                                                                                        \
elementType* InsertValues_##arrayStructName(arrayStructName* array, uxx index, uxx numValues, const elementType* values) \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(values != nullptr || numValues == 0);                                                                         \
	elementType* result = InsertItems_##arrayStructName(array, index, numValues);                                        \
	Assert(result != nullptr);                                                                                           \
	if (numValues > 0) { MyMemCopy(result, values, sizeof(elementType) * numValues); }                                   \
	return result;                                                                                                       \
}                                                                                                                        \
elementType* InsertValue_##arrayStructName(arrayStructName* array, uxx index, elementType value)                         \
{                                                                                                                        \
	return InsertValues_##arrayStructName(array, index, 1, (const elementType*)&value);                                  \
}                                                                                                                        \
elementType* AddValues_##arrayStructName(arrayStructName* array, uxx numValues, const elementType* values)               \
{                                                                                                                        \
	return InsertValues_##arrayStructName(array, array->length, numValues, values);                                      \
}                                                                                                                        \
functionDecor elementType* AddValue_##arrayStructName(arrayStructName* array, elementType value)                         \
{                                                                                                                        \
	return InsertValues_##arrayStructName(array, array->length, 1, (const elementType*)&value);                          \
}                                                                                                                        \
functionDecor elementType* Append_##arrayStructName(arrayStructName* dstArray, const arrayStructName* srcArray)          \
{                                                                                                                        \
	Assert(srcArray != nullptr && (srcArray->length == 0 || srcArray->items != nullptr));                                \
	return AddValues_##arrayStructName(dstArray, srcArray->length, (const elementType*)srcArray->items);                 \
}                                                                                                                        \
functionDecor void RemoveItems_##arrayStructName(arrayStructName* array, uxx index, uxx numItems)                        \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(index+numItems <= array->length);                                                                             \
	if (numItems == 0) { return; }                                                                                       \
	if (index + numItems < array->length)                                                                                \
	{                                                                                                                    \
		MyMemMove(                                                                                                       \
			&array->items[index],                                                                                        \
			&array->items[index + numItems],                                                                             \
			sizeof(elementType) * (array->length - (index + numItems))                                                   \
		);                                                                                                               \
	}                                                                                                                    \
	array->length -= numItems;                                                                                           \
}                                                                                                                        \
functionDecor void RemoveItem_##arrayStructName(arrayStructName* array, uxx index)                                       \
{                                                                                                                        \
	RemoveItems_##arrayStructName(array, index, 1);                                                                      \
}                                                                                                                        \
functionDecor void RemoveItemsSwap_##arrayStructName(arrayStructName* array, uxx index, uxx numItems)                    \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(index + numItems <= array->length);                                                                           \
	if (index + numItems < array->length)                                                                                \
	{                                                                                                                    \
		MyMemMove(                                                                                                       \
			&array->items[index],                                                                                        \
			&array->items[array->length - numItems],                                                                     \
			sizeof(elementType) * numItems                                                                               \
		);                                                                                                               \
	}                                                                                                                    \
	array->length -= numItems;                                                                                           \
}                                                                                                                        \
functionDecor elementType RemoveItemSwap_##arrayStructName(arrayStructName* array, uxx index)                            \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(TypedArrayRangeCheck(index, array->length));                                                                  \
	array->length--;                                                                                                     \
	elementType removed = array->items[index];                                                                           \
	array->items[index] = array->items[array->length];                                                                   \
	return removed;                                                                                                      \
}                                                                                                                        \
functionDecor void PopItems_##arrayStructName(arrayStructName* array, uxx numItems)                                      \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(numItems <= array->length);                                                                                   \
	RemoveItems_##arrayStructName(array, array->length - numItems, numItems);                                            \
}                                                                                                                        \
functionDecor void PopItem_##arrayStructName(arrayStructName* array)                                                     \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(array->length > 0);                                                                                           \
	RemoveItems_##arrayStructName(array, array->length - 1, 1);                                                          \
}                                                                                                                        \
functionDecor elementType* FirstItem_##arrayStructName(arrayStructName* array)                                           \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	return (array->length > 0) ? &array->items[0] : nullptr;                                                             \
}                                                                                                                        \
functionDecor elementType* LastItem_##arrayStructName(arrayStructName* array)                                            \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	return (array->length > 0) ? &array->items[array->length - 1] : nullptr;                                             \
}                                                                                                                        \
functionDecor elementType FirstValue_##arrayStructName(arrayStructName* array)                                           \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(array->length > 0);                                                                                           \
	return array->items[0];                                                                                              \
}                                                                                                                        \
functionDecor elementType LastValue_##arrayStructName(arrayStructName* array)                                            \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(array->length > 0);                                                                                           \
	return array->items[array->length - 1];                                                                              \
}                                                                                                                        \
functionDecor arrayStructName##Slice GetSlice_##arrayStructName(arrayStructName* array, uxx startIndex, uxx endIndex)    \
{                                                                                                                        \
	NotNull(array);                                                                                                      \
	Assert(startIndex <= endIndex);                                                                                      \
	Assert(endIndex <= array->length);                                                                                   \
	return NEW_STRUCT(arrayStructName##Slice){                                                                           \
		.length = endIndex - startIndex,                                                                                 \
		.items = &array->items[startIndex],                                                                              \
	};                                                                                                                   \
}                                                                                                                        \
functionDecor elementType* Get_##arrayStructName##Slice(arrayStructName##Slice* slice, uxx index)                        \
{                                                                                                                        \
    return TypedArrayRangeCheck(index, slice->length)                                                                    \
    	? &slice->items[index]                                                                                           \
    	: &arrayStructName##_DEFAULT;                                                                                    \
}                                                                                                                        \
/* Comes at the end so a semicolon is required when invoking the macro */                                                \
elementType arrayStructName##_DEFAULT = ZEROED 


//TODO: Somehow we should make it so we can add semicolon after this macro and not have the compiler complain! This would make our syntax highlighting better in Sublime
#define DECLARE_TYPED_ARRAY_DECOR(elementType, arrayStructName, functionDecor) \
typedef plex                                                                   \
{                                                                              \
	Arena* arena;                                                              \
    uxx length;                                                                \
    uxx allocLength;                                                           \
    elementType* items;                                                        \
} arrayStructName;                                                             \
typedef plex                                                                   \
{                                                                              \
    uxx length;                                                                \
    elementType* items;                                                        \
} arrayStructName##Slice;                                                      \
DECLARE_TYPED_ARRAY_FUNCTIONS_DECOR(elementType, arrayStructName, functionDecor)

#define IMPLEMENT_TYPED_ARRAY_DECOR(elementType, arrayStructName, functionDecor)   \
IMPLEMENT_TYPED_ARRAY_FUNCTIONS_DECOR(elementType, arrayStructName, functionDecor)

#define DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(elementType, arrayStructName, functionDecor) \
DECLARE_TYPED_ARRAY_DECOR(elementType, arrayStructName, functionDecor);                      \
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
	DECLARE_TYPED_ARRAY(unsigned int, ArrayUInt);
	DECLARE_TYPED_ARRAY(int,          ArrayInt);
	DECLARE_TYPED_ARRAY(i8,           ArrayI8);
	DECLARE_TYPED_ARRAY(i16,          ArrayI16);
	DECLARE_TYPED_ARRAY(i32,          ArrayI32);
	DECLARE_TYPED_ARRAY(i64,          ArrayI64);
	DECLARE_TYPED_ARRAY(ixx,          ArrayIXX);
	DECLARE_TYPED_ARRAY(u8,           ArrayU8);
	DECLARE_TYPED_ARRAY(u16,          ArrayU16);
	DECLARE_TYPED_ARRAY(u32,          ArrayU32);
	DECLARE_TYPED_ARRAY(u64,          ArrayU64);
	DECLARE_TYPED_ARRAY(uxx,          ArrayUXX);
	DECLARE_TYPED_ARRAY(bool,         ArrayBool);
	DECLARE_TYPED_ARRAY(char,         ArrayChar);
	DECLARE_TYPED_ARRAY(void*,        ArrayPntr);
	DECLARE_TYPED_ARRAY(char*,        ArrayCharPntr);
#endif

// +--------------------------------------------------------------+
// |                   Function Implementations                   |
// +--------------------------------------------------------------+
#if PIG_CORE_IMPLEMENTATION

PEXP bool TypedArrayRangeCheck(uxx index, uxx length)
{
	if (index < length) { return true; }
	AssertMsg(index < length, "Attempted to make an out of bounds array access. This is an internal error and is likely a bug.");
	return false;
}

PEXP bool TypedArrayCapacityCheck(uxx length, uxx allocLength)
{
	if (length < allocLength) { return true; }
	AssertMsg(length < allocLength, "Attempted to make an out of bounds array access. This is an internal error and is likely a bug.");
	return false;
}

// +--------------------------------------------------------------+
// |                      Basic Array Types                       |
// +--------------------------------------------------------------+

// |          ArrayUInt           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(unsigned int, ArrayUInt, PEXP);
// |           ArrayInt           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(int,          ArrayInt,  PEXP);

// |           ArrayI8            |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(i8,  ArrayI8,  PEXP);
// |           ArrayI16           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(i16, ArrayI16, PEXP);
// |           ArrayI32           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(i32, ArrayI32, PEXP);
// |           ArrayI64           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(i64, ArrayI64, PEXP);
// |           ArrayIXX           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(ixx, ArrayIXX, PEXP);
// |           ArrayU8            |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(u8,  ArrayU8,  PEXP);
// |           ArrayU16           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(u16, ArrayU16, PEXP);
// |           ArrayU32           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(u32, ArrayU32, PEXP);
// |           ArrayU64           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(u64, ArrayU64, PEXP);
// |           ArrayUXX           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(uxx, ArrayUXX, PEXP);

// |          ArrayBool           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(bool,  ArrayBool, PEXP);
// |          ArrayChar           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(char,  ArrayChar, PEXP);
// |          ArrayPntr           |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(void*, ArrayPntr, PEXP);
// |        ArrayCharPntr         |
DECLARE_AND_IMPLEMENT_TYPED_ARRAY_DECOR(char*, ArrayCharPntr, PEXP);
typedef ArrayCharPntr ArrayCStr;

#endif //PIG_CORE_IMPLEMENTATION

#endif //  _STRUCT_TYPED_ARRAY_H

#if defined(_STRUCT_STRING_H) && defined(_STRUCT_TYPED_ARRAY_H)
#include "cross/cross_string_and_typed_array.h"
#endif
