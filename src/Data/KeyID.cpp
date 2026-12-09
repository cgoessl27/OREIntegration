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


#include "src/Data/KeyID.h"

namespace DTA {

	// Helper function

	const std::string toString(const std::string& str)
	{
		return str;
	}

	const std::string cleanCount(const std::string& str)
	{
		std::string cleanStr;
		size_t pos;
		pos = str.find_last_of(OI_COUNT);
		if (pos == std::string::npos) cleanStr = str;
		else cleanStr = str.substr(0, pos);
		return cleanStr;
	}

	const bool null(const std::string& str)
	{
		return str.empty();
	}

}

