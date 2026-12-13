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
//TODO: This is called Probing or Chaining?
//TODO: Fixed point math for fillLimit. A "u-norm"?
//TODO: Debug mode performance is largely affected by Data Structures in base layer and optimizations to struct size and whatnot
//TODO: DJB2 hash?
//TODO: Read "Worse is Better" rhetoric
//TODO: RadDbg approach for SLL and DLL logic through macros with no specified struct backing it?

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
	u32 keySize;
	u32 valueSize;
	u16 keyAlignment;
	u16 valueAlignment;
};
#define MakeHashMapTypeInfo_Const(keySizeValue, keyAlignmentValue, valueSizeValue, valueAlignmentValue) { \
	.keySize        = (u32)(keySizeValue),                                                                \
	.valueSize      = (u32)(valueSizeValue),                                                              \
	.keyAlignment   = (u16)(keyAlignmentValue),                                                           \
	.valueAlignment = (u16)(valueAlignmentValue),                                                         \
}
#define MakeHashMapTypeInfo(keySize, keyAlignment, valueSize, valueAlignment) NEW_STRUCT(HashMapTypeInfo)MakeHashMapTypeInfo_Const((keySize), (keyAlignment), (valueSize), (valueAlignment))
#define MakeHashMapTypeInfoFromTypes(keyType, valueType) MakeHashMapTypeInfo(sizeof(keyType), AlignmentOf(keyType), sizeof(valueType), AlignmentOf(valueType))
#define AssertHashMapTypeInfoMatches(mapTypeInfo, inputTypeInfo) do {                                                             \
	AssertMsg((mapTypeInfo).keySize        == (inputTypeInfo).keySize,        "Incorrect key type passed to HashMap function");   \
	AssertMsg((mapTypeInfo).keyAlignment   == (inputTypeInfo).keyAlignment,   "Incorrect key type passed to HashMap function");   \
	AssertMsg((mapTypeInfo).valueSize      == (inputTypeInfo).valueSize,      "Incorrect value type passed to HashMap function"); \
	AssertMsg((mapTypeInfo).valueAlignment == (inputTypeInfo).valueAlignment, "Incorrect value type passed to HashMap function"); \
} while(0)

typedef plex HashMap HashMap;
plex HashMap
{
	Arena* arena; //8 bytes
	HashMapTypeInfo typeInfo; //12 bytes
	u32 slotSize;
	u32 keyOffset;
	u32 valueOffset; //32 bytes up to here
	
	uxx count;
	uxx numSlots;
	void* slots;
	
	r32 fillLimit;
	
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
	bool HashMapGrow(HashMap* map, uxx countRequired);
	void* HashMapAddHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr);
	PIG_CORE_INLINE void* HashMapAdd_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr);
	bool HashMapContainsKeyHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr);
	PIG_CORE_INLINE bool HashMapContainsKey_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr);
	void* HashMapGetHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr);
	PIG_CORE_INLINE void* HashMapGet_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr);
	PIG_CORE_INLINE void* HashMapGetSlotAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex);
	PIG_CORE_INLINE void* HashMapGetKeyAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex);
	PIG_CORE_INLINE void* HashMapGetValueAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex);
	PIG_CORE_INLINE uxx HashMapSlotIndexOf(const HashMap* map, const void* pntrInMap);
	void HashMapRemovePntr_(HashMapTypeInfo typeInfo, HashMap* map, void* pntrInMapToRemove);
	PIG_CORE_INLINE void HashMapRemoveHashed_(HashMapTypeInfo typeInfo, HashMap* map, u32 keyHash, const void* keyPntr);
	PIG_CORE_INLINE void HashMapRemove_(HashMapTypeInfo typeInfo, HashMap* map, const void* keyPntr);
#endif

// +--------------------------------------------------------------+
// |                            Macros                            |
// +--------------------------------------------------------------+

#define HashMap_SlotAlignment(typeInfo) MaxUXX(MaxUXX((typeInfo).keyAlignment, (typeInfo).valueAlignment), (uxx)AlignmentOf(u32))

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
#define HashMapGetSlotAtIndex(keyType, valueType, mapPntr, slotIndex)               HashMapGetSlotAtIndex_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (slotIndex))
#define HashMapGetHashAtIndex(keyType, valueType, mapPntr, slotIndex)               HashMapGetHashAtIndex_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (slotIndex))
#define HashMapGetKeyAtIndex(keyType, valueType, mapPntr, slotIndex)       (keyType*)HashMapGetKeyAtIndex_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (slotIndex))
#define HashMapGetValueAtIndex(keyType, valueType, mapPntr, slotIndex) (valueType*)HashMapGetValueAtIndex_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (slotIndex))
#define HashMapRemovePntr(keyType, valueType, mapPntr, pntrInMapToRemove)               HashMapRemovePntr_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (pntrInMapToRemove))
#define HashMapRemoveHashed(keyType, valueType, mapPntr, keyHash, keyPntr)            HashMapRemoveHashed_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (keyHash), (keyPntr))
#define HashMapRemove(keyType, valueType, mapPntr, keyPntr)                                 HashMapRemove_(MakeHashMapTypeInfoFromTypes(keyType, valueType), (mapPntr), (keyPntr))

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
		FreeMemAligned(map->arena, map->slots, (map->numSlots * (uxx)map->slotSize), slotAlignment);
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
	map->keyOffset = (u32)(sizeof(u32) + AlignOffset((void*)sizeof(u32), typeInfo.keyAlignment));
	map->valueOffset = (map->keyOffset + typeInfo.keySize + AlignOffset((void*)((uxx)map->keyOffset + (uxx)typeInfo.keySize), typeInfo.valueAlignment));
	map->slotSize = map->valueOffset + typeInfo.valueSize;
	map->slotSize += (u32)AlignOffset((void*)((uxx)map->slotSize), slotAlignment);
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
		map->slots = AllocMemAligned(map->arena, map->numSlots * (uxx)map->slotSize, slotAlignment);
		NotNull(map->slots);
		MyMemSet(map->slots, 0x00, map->numSlots * (uxx)map->slotSize);
	}
}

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
		void* newSlots = AllocMemAligned(map->arena, newNumSlots * (uxx)map->slotSize, slotAlignment);
		AssertMsg(newSlots != nullptr, "Failed to grow HashMap!");
		MyMemSet(newSlots, 0x00, newNumSlots * (uxx)map->slotSize);
		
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
		u8* slotPntr = ((u8*)map->slots) + (slotIndex * (uxx)map->slotSize);
		u32 slotHash = *(u32*)slotPntr;
		if (slotHash == HASH_MAP_EMPTY_HASH)
		{
			emptySlot = slotPntr;
			break;
		}
		slotIndex = (slotIndex+1) % map->numSlots;
	}
	AssertMsg(emptySlot != nullptr, "Failed to find empty slot in HashMap. Is fillLimit set correctly?");
	
	*(u32*)emptySlot = keyHash;
	MyMemCopy(&emptySlot[map->keyOffset], keyPntr, map->typeInfo.keySize);
	void* valuePntr = &emptySlot[map->valueOffset];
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
	HashMap newMap = *map;
	newMap.numSlots = newNumSlots;
	newMap.slots = newSlots;
	newMap.count = 0;
	for (uxx sIndex = 0; sIndex < map->numSlots; sIndex++)
	{
		u8* slotPntr = ((u8*)map->slots) + (sIndex * (uxx)map->slotSize);
		u32 slotHash = *(u32*)slotPntr;
		if (slotHash != HASH_MAP_EMPTY_HASH)
		{
			u8* keyPntr = &slotPntr[map->keyOffset];
			u8* valuePntr = &slotPntr[map->valueOffset];
			void* newSlotValue = HashMapAddHashed_(map->typeInfo, &newMap, slotHash, keyPntr);
			MyMemCopy(newSlotValue, valuePntr, map->typeInfo.valueSize);
		}
	}
	if (map->numSlots > 0)
	{
		NotNull(map->arena);
		NotNull(map->slots);
		uxx slotAlignment = HashMap_SlotAlignment(map->typeInfo);
		FreeMemAligned(map->arena, map->slots, (map->numSlots * (uxx)map->slotSize), slotAlignment);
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
	
	uxx hashSlotIndex = (keyHash % map->numSlots);
	bool firstIteration = true;
	uxx slotIndex = hashSlotIndex;
	while (firstIteration || slotIndex != hashSlotIndex)
	{
		firstIteration = false;
		u8* slotPntr = ((u8*)map->slots) + (slotIndex * (uxx)map->slotSize);
		u32 slotHash = *(u32*)slotPntr;
		if (slotHash == HASH_MAP_EMPTY_HASH)
		{
			break;
		}
		else if (slotHash == keyHash)
		{
			if (MyMemEquals(&slotPntr[map->keyOffset], keyPntr, map->typeInfo.keySize))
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
	
	uxx hashSlotIndex = (keyHash % map->numSlots);
	bool firstIteration = true;
	uxx slotIndex = hashSlotIndex;
	while (firstIteration || slotIndex != hashSlotIndex)
	{
		firstIteration = false;
		u8* slotPntr = ((u8*)map->slots) + (slotIndex * (uxx)map->slotSize);
		u32 slotHash = *(u32*)slotPntr;
		if (slotHash == HASH_MAP_EMPTY_HASH)
		{
			break;
		}
		else if (slotHash == keyHash)
		{
			if (MyMemEquals(&slotPntr[map->keyOffset], keyPntr, map->typeInfo.keySize))
			{
				return &slotPntr[map->valueOffset];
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

PEXPI void* HashMapGetSlotAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex)
{
	NotNull(map);
	AssertHashMapTypeInfoMatches(map->typeInfo, typeInfo);
	if (slotIndex >= map->numSlots) { return nullptr; }
	u8* slotPntr = ((u8*)map->slots) + ((uxx)map->slotSize * slotIndex);
	u32 slotHash = *(u32*)&slotPntr[0];
	if (slotHash == HASH_MAP_EMPTY_HASH) { return nullptr; }
	return slotPntr;
}
PEXPI u32 HashMapGetHashAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex)
{
	u8* slotPntr = (u8*)HashMapGetSlotAtIndex_(typeInfo, map, slotIndex);
	return (slotPntr != nullptr) ? (*(u32*)slotPntr) : HASH_MAP_EMPTY_HASH;
}
PEXPI void* HashMapGetKeyAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex)
{
	u8* slotPntr = (u8*)HashMapGetSlotAtIndex_(typeInfo, map, slotIndex);
	return (slotPntr != nullptr) ? &slotPntr[map->keyOffset] : nullptr;
}
PEXPI void* HashMapGetValueAtIndex_(HashMapTypeInfo typeInfo, HashMap* map, uxx slotIndex)
{
	u8* slotPntr = (u8*)HashMapGetSlotAtIndex_(typeInfo, map, slotIndex);
	return (slotPntr != nullptr) ? &slotPntr[map->valueOffset] : nullptr;
}

PEXPI uxx HashMapSlotIndexOf(const HashMap* map, const void* pntrInMap)
{
	NotNull(map);
	if (pntrInMap == nullptr) { return UINTXX_MAX; }
	NotNull(map->slots);
	AssertMsg((const u8*)pntrInMap >= (const u8*)map->slots && (const u8*)pntrInMap < ((const u8*)map->slots) + (map->numSlots * (uxx)map->slotSize), "Called HashMapSlotIndexOf on pointer that does not belong to the HashMap!");
	return (uxx)((const u8*)pntrInMap - (const u8*)map->slots) / (uxx)map->slotSize;
}

PEXP void HashMapRemovePntr_(HashMapTypeInfo typeInfo, HashMap* map, void* pntrInMapToRemove)
{
	NotNull(pntrInMapToRemove);
	uxx removingSlotIndex = HashMapSlotIndexOf(map, pntrInMapToRemove);
	u8* removingSlotPntr = (u8*)HashMapGetSlotAtIndex_(typeInfo, map, removingSlotIndex);
	NotNull(removingSlotPntr);
	
	uxx emptySlotIndex = removingSlotIndex;
	u8* emptySlotPntr = removingSlotPntr;
	uxx slotIndex = (removingSlotIndex+1) % map->numSlots;
	while (slotIndex != removingSlotIndex)
	{
		u8* slotPntr = ((u8*)map->slots) + ((uxx)map->slotSize * slotIndex);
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
				MyMemCopy(emptySlotPntr, slotPntr, (uxx)map->slotSize);
				emptySlotPntr = slotPntr;
				emptySlotIndex = slotIndex;
				*(u32*)slotPntr = HASH_MAP_EMPTY_HASH;
			}
		}
		slotIndex = (slotIndex+1) % map->numSlots;
	}
	
	#if HASH_MAP_CLEAR_ITEMS_ON_REMOVE
	MyMemSet(&emptySlotPntr[sizeof(u32)], HASH_MAP_CLEAR_ITEM_BYTE_VALUE, (uxx)map->slotSize - sizeof(u32));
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

#endif //PIG_CORE_IMPLEMENTATION

#endif //  _STRUCT_HASH_MAP_H
