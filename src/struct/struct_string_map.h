/*
File:   struct_string_map.h
Author: Taylor Robbins
Date:   12\06\2026
Description:
	** This is a specialization of HashMap that uses strings as the key in the
	** map. The strings themselves are allocated from the Arena when added to the
	** dictionary and freed when they are removed.
*/

#ifndef _STRUCT_STRING_MAP_H
#define _STRUCT_STRING_MAP_H

#include "base/base_defines_check.h"
#include "base/base_macros.h"
#include "base/base_assert.h"
#include "struct/struct_string.h"
#include "misc/misc_hash.h"
#include "struct/struct_var_array.h"
#include "struct/struct_hash_map.h"

typedef plex StrMap StrMap;
plex StrMap
{
	HashMap map;
	VarArray keys; //Str8
};

// +--------------------------------------------------------------+
// |                 Header Function Declarations                 |
// +--------------------------------------------------------------+
#if !PIG_CORE_IMPLEMENTATION
	#if HASH_MAP_DEBUG_INFO
	void InitStrMap_(const char* filePath, uxx lineNumber, const char* funcName, u32 valueSize, u16 valueAlignment, StrMap* map, Arena* arena, uxx initialCountNeeded);
	#else
	void InitStrMap_(u32 valueSize, u16 valueAlignment, StrMap* map, Arena* arena, uxx initialCountNeeded);
	#endif
	PIG_CORE_INLINE void* StrMapAdd_(u32 valueSize, u16 valueAlignment, StrMap* map, Str8 key);
#endif

// +--------------------------------------------------------------+
// |                            Macros                            |
// +--------------------------------------------------------------+
#if HASH_MAP_DEBUG_INFO
	#define InitStrMapWithInitial(valueType, mapPntr, arenaPntr, initialCountNeeded) InitStrMap_(__FILE__, __LINE__, __func__, sizeof(valueType), AlignmentOf(valueType), (mapPntr), (arenaPntr), (initialCountNeeded));
	#define InitStrMap(valueType, mapPntr, arenaPntr)                                InitStrMap_(__FILE__, __LINE__, __func__, sizeof(valueType), AlignmentOf(valueType), (mapPntr), (arenaPntr), 0);
	#else
	#define InitStrMapWithInitial(valueType, mapPntr, arenaPntr, initialCountNeeded) InitStrMap_(sizeof(valueType), AlignmentOf(valueType), (mapPntr), (arenaPntr), (initialCountNeeded));
	#define InitStrMap(valueType, mapPntr, arenaPntr, initialCountNeeded)            InitStrMap_(sizeof(valueType), AlignmentOf(valueType), (mapPntr), (arenaPntr), 0);
	#endif
#define StrMapAdd(valueType, mapPntr, keyStr) (valueType*)StrMapAdd_((u32)sizeof(valueType), (u16)AlignmentOf(valueType), (mapPntr), (keyStr))

// +--------------------------------------------------------------+
// |                   Function Implementations                   |
// +--------------------------------------------------------------+
#if PIG_CORE_IMPLEMENTATION

#if HASH_MAP_DEBUG_INFO
PEXP void InitStrMap_(const char* filePath, uxx lineNumber, const char* funcName, u32 valueSize, u16 valueAlignment, StrMap* map, Arena* arena, uxx initialCountNeeded)
#else
PEXP void InitStrMap_(u32 valueSize, u16 valueAlignment, StrMap* map, Arena* arena, uxx initialCountNeeded)
#endif
{
	NotNull(map);
	NotNull(arena);
	HashMapTypeInfo typeInfo = MakeHashMapTypeInfo_Const(sizeof(Str8), AlignmentOf(Str8), valueSize, valueAlignment);
	
	InitHashMap_(
		#if HASH_MAP_DEBUG_INFO
		filePath, lineNumber, funcName,
		#endif
		typeInfo, &map->map, arena, initialCountNeeded
	);
	
	InitVarArray_(
		#if VAR_ARRAY_DEBUG_INFO && HASH_MAP_DEBUG_INFO
		filePath, lineNumber, funcName,
		#elif VAR_ARRAY_DEBUG_INFO
		__FILE__, __LINE__, __func__,
		#endif
		sizeof(Str8), AlignmentOf(Str8), &map->keys, arena, initialCountNeeded
	);
}

PEXPI void* StrMapAdd_(u32 valueSize, u16 valueAlignment, StrMap* map, Str8 key)
{
	NotNull(map);
	AssertMsg(valueSize == map->map.typeInfo.valueSize, "Incorrect value type passed to StrMap function");
	AssertMsg(valueAlignment == map->map.typeInfo.valueAlignment, "Incorrect value type passed to StrMap function");
	Str8* newKeyEntry = VarArrayAdd(Str8, &map->keys);
	NotNull(newKeyEntry);
	*newKeyEntry = AllocStr8(map->map.arena, key);
	u32 keyHash = FnvHashStrU32(*newKeyEntry);
	void* result = HashMapAddHashed_(map->map.typeInfo, &map->map, keyHash, newKeyEntry);
	return result;
}

#endif //PIG_CORE_IMPLEMENTATION

#endif //  _STRUCT_STRING_MAP_H
