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

#include "src/Traits/Traits.h"

#include "src/Query/QueryTemplate.h"


namespace QRY {

	QueryTemplate::QueryTemplate(const std::string& item) : Query(DTA::TRAITS::QueryTypeInvalid, item) { };

	DTA::Variant QueryTemplate::query(const DTA::Specification& spec) const
	{
		return DTA::VValue<std::string>::make("Invalid query specification!");
	}

}
