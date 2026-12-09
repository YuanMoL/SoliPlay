#ifndef SOLI_KV_BASIC_TYPE_H
#define SOLI_KV_BASIC_TYPE_H
#include "../../../../iplugin_struct.h"

#include <stdint.h>

typedef struct SoliKVEntry SoliKVEntry;
typedef struct SoliKVValue SoliKVValue;

typedef struct {
	// len 与 str 都包含 \0
	uint32_t len;
	char* str;
} SoliKVStr;

typedef struct {
	uint32_t size;
	SoliKVEntry* dict;
} SoliKVDict;

typedef struct {
	uint32_t size;
	SoliKVEntry* elements;
} SoliKVArray;

struct SoliKVValue {
	SoliDataType type;
	union {
		int64_t i;
		double f;
		uint8_t b;
		SoliKVStr str;
		SoliKVArray array;
		SoliKVDict dict;
	} v;
};

// 带类型的键值对
struct SoliKVEntry {
	SoliKVStr key;
	SoliKVValue value;
};

#endif