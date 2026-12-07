/*
File:   struct_hash_map.h
Author: Taylor Robbins
Date:   12\05\2026
Description:
	** A hash map implementation that uses a flat buffer as a backing store and handles
	** hash collisions by pushing elements that would take the same slot forward until
	** the next free slot.
	** Like VarArray, this is technically not a type-safe implementation, access is done
	** by casting the void* to the desired type in macros that wrap the real functions
	** and Asserts that check the size and alignment of your type against the ones saved in the struct.
	** Slots in the map are stored { u32, (aligned)key, (aligned)value }
*/

#ifndef _STRUCT_HASH_MAP_H
#define _STRUCT_HASH_MAP_H

#include "base/base_defines_check.h"
#include "base/base_macros.h"
#include "base/base_assert.h"
#include "std/std_basic_math.h"
#include "misc/misc_hash.h"

#ifndef HASH_MAP_DEBUG_INFO
#define HASH_MAP_DEBUG_INFO DEBUG_BUILD
#endif

#define HASH_MAP_EMPTY_HASH 0x00000000u

#define HASH_MAP_DEFAULT_FILL_LIMIT 0.75f

typedef plex HashMap HashMap;
plex HashMap
{
	Arena* arena;
	
	uxx keySize;
	uxx keyAlignment;
	uxx valueSize;
	uxx valueAlignment;
	
	uxx slotSize;
	uxx slotAlignment;
	uxx keyOffset;
	uxx valueOffset;
	
	r32 fillLimit;
	
	#if HASH_MAP_DEBUG_INFO
	const char* creationFilePath;
	uxx creationLineNumber;
	const char* creationFuncName;
	#endif
	
	uxx count;
	uxx numSlots;
	void* slots;
};

// +--------------------------------------------------------------+
// |                 Header Function Declarations                 |
// +--------------------------------------------------------------+
#if !PIG_CORE_IMPLEMENTATION
	void FreeHashMap(HashMap* map);
	#if HASH_MAP_DEBUG_INFO
	void InitHashMap_(const char* filePath, uxx lineNumber, const char* funcName, uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment, HashMap* map, Arena* arena, uxx initialCountNeeded);
	#else
	void InitHashMap_(uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment, HashMap* map, Arena* arena, uxx initialCountNeeded);
	#endif
	void* HashMapAddHashed_(uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment, HashMap* map, u32 hash, const void* keyPntr);
	void* HashMapAdd_(uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment, HashMap* map, const void* keyPntr, const void* valuePntr);
#endif

// +--------------------------------------------------------------+
// |                            Macros                            |
// +--------------------------------------------------------------+

#if HASH_MAP_DEBUG_INFO
	#if LANGUAGE_IS_C
	#define InitHashMapWithInitial(keyType, valueType, mapPntr, arenaPntr, initialCountNeeded) InitHashMap_(__FILE__, __LINE__, __func__, sizeof(keyType), (uxx)_Alignof(keyType),            sizeof(valueType), (uxx)_Alignof(valueType),            (mapPntr), (arenaPntr), (initialCountNeeded))
	#define InitHashMap(keyType, valueType, mapPntr, arenaPntr)                                InitHashMap_(__FILE__, __LINE__, __func__, sizeof(keyType), (uxx)_Alignof(keyType),            sizeof(valueType), (uxx)_Alignof(valueType),            (mapPntr), (arenaPntr), 0)
	#else
	#define InitHashMapWithInitial(keyType, valueType, mapPntr, arenaPntr, initialCountNeeded) InitHashMap_(__FILE__, __LINE__, __func__, sizeof(keyType), (uxx)std::alignment_of<keyType>(), sizeof(valueType), (uxx)std::alignment_of<valueType>(), (mapPntr), (arenaPntr), (initialCountNeeded))
	#define InitHashMap(keyType, valueType, mapPntr, arenaPntr)                                InitHashMap_(__FILE__, __LINE__, __func__, sizeof(keyType), (uxx)std::alignment_of<keyType>(), sizeof(valueType), (uxx)std::alignment_of<valueType>(), (mapPntr), (arenaPntr), 0)
	#endif
#else
	#if LANGUAGE_IS_C
	#define InitHashMapWithInitial(keyType, valueType, mapPntr, arenaPntr, initialCountNeeded) InitHashMap_(sizeof(keyType), (uxx)_Alignof(keyType),            sizeof(valueType), (uxx)_Alignof(valueType),            (mapPntr), (arenaPntr), (initialCountNeeded))
	#define InitHashMap(keyType, valueType, mapPntr, arenaPntr)                                InitHashMap_(sizeof(keyType), (uxx)_Alignof(keyType),            sizeof(valueType), (uxx)_Alignof(valueType),            (mapPntr), (arenaPntr), 0)
	#else
	#define InitHashMapWithInitial(keyType, valueType, mapPntr, arenaPntr, initialCountNeeded) InitHashMap_(sizeof(keyType), (uxx)std::alignment_of<keyType>(), sizeof(valueType), (uxx)std::alignment_of<valueType>(), (mapPntr), (arenaPntr), (initialCountNeeded))
	#define InitHashMap(keyType, valueType, mapPntr, arenaPntr)                                InitHashMap_(sizeof(keyType), (uxx)std::alignment_of<keyType>(), sizeof(valueType), (uxx)std::alignment_of<valueType>(), (mapPntr), (arenaPntr), 0)
	#endif
#endif

#if LANGUAGE_IS_C
#define HashMapAdd(keyType, valueType, mapPntr, keyPntr)             (valueType*)HashMapAdd_(sizeof(keyType), (uxx)_Alignof(keyType),            sizeof(valueType), (uxx)_Alignof(valueType), (mapPntr),         (void*)(keyPntr))
#define HashMapAddHashed(keyType, valueType, mapPntr, hash, keyPntr) (valueType*)HashMapAdd_(sizeof(keyType), (uxx)_Alignof(keyType),            sizeof(valueType), (uxx)_Alignof(valueType), (mapPntr), (hash), (void*)(keyPntr))
#else
#define HashMapAdd(keyType, valueType, mapPntr, keyPntr)             (valueType*)HashMapAdd_(sizeof(keyType), (uxx)std::alignment_of<keyType>(), sizeof(valueType), (uxx)std::alignment_of<valueType>(), (mapPntr),         (void*)(keyPntr))
#define HashMapAddHashed(keyType, valueType, mapPntr, hash, keyPntr) (valueType*)HashMapAdd_(sizeof(keyType), (uxx)std::alignment_of<keyType>(), sizeof(valueType), (uxx)std::alignment_of<valueType>(), (mapPntr), (hash), (void*)(keyPntr))
#endif

// +--------------------------------------------------------------+
// |                   Function Implementations                   |
// +--------------------------------------------------------------+
#if PIG_CORE_IMPLEMENTATION

PEXP void FreeHashMap(HashMap* map)
{
	NotNull(map);
	if (map->numSlots > 0)
	{
		NotNull(map->arena);
		NotNull(map->slots);
		FreeMemAligned(map->arena, map->slots, (map->numSlots * map->slotSize), map->slotAlignment);
	}
	ClearPointer(map);
}

#if HASH_MAP_DEBUG_INFO
void InitHashMap_(
	const char* filePath, uxx lineNumber, const char* funcName,
	uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment,
	HashMap* map, Arena* arena, uxx initialCountNeeded)
#else
void InitHashMap_(
	uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment,
	HashMap* map, Arena* arena, uxx initialCountNeeded)
#endif
{
	ClearPointer(map);
	Assert(keySize > 0);
	Assert(valueSize > 0);
	map->keySize = keySize;
	map->keyAlignment = keyAlignment;
	map->valueSize = valueSize;
	map->valueAlignment = valueAlignment;
	map->slotAlignment = MaxUXX(keyAlignment, valueAlignment);
	map->keyOffset = sizeof(u32) + AlignOffset((void*)sizeof(u32), keyAlignment);
	map->valueOffset = map->keyOffset + keySize + AlignOffset((void*)(map->keyOffset + keySize), valueAlignment);
	map->slotSize = map->valueOffset + valueSize;
	map->slotSize += AlignOffset((void*)map->slotSize, map->slotAlignment);
	map->fillLimit = HASH_MAP_DEFAULT_FILL_LIMIT;
	#if HASH_MAP_DEBUG_INFO
	map->creationFilePath = filePath;
	map->creationLineNumber = lineNumber;
	map->creationFuncName = funcName;
	#endif
	map->arena = arena;
	if (initialCountNeeded > 0)
	{
		map->numSlots = 8;
		while (map->numSlots < initialCountNeeded) { map->numSlots *= 2; }
		map->slots = AllocMemAligned(map->arena, map->numSlots * map->slotSize, map->slotAlignment);
		NotNull(map->slots);
		MyMemSet(map->slots, 0x00, map->numSlots * map->slotSize);
	}
}

PEXPI bool HashMap_IsSlotEmpty(const void* slotPntr) { return (*(u32*)slotPntr == HASH_MAP_EMPTY_HASH); }

static void Hashmap_Remap(HashMap* map, uxx newNumSlots, void* newSlots);

PEXP bool HashMapGrow(HashMap* map, uxx countRequired)
{
	NotNull(map);
	NotNull(map->arena);
	if (countRequired == 0) { return false; }
	uxx fillLimitCount = (uxx)(map->numSlots * map->fillLimit);
	if (map->numSlots == 0 || countRequired > fillLimitCount)
	{
		uxx newNumSlots = map->numSlots;
		if (newNumSlots == 0) { newNumSlots = 4; }
		while (countRequired > fillLimitCount)
		{
			newNumSlots *= 2;
			fillLimitCount = (uxx)(newNumSlots * map->fillLimit);
		}
		// PrintLine_D("Growing hashmap from %llu to %llu slots", map->numSlots, newNumSlots);
		void* newSlots = AllocMemAligned(map->arena, newNumSlots * map->slotSize, map->slotAlignment);
		AssertMsg(newSlots != nullptr, "Failed to grow HashMap!");
		MyMemSet(newSlots, 0x00, newNumSlots * map->slotSize);
		
		Hashmap_Remap(map, newNumSlots, newSlots);
		
		return true;
	}
	else { return false; }
}

PEXP void* HashMapAddHashed_(uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment, HashMap* map, u32 hash, const void* keyPntr)
{
	NotNull(map);
	Assert(keySize        == map->keySize);
	Assert(keyAlignment   == map->keyAlignment);
	Assert(valueSize      == map->valueSize);
	Assert(valueAlignment == map->valueAlignment);
	NotNull(keyPntr);
	
	hash = (hash == HASH_MAP_EMPTY_HASH) ? hash+1 : hash; //make sure we don't use the empty hash value
	
	HashMapGrow(map, map->count + 1);
	
	uxx hashSlotIndex = (hash % map->numSlots);
	u8* emptySlot = nullptr;
	uxx slotIndex = hashSlotIndex;
	bool firstIteration = true;
	while (firstIteration || slotIndex != hashSlotIndex)
	{
		firstIteration = false;
		u8* slotPntr = ((u8*)map->slots) + (hashSlotIndex * map->slotSize);
		if (HashMap_IsSlotEmpty(slotPntr))
		{
			emptySlot = slotPntr;
			break;
		}
		slotIndex = (slotIndex+1) % map->numSlots;
	}
	AssertMsg(emptySlot != nullptr, "Failed to find empty slot in HashMap. Is fillLimit set correctly?");
	
	*(u32*)emptySlot = hash;
	MyMemCopy(&emptySlot[map->keyOffset], keyPntr, map->keySize);
	void* valuePntr = &emptySlot[map->valueOffset];
	//TODO: Should we clear the value to 0x00?
	map->count++;
	return valuePntr;
}

PEXP void* HashMapAdd_(uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment, HashMap* map, const void* keyPntr)
{
	Assert(keySize      == map->keySize);
	Assert(keyAlignment == map->keyAlignment);
	u32 hash = FnvHashU32(keyPntr, keySize);
	return HashMapAddHashed_(keySize, keyAlignment, valueSize, valueAlignment, map, hash, keyPntr);
}

static void Hashmap_Remap(HashMap* map, uxx newNumSlots, void* newSlots)
{
	HashMap newMap = *map;
	newMap.numSlots = newNumSlots;
	newMap.slots = newSlots;
	newMap.count = 0;
	for (uxx sIndex = 0; sIndex < map->numSlots; sIndex++)
	{
		u8* slotPntr = ((u8*)map->slots) + (sIndex * map->slotSize);
		if (!HashMap_IsSlotEmpty(slotPntr))
		{
			void* newSlotValue = HashMapAdd_(map->keySize, map->keyAlignment, map->valueSize, map->valueAlignment, &newMap, (void*)slotPntr);
			MyMemCopy(newSlotValue, &slotPntr[map->valueOffset], map->valueSize);
		}
	}
	if (map->numSlots > 0)
	{
		NotNull(map->arena);
		NotNull(map->slots);
		FreeMemAligned(map->arena, map->slots, (map->numSlots * map->slotSize), map->slotAlignment);
	}
	map->slots = newSlots;
	map->numSlots = newNumSlots;
}

PEXP bool HashMapContainsKeyHashed_(uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment, HashMap* map, u32 hash, const void* keyPntr)
{
	NotNull(map);
	Assert(keySize        == map->keySize);
	Assert(keyAlignment   == map->keyAlignment);
	Assert(valueSize      == map->valueSize);
	Assert(valueAlignment == map->valueAlignment);
	
	if (map->numSlots == 0) { return false; }
	
	uxx hashSlotIndex = (hash % map->numSlots);
	bool firstIteration = true;
	while (firstIteration || slotIndex != hashSlotIndex)
	{
		firstIteration = false;
		u8* slotPntr = ((u8*)map->slots) + (slotIndex * map->slotSize);
		if (*(u32*)slotPntr == hash)
		{
			if (MyMemEquals(&slotPntr[map->keyOffset], keyPntr, keySize))
			{
				return true;
			}
		}
	}
	
	return false;
}

bool HashMapContainsKey_(uxx keySize, uxx keyAlignment, uxx valueSize, uxx valueAlignment, HashMap* map, const void* keyPntr)
{
	NotNull(map);
	Assert(keySize      == map->keySize);
	Assert(keyAlignment == map->keyAlignment);
	u32 hash = FnvHashU32(keyPntr, map->keySize);
	return HashMapContainsKeyHashed_(keySize, keyAlignment, valueSize, valueAlignment, map, hash, keyPntr);
}

//TODO: HashMapGetHashed_
//TODO: HashMapGet_
//TODO: HashMapTryGetHashed_
//TODO: HashMapTryGet_
//TODO: HashMapGetAtIndex_
//TODO: HashMapRemove_
//TODO: HashMapRemovePntr_

#endif //PIG_CORE_IMPLEMENTATION

#endif //  _STRUCT_HASH_MAP_H
