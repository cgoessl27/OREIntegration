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


#ifndef _TESTINTERFACE_
#define _TESTINTERFACE_

#include "src/Utilities/Definitions.h"
#if defined(_WIN64) && defined(_XL)
#include "src/Data/ExcelLink/VariantUtils.h"
#endif

#include <string>

namespace DTA {
	class Specification;
}

namespace MRA {
	DLLAPI std::string OREIntGeneric(const std::string& function, const DTA::Specification& spec);
}

#if defined(_WIN64) && defined(_XL)

DLLAPI VARIANT __stdcall OI_Generic_VBA(VARIANT FAR* vFunction, VARIANT FAR* vKeyValueGroupTriplets);

DLLAPI XLL::LPOPER WINAPI OI_Generic(XLL::LPOPER xlFunction, XLL::LPOPER xlKeys1, XLL::LPOPER xlValues1, XLL::LPOPER xlKeys2, XLL::LPOPER xlValues2, XLL::LPOPER xlKeys3, XLL::LPOPER xlValues3, XLL::LPOPER xlKeys4, XLL::LPOPER xlValues4, XLL::LPOPER xlKeys5, XLL::LPOPER xlValues5);

#endif

#endif // _TESTINTERFACE_


