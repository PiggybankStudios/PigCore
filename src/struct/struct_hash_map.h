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
	**
	** NOTE: Keys are hashed and compared by raw bytes. If your key structure contains
	**       padding then you need to clear it to a known value instead of just setting
	**       members. It's recommended that you use structures with no padding
	** NOTE: Pointers into the map are not very stable, the move after some additions
	**       if the map needs to reallocate to grow, and also after some removals if
	**       the slot you are pointing to is moved backwards towards it's desired slot
*/

//TODO: Bitset approach to a slot that holds something that wants to be somewhere else?
//TODO: This is called Probing or Chaining
//TODO: Fixed point math for fillLimit. A "u-norm"?
//TODO: Work on padding in HashMap struct (move debug info, turn it off by default)
//TODO: Debug mode performance is largely affected by Data Structures in base layer and optimizations to struct size and whanot
//TODO: DJB2 hash?
//TODO: Read Worse is Better rhetoric

#ifndef _STRUCT_HASH_MAP_H
#define _STRUCT_HASH_MAP_H

#include "base/base_defines_check.h"
#include "base/base_macros.h"
#include "base/base_assert.h"
#include "std/std_basic_math.h"
#include "misc/misc_hash.h"

#ifndef HASH_MAP_DEBUG_INFO
#define HASH_MAP_DEBUG_INFO false
#endif

#ifndef HASH_MAP_CLEAR_ITEMS_ON_ADD
#define HASH_MAP_CLEAR_ITEMS_ON_ADD DEBUG_BUILD
#endif
#ifndef HASH_MAP_CLEAR_ITEMS_ON_REMOVE
#define HASH_MAP_CLEAR_ITEMS_ON_REMOVE false
#endif
#ifndef HASH_MAP_CLEAR_ITEM_BYTE_VALUE
#define HASH_MAP_CLEAR_ITEM_BYTE_VALUE 0xCC
#endif

#define HASH_MAP_EMPTY_HASH 0x00000000u

#define HASH_MAP_DEFAULT_FILL_LIMIT 0.75f

typedef plex HashMapTypeInfo HashMapTypeInfo;
plex HashMapTypeInfo
{
	uxx keySize;
	uxx keyAlignment;
	uxx valueSize;
	uxx valueAlignment;
};
#define MakeHashMapTypeInfo_Const(keySizeValue, keyAlignmentValue, valueSizeValue, valueAlignmentValue) { \
	.keySize        = (keySizeValue),                                                                     \
	.keyAlignment   = (keyAlignmentValue),                                                                \
	.valueSize      = (valueSizeValue),                                                                   \
	.valueAlignment = (valueAlignmentValue),                                                              \
}
#define MakeHashMapTypeInfo(keySize, keyAlignment, valueSize, valueAlignment) NEW_STRUCT(HashMapTypeInfo)MakeHashMapTypeInfo_Const((keySize), (keyAlignment), (valueSize), (valueAlignment))
#define MakeHashMapTypeInfoFromTypes(keyType, valueType) MakeHashMapTypeInfo(sizeof(keyType), (uxx)AlignmentOf(keyType), sizeof(valueType), (uxx)AlignmentOf(valueType))
#define AssertHashMapTypeInfoMatches(mapTypeInfo, inputTypeInfo) do {                                                             \
	AssertMsg((mapTypeInfo).keySize        == (inputTypeInfo).keySize,        "Incorrect key type passed to HashMap function");   \
	AssertMsg((mapTypeInfo).keyAlignment   == (inputTypeInfo).keyAlignment,   "Incorrect key type passed to HashMap function");   \
	AssertMsg((mapTypeInfo).valueSize      == (inputTypeInfo).valueSize,      "Incorrect value type passed to HashMap function"); \
	AssertMsg((mapTypeInfo).valueAlignment == (inputTypeInfo).valueAlignment, "Incorrect value type passed to HashMap function"); \
} while(0)

typedef plex HashMap HashMap;
plex HashMap
{
	Arena* arena;
	HashMapTypeInfo typeInfo;
	uxx slotSize;
	
	r32 fillLimit;
	
	uxx count;
	uxx numSlots;
	void* slots;
	
	#if HASH_MAP_DEBUG_INFO
	const char* creationFilePath;
	uxx creationLineNumber;
	const char* creationFuncName;
	#endif
};

// +--------------------------------------------------------------+
// |                 Header Function Declarations                 |
// +--------------------------------------------------------------+
#if !PIG_CORE_IMPLEMENTATION
	void FreeHashMap(HashMap* map);
	#if HASH_MAP_DEBUG_INFO
	void InitHashMap_(const char* filePath, uxx lineNumber, const char* funcName, HashMapTypeInfo typeInfo, HashMap* map, Arena* arena, uxx initialCountNeeded);
	#else
	void InitHashMap_(HashMapTypeInfo typeInfo, HashMap* map, Arena* arena, uxx initialCountNeeded);
	#endif
	PIG_CORE_INLINE bool HashMap_IsSlotEmpty(const void* slotPntr);
	bool HashMapGrow(HashMap* map, uxx countRequired);
	void* HashMapAddHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr);
	PIG_CORE_INLINE void* HashMapAdd_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr);
	bool HashMapContainsKeyHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr);
	PIG_CORE_INLINE bool HashMapContainsKey_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr);
	void* HashMapGetHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr);
	PIG_CORE_INLINE void* HashMapGet_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr);
	PIG_CORE_INLINE void* HashMapGetKeyAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex);
	PIG_CORE_INLINE void* HashMapGetValueAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex);
	PIG_CORE_INLINE uxx HashMapSlotIndexOf(const HashMap* map, const void* pntrInMap);
	void HashMapRemovePntr_(HashMapTypeInfo typeInfo, HashMap* map, void* pntrInMapToRemove);
	PIG_CORE_INLINE void HashMapRemoveHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr);
	PIG_CORE_INLINE void HashMapRemove_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr);
	PIG_CORE_INLINE void*     HashMapAddU8Key_(HashMapTypeInfo typeInfo, HashMap* map,    u8  keyU8);
	PIG_CORE_INLINE void*    HashMapAddU16Key_(HashMapTypeInfo typeInfo, HashMap* map,   u16 keyU16);
	PIG_CORE_INLINE void*    HashMapAddU32Key_(HashMapTypeInfo typeInfo, HashMap* map,   u32 keyU32);
	PIG_CORE_INLINE void*    HashMapAddU64Key_(HashMapTypeInfo typeInfo, HashMap* map,   u64 keyU64);
	PIG_CORE_INLINE void*     HashMapAddI8Key_(HashMapTypeInfo typeInfo, HashMap* map,    i8  keyI8);
	PIG_CORE_INLINE void*    HashMapAddI16Key_(HashMapTypeInfo typeInfo, HashMap* map,   i16 keyI16);
	PIG_CORE_INLINE void*    HashMapAddI32Key_(HashMapTypeInfo typeInfo, HashMap* map,   i32 keyI32);
	PIG_CORE_INLINE void*    HashMapAddI64Key_(HashMapTypeInfo typeInfo, HashMap* map,   i64 keyI64);
	PIG_CORE_INLINE void*   HashMapAddPntrKey_(HashMapTypeInfo typeInfo, HashMap* map, void* keyPntr);
	PIG_CORE_INLINE void*     HashMapGetU8Key_(HashMapTypeInfo typeInfo, HashMap* map,    u8  keyU8);
	PIG_CORE_INLINE void*    HashMapGetU16Key_(HashMapTypeInfo typeInfo, HashMap* map,   u16 keyU16);
	PIG_CORE_INLINE void*    HashMapGetU32Key_(HashMapTypeInfo typeInfo, HashMap* map,   u32 keyU32);
	PIG_CORE_INLINE void*    HashMapGetU64Key_(HashMapTypeInfo typeInfo, HashMap* map,   u64 keyU64);
	PIG_CORE_INLINE void*     HashMapGetI8Key_(HashMapTypeInfo typeInfo, HashMap* map,    i8  keyI8);
	PIG_CORE_INLINE void*    HashMapGetI16Key_(HashMapTypeInfo typeInfo, HashMap* map,   i16 keyI16);
	PIG_CORE_INLINE void*    HashMapGetI32Key_(HashMapTypeInfo typeInfo, HashMap* map,   i32 keyI32);
	PIG_CORE_INLINE void*    HashMapGetI64Key_(HashMapTypeInfo typeInfo, HashMap* map,   i64 keyI64);
	PIG_CORE_INLINE void*   HashMapGetPntrKey_(HashMapTypeInfo typeInfo, HashMap* map, void* keyPntr);
	PIG_CORE_INLINE void   HashMapRemoveU8Key_(HashMapTypeInfo typeInfo, HashMap* map,    u8  keyU8);
	PIG_CORE_INLINE void  HashMapRemoveU16Key_(HashMapTypeInfo typeInfo, HashMap* map,   u16 keyU16);
	PIG_CORE_INLINE void  HashMapRemoveU32Key_(HashMapTypeInfo typeInfo, HashMap* map,   u32 keyU32);
	PIG_CORE_INLINE void  HashMapRemoveU64Key_(HashMapTypeInfo typeInfo, HashMap* map,   u64 keyU64);
	PIG_CORE_INLINE void   HashMapRemoveI8Key_(HashMapTypeInfo typeInfo, HashMap* map,    i8  keyI8);
	PIG_CORE_INLINE void  HashMapRemoveI16Key_(HashMapTypeInfo typeInfo, HashMap* map,   i16 keyI16);
	PIG_CORE_INLINE void  HashMapRemoveI32Key_(HashMapTypeInfo typeInfo, HashMap* map,   i32 keyI32);
	PIG_CORE_INLINE void  HashMapRemoveI64Key_(HashMapTypeInfo typeInfo, HashMap* map,   i64 keyI64);
	PIG_CORE_INLINE void HashMapRemovePntrKey_(HashMapTypeInfo typeInfo, HashMap* map, void* keyPntr);
#endif

// +--------------------------------------------------------------+
// |                            Macros                            |
// +--------------------------------------------------------------+

#define HashMap_SlotAlignment(typeInfo) MaxUXX(MaxUXX((typeInfo).keyAlignment, (typeInfo).valueAlignment), (uxx)AlignmentOf(u32))
#define HashMap_KeyOffset(typeInfo)     (sizeof(u32) + AlignOffset((void*)sizeof(u32), (typeInfo).keyAlignment))
#define HashMap_ValueOffset(typeInfo)   (HashMap_KeyOffset(typeInfo) + (typeInfo).keySize + AlignOffset((void*)(HashMap_KeyOffset(typeInfo) + (typeInfo).keySize), (typeInfo).valueAlignment))

#if HASH_MAP_DEBUG_INFO
	#define InitHashMapWithInitial(keyType, valueType, mapPntr, arenaPntr, initialCountNeeded) InitHashMap_(__FILE__, __LINE__, __func__, MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (arenaPntr), (initialCountNeeded))
	#define InitHashMap(keyType, valueType, mapPntr, arenaPntr)                                InitHashMap_(__FILE__, __LINE__, __func__, MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (arenaPntr), 0)
#else
	#define InitHashMapWithInitial(keyType, valueType, mapPntr, arenaPntr, initialCountNeeded) InitHashMap_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (arenaPntr), (initialCountNeeded))
	#define InitHashMap(keyType, valueType, mapPntr, arenaPntr)                                InitHashMap_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (arenaPntr), 0)
#endif

#define HashMapAddHashed(keyType, valueType, mapPntr, keyHash, keyPntr)      (valueType*)HashMapAddHashed_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (keyHash), (keyPntr))
#define HashMapAdd(keyType, valueType, mapPntr, keyPntr)                           (valueType*)HashMapAdd_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr),            (keyPntr))
#define HashMapContainsKeyHashed(keyType, valueType, mapPntr, keyHash, keyPntr)  HashMapContainsKeyHashed_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (keyHash), (keyPntr))
#define HashMapContainsKey(keyType, valueType, mapPntr, keyPntr)                       HashMapContainsKey_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr),            (keyPntr))
#define HashMapGetHashed(keyType, valueType, mapPntr, keyHash, keyPntr)      (valueType*)HashMapGetHashed_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (keyHash), (keyPntr))
#define HashMapGet(keyType, valueType, mapPntr, keyPntr)                           (valueType*)HashMapGet_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr),            (keyPntr))
#define HashMapGetKeyAtIndex(keyType, valueType, mapPntr, slotIndex)       (keyType*)HashMapGetKeyAtIndex_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr),            (slotIndex))
#define HashMapGetValueAtIndex(keyType, valueType, mapPntr, slotIndex) (valueType*)HashMapGetValueAtIndex_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr),            (slotIndex))
#define HashMapRemovePntr(keyType, valueType, mapPntr, pntrInMapToRemove)               HashMapRemovePntr_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (pntrInMapToRemove))
#define HashMapRemoveHashed(keyType, valueType, mapPntr, keyHash, keyPntr)            HashMapRemoveHashed_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (keyHash), (keyPntr))
#define HashMapRemove(keyType, valueType, mapPntr, keyPntr)                                 HashMapRemove_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (keyPntr))

#define HashMapAddU8Key(valueType, mapPntr, keyU8)       (valueType*)HashMapAddU8Key_(MakeHashMapTypeInfoFromTypes(u8,      valueType), (mapPntr), (keyU8))
#define HashMapAddU16Key(valueType, mapPntr, keyU16)    (valueType*)HashMapAddU16Key_(MakeHashMapTypeInfoFromTypes(u16,     valueType), (mapPntr), (keyU16))
#define HashMapAddU32Key(valueType, mapPntr, keyU32)    (valueType*)HashMapAddU32Key_(MakeHashMapTypeInfoFromTypes(u32,     valueType), (mapPntr), (keyU32))
#define HashMapAddU64Key(valueType, mapPntr, keyU64)    (valueType*)HashMapAddU64Key_(MakeHashMapTypeInfoFromTypes(u64,     valueType), (mapPntr), (keyU64))
#define HashMapAddI8Key(valueType, mapPntr, keyI8)       (valueType*)HashMapAddI8Key_(MakeHashMapTypeInfoFromTypes(i8,      valueType), (mapPntr), (keyI8))
#define HashMapAddI16Key(valueType, mapPntr, keyI16)    (valueType*)HashMapAddI16Key_(MakeHashMapTypeInfoFromTypes(i16,     valueType), (mapPntr), (keyI16))
#define HashMapAddI32Key(valueType, mapPntr, keyI32)    (valueType*)HashMapAddI32Key_(MakeHashMapTypeInfoFromTypes(i32,     valueType), (mapPntr), (keyI32))
#define HashMapAddI64Key(valueType, mapPntr, keyI64)    (valueType*)HashMapAddI64Key_(MakeHashMapTypeInfoFromTypes(i64,     valueType), (mapPntr), (keyI64))
#define HashMapAddPntrKey(valueType, mapPntr, keyPntr) (valueType*)HashMapAddPntrKey_(MakeHashMapTypeInfoFromTypes(void*,   valueType), (mapPntr), (key

#define HashMapGetU8Key(valueType, mapPntr, keyU8)       (valueType*)HashMapGetU8Key_(MakeHashMapTypeInfoFromTypes(u8,      valueType), (mapPntr), (keyU8))
#define HashMapGetU16Key(valueType, mapPntr, keyU16)    (valueType*)HashMapGetU16Key_(MakeHashMapTypeInfoFromTypes(u16,     valueType), (mapPntr), (keyU16))
#define HashMapGetU32Key(valueType, mapPntr, keyU32)    (valueType*)HashMapGetU32Key_(MakeHashMapTypeInfoFromTypes(u32,     valueType), (mapPntr), (keyU32))
#define HashMapGetU64Key(valueType, mapPntr, keyU64)    (valueType*)HashMapGetU64Key_(MakeHashMapTypeInfoFromTypes(u64,     valueType), (mapPntr), (keyU64))
#define HashMapGetI8Key(valueType, mapPntr, keyI8)       (valueType*)HashMapGetI8Key_(MakeHashMapTypeInfoFromTypes(i8,      valueType), (mapPntr), (keyI8))
#define HashMapGetI16Key(valueType, mapPntr, keyI16)    (valueType*)HashMapGetI16Key_(MakeHashMapTypeInfoFromTypes(i16,     valueType), (mapPntr), (keyI16))
#define HashMapGetI32Key(valueType, mapPntr, keyI32)    (valueType*)HashMapGetI32Key_(MakeHashMapTypeInfoFromTypes(i32,     valueType), (mapPntr), (keyI32))
#define HashMapGetI64Key(valueType, mapPntr, keyI64)    (valueType*)HashMapGetI64Key_(MakeHashMapTypeInfoFromTypes(i64,     valueType), (mapPntr), (keyI64))
#define HashMapGetPntrKey(valueType, mapPntr, keyPntr) (valueType*)HashMapGetPntrKey_(MakeHashMapTypeInfoFromTypes(void*,   valueType), (mapPntr), (keyPntr))

#define HashMapRemoveU8Key(valueType, mapPntr, keyU8)             HashMapRemoveU8Key_(MakeHashMapTypeInfoFromTypes(u8,      valueType), (mapPntr), (keyU8))
#define HashMapRemoveU16Key(valueType, mapPntr, keyU16)          HashMapRemoveU16Key_(MakeHashMapTypeInfoFromTypes(u16,     valueType), (mapPntr), (keyU16))
#define HashMapRemoveU32Key(valueType, mapPntr, keyU32)          HashMapRemoveU32Key_(MakeHashMapTypeInfoFromTypes(u32,     valueType), (mapPntr), (keyU32))
#define HashMapRemoveU64Key(valueType, mapPntr, keyU64)          HashMapRemoveU64Key_(MakeHashMapTypeInfoFromTypes(u64,     valueType), (mapPntr), (keyU64))
#define HashMapRemoveI8Key(valueType, mapPntr, keyI8)             HashMapRemoveI8Key_(MakeHashMapTypeInfoFromTypes(i8,      valueType), (mapPntr), (keyI8))
#define HashMapRemoveI16Key(valueType, mapPntr, keyI16)          HashMapRemoveI16Key_(MakeHashMapTypeInfoFromTypes(i16,     valueType), (mapPntr), (keyI16))
#define HashMapRemoveI32Key(valueType, mapPntr, keyI32)          HashMapRemoveI32Key_(MakeHashMapTypeInfoFromTypes(i32,     valueType), (mapPntr), (keyI32))
#define HashMapRemoveI64Key(valueType, mapPntr, keyI64)          HashMapRemoveI64Key_(MakeHashMapTypeInfoFromTypes(i64,     valueType), (mapPntr), (keyI64))
#define HashMapRemovePntrKey(valueType, mapPntr, keyPntr)       HashMapRemovePntrKey_(MakeHashMapTypeInfoFromTypes(void*,   valueType), (mapPntr), (keyPntr))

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
		uxx slotAlignment = HashMap_SlotAlignment(map->typeInfo);
		FreeMemAligned(map->arena, map->slots, (map->numSlots * map->slotSize), slotAlignment);
	}
	ClearPointer(map);
}

#if HASH_MAP_DEBUG_INFO
PEXP void InitHashMap_(
	const char* filePath, uxx lineNumber, const char* funcName,
	HashMapTypeInfo typeInfo,
	HashMap* map, Arena* arena, uxx initialCountNeeded)
#else
PEXP void InitHashMap_(
	HashMapTypeInfo typeInfo,
	HashMap* map, Arena* arena, uxx initialCountNeeded)
#endif
{
	ClearPointer(map);
	Assert(typeInfo.keySize > 0);
	Assert(typeInfo.valueSize > 0);
	map->typeInfo = typeInfo;
	uxx slotAlignment = HashMap_SlotAlignment(typeInfo);
	uxx keyOffset = HashMap_KeyOffset(typeInfo);
	uxx valueOffset = HashMap_ValueOffset(typeInfo);
	map->slotSize = HashMap_ValueOffset(typeInfo) + typeInfo.valueSize;
	map->slotSize += AlignOffset((void*)map->slotSize, slotAlignment);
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
		uxx initialSlotsNeeded = (uxx)CeilR32i(initialCountNeeded / map->fillLimit);
		while (map->numSlots < initialSlotsNeeded) { map->numSlots *= 2; }
		map->slots = AllocMemAligned(map->arena, map->numSlots * map->slotSize, slotAlignment);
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
		uxx slotAlignment = HashMap_SlotAlignment(map->typeInfo);
		void* newSlots = AllocMemAligned(map->arena, newNumSlots * map->slotSize, slotAlignment);
		AssertMsg(newSlots != nullptr, "Failed to grow HashMap!");
		MyMemSet(newSlots, 0x00, newNumSlots * map->slotSize);
		
		Hashmap_Remap(map, newNumSlots, newSlots);
		
		return true;
	}
	else { return false; }
}

//TODO: Should we enforce no duplicates? Or should HashMapRemove get rid of multiple items if multiple matches are found?
PEXP void* HashMapAddHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr)
{
	NotNull(map);
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	NotNull(keyPntr);
	
	keyHash = (keyHash == HASH_MAP_EMPTY_HASH) ? keyHash+1 : keyHash; //make sure we don't use the empty hash value
	
	HashMapGrow(map, map->count + 1);
	
	uxx hashSlotIndex = (keyHash % map->numSlots);
	u8* emptySlot = nullptr;
	uxx slotIndex = hashSlotIndex;
	bool firstIteration = true;
	while (firstIteration || slotIndex != hashSlotIndex)
	{
		firstIteration = false;
		u8* slotPntr = ((u8*)map->slots) + (slotIndex * map->slotSize);
		if (HashMap_IsSlotEmpty(slotPntr))
		{
			emptySlot = slotPntr;
			break;
		}
		slotIndex = (slotIndex+1) % map->numSlots;
	}
	AssertMsg(emptySlot != nullptr, "Failed to find empty slot in HashMap. Is fillLimit set correctly?");
	
	*(u32*)emptySlot = keyHash;
	uxx keyOffset = HashMap_KeyOffset(map->typeInfo);
	uxx valueOffset = HashMap_ValueOffset(map->typeInfo);
	MyMemCopy(&emptySlot[keyOffset], keyPntr, map->typeInfo.keySize);
	void* valuePntr = &emptySlot[valueOffset];
	#if HASH_MAP_CLEAR_ITEMS_ON_ADD
	MyMemSet(valuePntr, HASH_MAP_CLEAR_ITEM_BYTE_VALUE, map->typeInfo.valueSize);
	#endif
	map->count++;
	return valuePntr;
}

PEXPI void* HashMapAdd_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr)
{
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	u32 keyHash = FnvHashU32(keyPntr, map->typeInfo.keySize);
	return HashMapAddHashed_(typeInfo, map, keyHash, keyPntr);
}

static void Hashmap_Remap(HashMap* map, uxx newNumSlots, void* newSlots)
{
	uxx keyOffset = HashMap_KeyOffset(map->typeInfo);
	uxx valueOffset = HashMap_ValueOffset(map->typeInfo);
	HashMap newMap = *map;
	newMap.numSlots = newNumSlots;
	newMap.slots = newSlots;
	newMap.count = 0;
	for (uxx sIndex = 0; sIndex < map->numSlots; sIndex++)
	{
		u8* slotPntr = ((u8*)map->slots) + (sIndex * map->slotSize);
		u32 slotHash = *(u32*)slotPntr;
		if (slotHash != HASH_MAP_EMPTY_HASH)
		{
			u8* keyPntr = &slotPntr[keyOffset];
			u8* valuePntr = &slotPntr[valueOffset];
			void* newSlotValue = HashMapAddHashed_(map->typeInfo, &newMap, slotHash, keyPntr);
			MyMemCopy(newSlotValue, valuePntr, map->typeInfo.valueSize);
		}
	}
	if (map->numSlots > 0)
	{
		NotNull(map->arena);
		NotNull(map->slots);
		uxx slotAlignment = HashMap_SlotAlignment(map->typeInfo);
		FreeMemAligned(map->arena, map->slots, (map->numSlots * map->slotSize), slotAlignment);
	}
	map->slots = newSlots;
	map->numSlots = newNumSlots;
}

PEXP bool HashMapContainsKeyHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr)
{
	NotNull(map);
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	
	if (map->numSlots == 0) { return false; }
	
	keyHash = (keyHash == HASH_MAP_EMPTY_HASH) ? keyHash+1 : keyHash; //make sure we don't use the empty hash value
	
	uxx keyOffset = HashMap_KeyOffset(map->typeInfo);
	uxx hashSlotIndex = (keyHash % map->numSlots);
	bool firstIteration = true;
	uxx slotIndex = hashSlotIndex;
	while (firstIteration || slotIndex != hashSlotIndex)
	{
		firstIteration = false;
		u8* slotPntr = ((u8*)map->slots) + (slotIndex * map->slotSize);
		u32 slotHash = *(u32*)slotPntr;
		if (slotHash == HASH_MAP_EMPTY_HASH)
		{
			break;
		}
		else if (slotHash == keyHash)
		{
			if (MyMemEquals(&slotPntr[keyOffset], keyPntr, map->typeInfo.keySize))
			{
				return true;
			}
		}
		slotIndex = (slotIndex+1) % map->numSlots;
	}
	
	return false;
}

PEXPI bool HashMapContainsKey_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr)
{
	NotNull(map);
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	u32 keyHash = FnvHashU32(keyPntr, map->typeInfo.keySize);
	return HashMapContainsKeyHashed_(typeInfo, map, keyHash, keyPntr);
}


PEXP void* HashMapGetHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr)
{
	NotNull(map);
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	
	if (map->numSlots == 0) { return nullptr; }
	
	keyHash = (keyHash == HASH_MAP_EMPTY_HASH) ? keyHash+1 : keyHash; //make sure we don't use the empty hash value
	
	uxx keyOffset = HashMap_KeyOffset(map->typeInfo);
	uxx valueOffset = HashMap_ValueOffset(map->typeInfo);
	uxx hashSlotIndex = (keyHash % map->numSlots);
	bool firstIteration = true;
	uxx slotIndex = hashSlotIndex;
	while (firstIteration || slotIndex != hashSlotIndex)
	{
		firstIteration = false;
		u8* slotPntr = ((u8*)map->slots) + (slotIndex * map->slotSize);
		u32 slotHash = *(u32*)slotPntr;
		if (slotHash == HASH_MAP_EMPTY_HASH)
		{
			break;
		}
		else if (slotHash == keyHash)
		{
			if (MyMemEquals(&slotPntr[keyOffset], keyPntr, map->typeInfo.keySize))
			{
				return &slotPntr[valueOffset];
			}
		}
		slotIndex = (slotIndex+1) % map->numSlots;
	}
	
	return nullptr;
}

PEXPI void* HashMapGet_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr)
{
	NotNull(map);
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	u32 keyHash = FnvHashU32(keyPntr, map->typeInfo.keySize);
	return HashMapGetHashed_(typeInfo, map, keyHash, keyPntr);
}

PEXPI void* HashMapGetKeyAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex)
{
	NotNull(map);
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	if (slotIndex >= map->numSlots) { return nullptr; }
	u8* slotPntr = ((u8*)map->slots) + (map->slotSize * slotIndex);
	u32 slotHash = *(u32*)&slotPntr[0];
	if (slotHash == HASH_MAP_EMPTY_HASH) { return nullptr; }
	uxx keyOffset = HashMap_KeyOffset(map->typeInfo);
	return &slotPntr[keyOffset];
}
PEXPI void* HashMapGetValueAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex)
{
	NotNull(map);
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	if (slotIndex >= map->numSlots) { return nullptr; }
	u8* slotPntr = ((u8*)map->slots) + (map->slotSize * slotIndex);
	u32 slotHash = *(u32*)&slotPntr[0];
	if (slotHash == HASH_MAP_EMPTY_HASH) { return nullptr; }
	uxx valueOffset = HashMap_ValueOffset(map->typeInfo);
	return &slotPntr[valueOffset];
}

PEXPI uxx HashMapSlotIndexOf(const HashMap* map, const void* pntrInMap)
{
	NotNull(map);
	if (pntrInMap == nullptr) { return UINTXX_MAX; }
	NotNull(map->slots);
	AssertMsg((const u8*)pntrInMap >= (const u8*)map->slots && (const u8*)pntrInMap < ((const u8*)map->slots) + (map->numSlots * map->slotSize), "Called HashMapSlotIndexOf on pointer that does not belong to the HashMap!");
	return (uxx)((const u8*)pntrInMap - (const u8*)map->slots) / map->slotSize;
}

PEXP void HashMapRemovePntr_(HashMapTypeInfo typeInfo, HashMap* map, void* pntrInMapToRemove)
{
	NotNull(pntrInMapToRemove);
	uxx removingSlotIndex = HashMapSlotIndexOf(map, pntrInMapToRemove);
	u8* removingSlotPntr = (u8*)HashMapGetKeyAtIndex_(typeInfo, map, removingSlotIndex);
	NotNull(removingSlotPntr);
	uxx keyOffset = HashMap_KeyOffset(map->typeInfo);
	removingSlotPntr -= keyOffset;
	
	uxx emptySlotIndex = removingSlotIndex;
	u8* emptySlotPntr = removingSlotPntr;
	uxx slotIndex = (removingSlotIndex+1) % map->numSlots;
	while (slotIndex != removingSlotIndex)
	{
		u8* slotPntr = ((u8*)map->slots) + (map->slotSize * slotIndex);
		u32 slotHash = *(u32*)slotPntr;
		if (slotHash == HASH_MAP_EMPTY_HASH)
		{
			break;
		}
		else
		{
			uxx slotDesiredIndex = (slotHash % map->numSlots);
			uxx desiredCountBackward = (slotDesiredIndex <= slotIndex)
				? slotIndex - slotDesiredIndex
				: slotIndex + (map->numSlots - slotDesiredIndex);
			uxx emptyCountBackward = (emptySlotIndex <= slotIndex)
				? slotIndex - emptySlotIndex
				: slotIndex + (map->numSlots - emptySlotIndex);
			if (desiredCountBackward >= emptyCountBackward)
			{
				MyMemCopy(emptySlotPntr, slotPntr, map->slotSize);
				emptySlotPntr = slotPntr;
				emptySlotIndex = slotIndex;
				*(u32*)slotPntr = HASH_MAP_EMPTY_HASH;
			}
		}
		slotIndex = (slotIndex+1) % map->numSlots;
	}
	
	#if HASH_MAP_CLEAR_ITEMS_ON_REMOVE
	MyMemSet(&emptySlotPntr[sizeof(u32)], HASH_MAP_CLEAR_ITEM_BYTE_VALUE, map->slotSize - sizeof(u32));
	#endif
	*(u32*)emptySlotPntr = HASH_MAP_EMPTY_HASH;
	
	map->count--;
}

PEXPI void HashMapRemoveHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr)
{
	void* valuePntr = HashMapGetHashed_(typeInfo, map, keyHash, keyPntr);
	AssertMsg(valuePntr != nullptr, "Tried to remove from HashMap using key that doesn't exist in the map!");
	HashMapRemovePntr_(typeInfo, map, valuePntr);
}
PEXPI void HashMapRemove_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr)
{
	NotNull(map);
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	u32 keyHash = FnvHashU32(keyPntr, map->typeInfo.keySize);
	HashMapRemoveHashed_(typeInfo, map, keyHash, keyPntr);
}

PEXPI void*   HashMapAddU8Key_(HashMapTypeInfo typeInfo, HashMap* map,    u8  keyU8)  { return HashMapAdd_(typeInfo, map,  &keyU8); }
PEXPI void*  HashMapAddU16Key_(HashMapTypeInfo typeInfo, HashMap* map,   u16 keyU16)  { return HashMapAdd_(typeInfo, map, &keyU16); }
PEXPI void*  HashMapAddU32Key_(HashMapTypeInfo typeInfo, HashMap* map,   u32 keyU32)  { return HashMapAdd_(typeInfo, map, &keyU32); }
PEXPI void*  HashMapAddU64Key_(HashMapTypeInfo typeInfo, HashMap* map,   u64 keyU64)  { return HashMapAdd_(typeInfo, map, &keyU64); }
PEXPI void*   HashMapAddI8Key_(HashMapTypeInfo typeInfo, HashMap* map,    i8  keyI8)  { return HashMapAdd_(typeInfo, map,  &keyI8); }
PEXPI void*  HashMapAddI16Key_(HashMapTypeInfo typeInfo, HashMap* map,   i16 keyI16)  { return HashMapAdd_(typeInfo, map, &keyI16); }
PEXPI void*  HashMapAddI32Key_(HashMapTypeInfo typeInfo, HashMap* map,   i32 keyI32)  { return HashMapAdd_(typeInfo, map, &keyI32); }
PEXPI void*  HashMapAddI64Key_(HashMapTypeInfo typeInfo, HashMap* map,   i64 keyI64)  { return HashMapAdd_(typeInfo, map, &keyI64); }
PEXPI void* HashMapAddPntrKey_(HashMapTypeInfo typeInfo, HashMap* map, void* keyPntr) { return HashMapAdd_(typeInfo, map, &keyPntr); }

PEXPI void*   HashMapGetU8Key_(HashMapTypeInfo typeInfo, HashMap* map,    u8  keyU8)  { return HashMapGet_(typeInfo, map,  &keyU8); }
PEXPI void*  HashMapGetU16Key_(HashMapTypeInfo typeInfo, HashMap* map,   u16 keyU16)  { return HashMapGet_(typeInfo, map, &keyU16); }
PEXPI void*  HashMapGetU32Key_(HashMapTypeInfo typeInfo, HashMap* map,   u32 keyU32)  { return HashMapGet_(typeInfo, map, &keyU32); }
PEXPI void*  HashMapGetU64Key_(HashMapTypeInfo typeInfo, HashMap* map,   u64 keyU64)  { return HashMapGet_(typeInfo, map, &keyU64); }
PEXPI void*   HashMapGetI8Key_(HashMapTypeInfo typeInfo, HashMap* map,    i8  keyI8)  { return HashMapGet_(typeInfo, map,  &keyI8); }
PEXPI void*  HashMapGetI16Key_(HashMapTypeInfo typeInfo, HashMap* map,   i16 keyI16)  { return HashMapGet_(typeInfo, map, &keyI16); }
PEXPI void*  HashMapGetI32Key_(HashMapTypeInfo typeInfo, HashMap* map,   i32 keyI32)  { return HashMapGet_(typeInfo, map, &keyI32); }
PEXPI void*  HashMapGetI64Key_(HashMapTypeInfo typeInfo, HashMap* map,   i64 keyI64)  { return HashMapGet_(typeInfo, map, &keyI64); }
PEXPI void* HashMapGetPntrKey_(HashMapTypeInfo typeInfo, HashMap* map, void* keyPntr) { return HashMapGet_(typeInfo, map, &keyPntr); }

PEXPI void   HashMapRemoveU8Key_(HashMapTypeInfo typeInfo, HashMap* map,    u8  keyU8)  { HashMapRemove_(typeInfo, map,  &keyU8); }
PEXPI void  HashMapRemoveU16Key_(HashMapTypeInfo typeInfo, HashMap* map,   u16 keyU16)  { HashMapRemove_(typeInfo, map, &keyU16); }
PEXPI void  HashMapRemoveU32Key_(HashMapTypeInfo typeInfo, HashMap* map,   u32 keyU32)  { HashMapRemove_(typeInfo, map, &keyU32); }
PEXPI void  HashMapRemoveU64Key_(HashMapTypeInfo typeInfo, HashMap* map,   u64 keyU64)  { HashMapRemove_(typeInfo, map, &keyU64); }
PEXPI void   HashMapRemoveI8Key_(HashMapTypeInfo typeInfo, HashMap* map,    i8  keyI8)  { HashMapRemove_(typeInfo, map,  &keyI8); }
PEXPI void  HashMapRemoveI16Key_(HashMapTypeInfo typeInfo, HashMap* map,   i16 keyI16)  { HashMapRemove_(typeInfo, map, &keyI16); }
PEXPI void  HashMapRemoveI32Key_(HashMapTypeInfo typeInfo, HashMap* map,   i32 keyI32)  { HashMapRemove_(typeInfo, map, &keyI32); }
PEXPI void  HashMapRemoveI64Key_(HashMapTypeInfo typeInfo, HashMap* map,   i64 keyI64)  { HashMapRemove_(typeInfo, map, &keyI64); }
PEXPI void HashMapRemovePntrKey_(HashMapTypeInfo typeInfo, HashMap* map, void* keyPntr) { HashMapRemove_(typeInfo, map, &keyPntr); }

#endif //PIG_CORE_IMPLEMENTATION

#endif //  _STRUCT_HASH_MAP_H
