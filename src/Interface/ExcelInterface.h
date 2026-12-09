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


#ifndef _EXCELINTERFACE_
#define _EXCELINTERFACE_

#include "src/Data/ExcelLink/OperType.h"



DLLAPI XLL::LPOPER WINAPI OI_Function(XLL::LPOPER xlFunction, XLL::LPOPER xlKeys, XLL::LPOPER xlValues, XLL::LPOPER xlKeys1, XLL::LPOPER xlValues1, XLL::LPOPER xlKeys2, XLL::LPOPER xlValues2, XLL::LPOPER xlKeys3, XLL::LPOPER xlValues3, XLL::LPOPER xlKeys4, XLL::LPOPER xlValues4, XLL::LPOPER xlKeys5, XLL::LPOPER xlValues5, XLL::LPOPER xlKeys6, XLL::LPOPER xlValues6, XLL::LPOPER xlKeys7, XLL::LPOPER xlValues7, XLL::LPOPER xlKeys8, XLL::LPOPER xlValues8);

DLLAPI XLL::LPOPER WINAPI OI_Link(XLL::LPOPER xlTarget, XLL::LPOPER xlLink);

DLLAPI XLL::LPOPER WINAPI OI_Result(XLL::LPOPER xlObject, XLL::LPOPER xlKey1, XLL::LPOPER xlKey2, XLL::LPOPER xlKey3, XLL::LPOPER xlKey4, XLL::LPOPER xlOptions);

DLLAPI XLL::LPOPER WINAPI OI_Query(XLL::LPOPER xlQuery, XLL::LPOPER xlItem, XLL::LPOPER xlKeys1, XLL::LPOPER xlValues1, XLL::LPOPER xlKeys2, XLL::LPOPER xlValues2, XLL::LPOPER xlKeys3, XLL::LPOPER xlValues3, XLL::LPOPER xlKeys4, XLL::LPOPER xlValues4, XLL::LPOPER xlKeys5, XLL::LPOPER xlValues5);


#endif // _EXCELINTERFACE_


