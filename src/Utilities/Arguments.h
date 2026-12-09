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

#ifndef _ARGUMENTS_
#define _ARGUMENTS_

#include <string>
#include <map>

namespace UTL {

	class Arguments 
	{
	private:
		typedef std::map<std::string, std::string> store_type;
		store_type m_arguments;

	public:
		Arguments(int argc, char* argv[]);
		Arguments(const std::string& line);
		Arguments(const store_type& arguments) : m_arguments(arguments) {}

		bool exists(const std::string& key) const;
		std::string get(const std::string& key) const;
		void printContents(void) const;

	};

}

#endif // _ARGUMENTS_

