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

#ifndef _RINTERFACE_
#define _RINTERFACE_

#include "R.h"
#include "Rinternals.h"
#undef Realloc
#undef Free


extern "C" __declspec(dllexport) SEXP OI_Function_R(SEXP rFunction, SEXP rKeyValueGroupList);

extern "C" __declspec(dllexport) SEXP OI_Query_R(SEXP rQuery, SEXP rItem, SEXP rKeyValueGroupList);

extern "C" __declspec(dllexport) SEXP OI_Result_R(SEXP rHandle, SEXP rKey1, SEXP rKey2, SEXP rKey3, SEXP rKey4);

extern "C" __declspec(dllexport) SEXP OI_Generic_R(SEXP rFunction, SEXP rKeyValueGroupList);


#endif
