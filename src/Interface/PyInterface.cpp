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

#include "src/Interface/PyInterface.h"

#include "src/Interface/Functions.h"
#include "src/Interface/GenericInterface.h"
#include "src/Traits/Traits.h"


namespace PYT {

	// *********************************************************************************************** //

	std::string OI_Function_PY(const std::string& function_type, const DTA::Specification& spec)
	{
		return MRA::OREIntFunction(DTA::TRAITS::getValue_FunctionType(function_type), spec);
	}

	// *********************************************************************************************** //

	DTA::Variant OI_Query_PY(const std::string& querytype, const std::string& queryitem, const DTA::Specification& spec)
	{
		return MRA::OREIntQuery(DTA::TRAITS::getValue_QueryType(querytype), queryitem, spec);
	}

	// *********************************************************************************************** //

	DTA::Variant OI_Result_PY(const std::string& object, const std::string& handle, const std::string& group, const std::string& item, const std::string& index)
	{
		return MRA::OREIntResult(object, handle, group, item, index);
	}

	// *********************************************************************************************** //

	std::string OI_Generic_PY(const std::string& function, const DTA::Specification& spec)
	{
		return MRA::OREIntGeneric(function, spec);
	}

	// *********************************************************************************************** //

}
