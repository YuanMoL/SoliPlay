#ifndef SOLI_KV_BASIC_TYPE_H
#define SOLI_KV_BASIC_TYPE_H
#include "../../../../iplugin_struct.h"

#include <stdint.h>

typedef struct SoliDataEntry SoliDataEntry;
typedef struct SoliDataValue SoliDataValue;

typedef struct {
	// len 与 str 都包含 \0
	uint32_t len;
	char* chars;
} SoliDataStr;

typedef struct {
	uint32_t size;
	SoliDataEntry* elements;
} SoliDataDict;

typedef struct {
	uint32_t size;
	SoliDataValue* elements;
} SoliDataArray;

struct SoliDataValue {
	SoliDataType type;
	union {
		int64_t i;
		double f;
		uint8_t b;
		SoliDataStr str;
		SoliDataArray array;
		SoliDataDict dict;
	} v;
};

// 带类型的键值对
struct SoliDataEntry {
	SoliDataStr key;
	SoliDataValue value;
};

#endif