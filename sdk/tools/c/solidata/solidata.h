#ifndef SOLIDATA_H
#define SOLIDATA_H

#include "internal/solidata_basic_type.h"
#include "internal/solidata_type_operate.h"

#include <stdlib.h>

static const SoliDataArchVer SOLIDATA_ARCH_VERSION = 1;

SoliDataValue parseValue(SoliData src, size_t* offest) {
	SoliDataValue data;
	size_t offType = readType(src, &data.type);
	
	size_t offValue = 0;
	switch (data.type) {
		case SOLI_INT: {
			offValue = readINT(src + offType, &data.v.i);
			break;
		}
		case SOLI_FLOAT: {
			offValue = readFLOAT(src + offType, &data.v.f);
			break;
		}
		case SOLI_BOOL: {
			offValue = readBOOL(src + offType, &data.v.b);
			break;
		}
		case SOLI_STRING: {
			offValue = readSTRING(src + offType, NULL, &data.v.str.len);
			data.v.str.chars = (char*)calloc(data.v.str.len, sizeof(char));
			offValue = readSTRING(src + offType, data.v.str.chars, &data.v.str.len);
			break;
		}
		case SOLI_ARRAY: {
			offValue = readCSIZE(src + offType, &data.v.array.size);
			data.v.array.elements = (SoliDataValue*)calloc(data.v.array.size, sizeof(SoliDataValue));
			
			for (int i = 0; i < data.v.array.size; ++i) {
				size_t offest = 0;
				*(data.v.array.elements + i) = parseValue(src + offType + offValue, &offest);
				offValue += offest;
			}

			break;
		}
		case SOLI_DICT: {
			offValue = readCSIZE(src + offType, &data.v.dict.size);
			data.v.dict.elements = (SoliDataEntry*)calloc(data.v.dict.size, sizeof(SoliDataEntry));

			for (int i = 0; i < data.v.dict.size; ++i) {
				readSTRING(src + offType + offValue, NULL, &(data.v.dict.elements + i)->key.len);
				(data.v.dict.elements + i)->key.chars = (char*)calloc((data.v.dict.elements + i)->key.len, sizeof(char));
				offValue += readSTRING(src + offType, (data.v.dict.elements + i)->key.chars, &(data.v.dict.elements + i)->key.len);

				size_t offest = 0;
				(data.v.dict.elements + i)->value = parseValue(src + offType + offValue, &offest);
				offValue += offest;
			}

			break;
		}
		case SOLI_NONE: {
			break;
		}
		default: {
			data.type = SOLI_INVALID;
			break;
		}
	}

	if (offest != NULL) *offest = offType + offValue;
	return data;
}

SoliDataValue parseSoliData(SoliData src) {
	if (src == NULL) {
		SoliDataValue data;
		data.type = SOLI_INVALID;
		return data;
	}

	SoliDataArchVer av;
	memcpy(&av, src, sizeof(SoliDataArchVer));

	if (av != SOLIDATA_ARCH_VERSION) {
		SoliDataValue data;
		data.type = SOLI_INVALID;
		return data;
	}

	return parseValue(src + sizeof(SoliDataArchVer), NULL);
}

size_t dumpValue(SoliData dst, SoliDataValue value) {
	size_t tempoffType = writeType(dst, value.type);
	size_t offType = 0;
	if (dst != NULL) offType = tempoffType;

	size_t offValue = 0;
	switch (value.type) {
	case SOLI_INT: {
		offValue = writeINT(dst + offType, value.v.i);
		break;
	}
	case SOLI_FLOAT: {
		offValue = writeFLOAT(dst + offType, value.v.f);
		break;
	}
	case SOLI_BOOL: {
		offValue = writeBOOL(dst + offType, value.v.b);
		break;
	}
	case SOLI_STRING: {
		offValue = writeSTRING(dst + offType, value.v.str.chars, value.v.str.len);
		break;
	}
	case SOLI_ARRAY: {
		offValue = writeCSIZE(dst + offType, value.v.array.size);

		for (int i = 0; i < value.v.array.size; ++i) {
			offValue += dumpValue(dst + offType + offValue, *(value.v.array.elements + i));
		}

		break;
	}
	case SOLI_DICT: {
		offValue = readCSIZE(dst + offType, &value.v.dict.size);
		value.v.dict.elements = (SoliDataEntry*)calloc(value.v.dict.size, sizeof(SoliDataEntry));

		for (int i = 0; i < value.v.dict.size; ++i) {
			offValue += writeSTRING(dst + offType, (value.v.dict.elements + i)->key.chars, (value.v.dict.elements + i)->key.len);
			offValue += dumpValue(dst + offType + offValue, (value.v.dict.elements + i)->value);
		}

		break;
	}
	case SOLI_NONE: {
		break;
	}
	default: {
		break;
	}
	}

	return offType + offValue;
}

SoliData dumpSoliData(SoliDataValue value) {
	size_t len = dumpValue(NULL, value);
	SoliData data = (SoliData)calloc(1, sizeof(uint8_t) * len);
	dumpValue(data, value);
	return data;
}


#endif