/*
File:   struct_id_map.h
Author: Taylor Robbins
Date:   12\11\2026
Description:
	** IdMap is a HashMap that has u64 as the keyType
*/

#ifndef _STRUCT_ID_MAP_H
#define _STRUCT_ID_MAP_H

#include "base/base_defines_check.h"
#include "base/base_macros.h"
#include "struct/struct_hash_map.h"

typedef HashMap IdMap;

// +--------------------------------------------------------------+
// |                 Header Function Declarations                 |
// +--------------------------------------------------------------+
#if !PIG_CORE_IMPLEMENTATION
	PIG_CORE_INLINE void* IdMapAdd_(HashMapTypeInfo typeInfo, HashMap* map, u64 key);
	PIG_CORE_INLINE bool IdMapContainsKey_(HashMapTypeInfo typeInfo, HashMap* map, u64 key);
	PIG_CORE_INLINE void* IdMapGet_(HashMapTypeInfo typeInfo, HashMap* map, u64 key);
	PIG_CORE_INLINE void IdMapRemove_(HashMapTypeInfo typeInfo, HashMap* map, u64 key);
#endif

// +--------------------------------------------------------------+
// |                            Macros                            |
// +--------------------------------------------------------------+
#define FreeIdMap(mapPntr)                   FreeHashMap(mapPntr)
#define IdMapGrow(mapPntr, countRequired)    HashMapGrow((mapPntr), (countRequired))
#define IdMapSlotIndexOf(mapPntr, pntrInMap) HashMapSlotIndexOf((mapPntr), (pntrInMap))

#if HASH_MAP_DEBUG_INFO
	#define InitIdMapWithInitial(valueType, mapPntr, arenaPntr, initialCountNeeded) InitHashMap_(__FILE__, __LINE__, __func__, MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (arenaPntr), (initialCountNeeded))
	#define InitIdMap(valueType, mapPntr, arenaPntr)                                InitHashMap_(__FILE__, __LINE__, __func__, MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (arenaPntr), 0)
#else
	#define InitIdMapWithInitial(valueType, mapPntr, arenaPntr, initialCountNeeded) InitHashMap_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (arenaPntr), (initialCountNeeded))
	#define InitIdMap(valueType, mapPntr, arenaPntr)                                InitHashMap_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (arenaPntr), 0)
#endif

#define IdMapAdd(valueType, mapPntr, keyU64)                              (valueType*)IdMapAdd_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (keyU64))
#define IdMapContainsKey(valueType, mapPntr, keyU64)                          IdMapContainsKey_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (keyU64))
#define IdMapGet(valueType, mapPntr, keyU64)                              (valueType*)IdMapGet_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (keyU64))
#define IdMapGetSlotAtIndex(valueType, mapPntr, slotIndex)               HashMapSlotKeyAtIndex_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (slotIndex))
#define IdMapGetHashAtIndex(valueType, mapPntr, slotIndex)               HashMapHashKeyAtIndex_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (slotIndex))
#define IdMapGetKeyAtIndex(valueType, mapPntr, slotIndex)           (u64*)HashMapGetKeyAtIndex_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (slotIndex))
#define IdMapGetValueAtIndex(valueType, mapPntr, slotIndex) (valueType*)HashMapGetValueAtIndex_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (slotIndex))
#define IdMapRemovePntr(valueType, mapPntr, pntrInMapToRemove)               HashMapRemovePntr_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (pntrInMapToRemove))
#define IdMapRemove(valueType, mapPntr, keyU64)                                    IdMapRemove_(MakeHashMapTypeInfoFromTypes(u64, valueType), (mapPntr), (keyU64))

// +--------------------------------------------------------------+
// |                   Function Implementations                   |
// +--------------------------------------------------------------+
#if PIG_CORE_IMPLEMENTATION

PEXPI void* IdMapAdd_(HashMapTypeInfo typeInfo, HashMap* map, u64 key)
{
	return HashMapAdd_(typeInfo, map, (void*)&key);
}

PEXPI bool IdMapContainsKey_(HashMapTypeInfo typeInfo, HashMap* map, u64 key)
{
	return HashMapContainsKey_(typeInfo, map, (void*)&key);
}

PEXPI void* IdMapGet_(HashMapTypeInfo typeInfo, HashMap* map, u64 key)
{
	return HashMapGet_(typeInfo, map, (void*)&key);
}

PEXPI void IdMapRemove_(HashMapTypeInfo typeInfo, HashMap* map, u64 key)
{
	HashMapRemove_(typeInfo, map, (void*)&key);
}

#endif //PIG_CORE_IMPLEMENTATION

#endif //  _STRUCT_ID_MAP_H
