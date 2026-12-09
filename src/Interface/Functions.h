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

#ifndef INTERFACE_FUNCTIONS
#define INTERFACE_FUNCTIONS

#include <string>
#include "src/Traits/Traits.h"
#include "src/Utilities/Definitions.h"


namespace DTA {
	class Specification;
	class Variant;
}

namespace MRA {

	DLLAPI std::string OREIntFunction(const DTA::TRAITS::FunctionType& functiontype, const DTA::Specification& spec);

	DLLAPI DTA::Variant OREIntQuery(const DTA::TRAITS::QueryType& querytype, const std::string& queryitem, const DTA::Specification& spec);

	DLLAPI DTA::Variant OREIntResult(const std::string& object, const std::string& handle = "", const std::string& group = "", const std::string& item = "", const std::string& index = "");

}

#endif // INTERFACE_FUNCTIONS


