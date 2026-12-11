#ifndef SOLI_KV_TYPE_OPERATE_H
#define SOLI_KV_TYPE_OPERATE_H
#include "../../../../iplugin_struct.h"
#include <string.h>

static const size_t SIZE_SOLI_TYPE = sizeof(SoliDataType);

static const size_t SIZE_SOLI_INT = sizeof(SoliINT);
static const size_t SIZE_SOLI_FLOAT = sizeof(SoliFLOAT);

static const size_t SIZE_SOLI_BOOL = sizeof(SoliBOOL);

static const size_t SIZE_SOLI_LEN = sizeof(uint32_t);
static const size_t SIZE_SOLI_SIZE = sizeof(uint32_t);

static size_t readType(const uint8_t* src, SoliDataType* out) {
	if (out != NULL) memcpy(out, src, SIZE_SOLI_TYPE);
	return SIZE_SOLI_TYPE;
}

static size_t writeType(uint8_t* dst, SoliDataType type) {
	if (dst != NULL) memcpy(dst, &type, SIZE_SOLI_TYPE);
	return SIZE_SOLI_TYPE;
}

static size_t readINT(const uint8_t* src, SoliINT* out) {
	if (out != NULL) memcpy(out, src, SIZE_SOLI_INT);
	return SIZE_SOLI_INT;
}

static size_t writeINT(uint8_t* dst, SoliINT value) {
	if (dst != NULL) memcpy(dst, &value, SIZE_SOLI_INT);
	return SIZE_SOLI_INT;
}

static size_t readFLOAT(const uint8_t* src, SoliFLOAT* out) {
	if (out != NULL) memcpy(out, src, SIZE_SOLI_FLOAT);
	return SIZE_SOLI_FLOAT;
}

static size_t writeFLOAT(uint8_t* dst, SoliFLOAT value) {
	if (dst != NULL) memcpy(dst, &value, SIZE_SOLI_FLOAT);
	return SIZE_SOLI_FLOAT;
}

static size_t readBOOL(const uint8_t* src, SoliBOOL* out) {
	if (out != NULL) memcpy(out, src, SIZE_SOLI_BOOL);
	return SIZE_SOLI_BOOL;
}

static size_t writeBOOL(uint8_t* dst, SoliBOOL value) {
	if (dst != NULL) memcpy(dst, &value, SIZE_SOLI_BOOL);
	return SIZE_SOLI_BOOL;
}

static size_t readSTRING(const uint8_t* src, char* outStr, SoliStrLen* outLen) {
	SoliStrLen len;
	memcpy(&len, src, SIZE_SOLI_LEN);

	if (outLen != NULL) *outLen = len;
	if (outStr != NULL) memcpy(outStr, src + SIZE_SOLI_LEN, len);

	return SIZE_SOLI_LEN + len;
}

static size_t writeSTRING(uint8_t* dst, const char* srcStr, SoliStrLen len) {
	if (srcStr == NULL || len == 0) {
		len = 1;
		srcStr = "\0";
	}

	if (dst != NULL) memcpy(dst, &len, SIZE_SOLI_LEN);
	if (dst != NULL) memcpy(dst + SIZE_SOLI_LEN, srcStr, len);
	

	return SIZE_SOLI_LEN + len;
}

static size_t readCSIZE(const uint8_t* src, SoliCSize* out) {
	if (out != NULL) memcpy(out, src, SIZE_SOLI_SIZE);
	return SIZE_SOLI_SIZE;
}

static size_t writeCSIZE(uint8_t* dst, SoliCSize size) {
	if (dst != NULL) memcpy(dst, &size, SIZE_SOLI_SIZE);
	return SIZE_SOLI_SIZE;
}

#endif