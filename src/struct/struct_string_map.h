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
#include "struct/struct_var_array.h"
#include "struct/struct_hash_map.h"

typedef plex StrMap StrMap;
plex StrMap
{
	HashMap map;
	VarArray keys; //Str8
};

#endif //  _STRUCT_STRING_MAP_H
