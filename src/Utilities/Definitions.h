/*
 * Copyright (c) 2026 Christoff Gössl
 *
 * This file is part of OREIntegration.
 *
 * OREIntegration is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * OREIntegration is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with OREIntegration. If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: LGPL-3.0-or-later
 */


#ifndef _DEFINITIONS_
#define _DEFINITIONS_

#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <algorithm>

#include "ql/shared_ptr.hpp"


// General
#define OI_STRINGSEP "/"
#define OI_COUNT "#"
#define OI_DEFAULT_TAG std::string("_DEFAULT_TAG_")
#define OI_CALIBRATION_TAG std::string("_CALIBRATION_TAG_")

// Global typedefs
typedef long date_type;

// Dates
#define DATE_BASE_YEAR 1900L 
#define DATE_MAX_YEAR 2199L  
#define DATE_EXCEL_MIN 367L  
#define DATE_EXCEL_OFFSET 0L
#define DATE_MAX 109574 // 2199-12-31

// Math
#define OI_EPSILON 1.0E-10
#define OI_GAUSS_NODES 5
#define DOUBLE_EPSILON std::numeric_limits<double>::epsilon()
#define FLOAT_EPSILON std::numeric_limits<float>::epsilon()

// C Linkage for GCC
#ifdef _GCC
	#define DLLAPI extern "C" __declspec(dllexport)
#else
	#define DLLAPI extern
#endif

// std:: or boost::shared_ptr
#define QL_USE_STD_SHARED_PTR

#endif // _DEFINITIONS_

