#ifndef IPLUGIN_STRUCT
#define IPLUGIN_STRUCT

#include <stdint.h>

/*
SoliPlay Host API
*/
typedef struct {
	void (*trace)(const char* msg);
	void (*debug)(const char* msg);
	void (*info)(const char* msg);
	void (*warn)(const char* msg);
	void (*error)(const char* msg);
	void (*fatal)(const char* msg);
} SoliLogAPI;

typedef struct {
	SoliLogAPI log;
} SoliHostAPI;

typedef uint64_t SOLI_PLUGIN_INSTANCE;

/*
SoLiPlay 插件入口函数
SoLiPlay Plugin Entry Function
*/
// Object 插件入口函数
typedef SOLI_PLUGIN_INSTANCE(*CreateInstanceFunc)(const SoliHostAPI hostAPI);
typedef void (*DestroyInstanceFunc)(const SOLI_PLUGIN_INSTANCE instance);

// Function 插件入口函数
typedef void (*InitPluginFunc)(const SoliHostAPI hostAPI);

/*
SoliPlay Data 基础类型
SoliPlay Data Basic Type
*/
enum SoliDataTypeTag {
	SOLI_INVALID = -1,

	SOLI_NONE = 0,

	SOLI_INT = 1,
	SOLI_FLOAT = 2,

	SOLI_BOOL = 3,

	SOLI_STRING = 4,

	SOLI_ARRAY = 5,
	SOLI_DICT = 6
};

typedef uint32_t SoliDataArchVer;

typedef uint8_t SoliDataType;
typedef int64_t SoliINT;
typedef double SoliFLOAT;
typedef uint8_t SoliBOOL;
typedef uint32_t SoliStrLen;
typedef uint32_t SoliCSize;

typedef uint8_t* SoliData;

#endif