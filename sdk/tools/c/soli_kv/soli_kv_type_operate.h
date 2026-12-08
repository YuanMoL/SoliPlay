#ifndef SOLI_KV_TYPE_OPERATE_H
#define SOLI_KV_TYPE_OPERATE_H
#include "../../../iplugin_struct.h"
#include <string.h>

static const size_t SIZE_SOLI_TYPE = sizeof(SoliKVType);

static const size_t SIZE_SOLI_INT = sizeof(SoliINT);
static const size_t SIZE_SOLI_FLOAT = sizeof(SoliFLOAT);

static const size_t SIZE_SOLI_BOOL = sizeof(SoliBOOL);

static const size_t SIZE_SOLI_LEN = sizeof(uint32_t);
static const size_t SIZE_SOLI_SIZE = sizeof(uint32_t);

static SoliKVType readType(const uint8_t* type) {
	SoliKVType t;
	memcpy(&t, type, sizeof(t));
	return t;
}

static SoliINT readINT(const uint8_t* value) {
	SoliINT num;
	memcpy(&num, value, sizeof(num));
	return num;
}

static SoliFLOAT readFLOAT(const uint8_t* value) {
	SoliFLOAT num;
	memcpy(&num, value, sizeof(num));
	return num;
}

static SoliBOOL readBOOL(const uint8_t* value) {
	SoliBOOL b;
	memcpy(&b, value, sizeof(b));
	return b;
}

static SoliStrLen readSTRING(const uint8_t* value, char* dst) {
	SoliStrLen len;
	memcpy(&len, value, sizeof(len));

	if (dst != NULL) {
		value += sizeof(len);
		memcpy(dst, value, len);
	}

	return len;
}

static SoliCSize readCSIZE(const uint8_t* contain) {
	SoliCSize s;
	memcpy(&s, contain, sizeof(s));
	return s;
}

#endif