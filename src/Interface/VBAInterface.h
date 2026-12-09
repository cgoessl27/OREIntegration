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


#ifndef _VBAINTERFACE_
#define _VBAINTERFACE_

#include "src/Data/ExcelLink/VariantUtils.h"
#include "src/Utilities/Definitions.h"


DLLAPI VARIANT __stdcall OI_Function_VBA(VARIANT FAR* vFunction, VARIANT FAR* vKeyValueGroupTriplets);

DLLAPI VARIANT __stdcall OI_Result_VBA(VARIANT FAR* vHandle, VARIANT FAR* vKey1, VARIANT FAR* vKey2, VARIANT FAR* vKey3, VARIANT FAR* vKey4);

DLLAPI VARIANT __stdcall OI_Query_VBA(VARIANT FAR* vQuery, VARIANT FAR* vItem, VARIANT FAR* vKeyValueGroupTriplets);

#endif // _VBAINTERFACE_


