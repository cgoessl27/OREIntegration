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


#include <algorithm>
#include <charconv>
#include <cmath>
#include <sstream>
#include <time.h>

#include "src/Utilities/Utilities.h"
#include "src/Utilities/Exception.h"

#include <boost/date_time/gregorian/gregorian.hpp>

namespace UTL {

	void removeBlanks(std::string& s, bool removeTabs)
	{
		s.erase(std::remove_if(s.begin(), s.end(), [&](char c) -> bool { return (removeTabs ? (c == ' ' || c == '\t') : c == ' '); }), s.end());
	}

	bool isBlank(const std::string& s, bool includeTabs)
	{
		std::string s_ = s;
		removeBlanks(s_, includeTabs);
		return (s_.size() ? false : true);
	}

	std::vector<std::string> chopString(const std::string& s, size_t lim)
	{
		std::vector<std::string> res;
		size_t n = s.size() / lim + 1U;
		res.reserve(n);
		size_t pos = 0;
		for (size_t i = 0; i<n - 1; ++i, pos += 255U) {
			res.push_back(s.substr(pos, pos + 255U));
		}
		res.push_back(s.substr(pos));
		return res;
	}
	
	std::string doubleToString(double d)
	{
		if (d == std::floor(d) && std::abs(d) < 1e15)
			return std::to_string(static_cast<long long>(d));
		char buf[64];
		const auto res = std::to_chars(buf, buf + sizeof(buf), d);
		if (res.ec != std::errc())
			OI_THROW("Unable to format double value!");
		return std::string(buf, res.ptr);
	}

	std::string excelDateToString(long serial)
	{
		// Excel serial numbers count the days since 1899-12-31 (valid from 1900-03-01 on)
		if (serial < 61)
			OI_THROW("Invalid Excel date serial number " + std::to_string(serial) + "!");
		return boost::gregorian::to_iso_extended_string(boost::gregorian::date(1899, 12, 30) + boost::gregorian::days(serial));
	}

	std::vector<std::string> readLines(const std::string& fileName)
	{
		std::ifstream f(fileName);
		if (!f)
			OI_THROW("Cannot open file " + fileName + "!");
		std::vector<std::string> lines;
		for (std::string l; std::getline(f, l); ) {
			if (!l.empty() && l.back() == '\r')		// file with Windows line ends
				l.pop_back();
			lines.push_back(l);
		}
		return lines;
	}

	std::string currentTime()
	{
		time_t rawtime = time(0);
		tm timeinfo;
		#if defined(_WIN64) || defined(_UTL_CURRENT_TIME)
			localtime_s( &timeinfo, &rawtime );
		#else
			timeinfo = *localtime(&rawtime);
		#endif
		char buffer[50];
		strftime(buffer, 50, "%I:%M:%S", &timeinfo);
		return std::string(buffer);
	}

}

