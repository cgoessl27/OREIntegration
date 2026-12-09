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


#ifndef _UTILITIES_
#define _UTILITIES_

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <regex>


namespace UTL {

	bool isBlank(const std::string& s, bool includeTabs = false);
	std::vector<std::string> chopString(const std::string& s, size_t lim = 255);

	std::string doubleToString(double d);
	std::string excelDateToString(long serial);
	std::vector<std::string> readLines(const std::string& fileName);

	std::string currentTime();

}

#endif // _UTILITIES_
