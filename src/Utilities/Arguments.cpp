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


#include <cstring>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include "src/Utilities/Arguments.h"

namespace UTL {

	Arguments::Arguments(int argc, char* argv[])
	{
		if (argc>1)
		{
			for (int i=1; i<argc; ++i)
			{
				std::string key(argv[i]);
				while (!key.compare(0, 1 , "-") && key.size() > 1) key = key.substr(1, key.size()-1);
			
				std::string value;
				if (i+1 < argc){
					std::string tvalue = argv[i+1];
					if (tvalue.compare(0, 1 , "-")){
						value = tvalue;
						++i;
					}
				}

				m_arguments.insert(std::pair<std::string, std::string>(key, value));
			}
		}
	}
	
	Arguments::Arguments(const std::string& line)
	{
		size_t posS = 0, posE = 0, count = 0;
		std::string str = line, tkey, tvalue;
		while (posS != std::string::npos){ 
			posS = str.find_first_of("-", posS);
			posE = std::min<size_t>(str.size()-1, str.find_first_of(" ", posS));
			if (posS != std::string::npos && posS < str.size()-1) {
				tkey = str.substr(posS+1, posE-posS-1);
				posS = str.find_first_not_of(" ", posE);
				posE = std::min<size_t>(str.size()-1, str.find_first_of(" ", posS));
				if (posS != std::string::npos && posS < str.size()) {
					tvalue = str.substr(posS, posE-posS);
					m_arguments.insert(std::pair<std::string, std::string>(tkey, tvalue));
				}
			}
			posS = str.find_first_of(" ", posE);
			if (posS != std::string::npos) {
				str = str.substr(posS, str.size());
				posS = 0;
			}
		} 
		
		// one could also go along these lines		
		// std::string s[] = {"dummy", "-a", "xxx", "-b", "yyy", "-c", "zzz"};
		// std::vector<char*> ss;
		// std::transform(std::begin(s), std::end(s), std::back_inserter(ss), [](std::string& sss) -> char* { sss.push_back(0); return &sss[0]; });
		// ss.push_back(0);
		// char** args = ss.data();
		// UTL::Arguments(ss.size()-1, args);

	}

	bool Arguments::exists(const std::string& key) const
	{
		return (m_arguments.find(key) != m_arguments.end()); // QRM: replaced == with != 
	}

	std::string Arguments::get(const std::string& key) const
	{
		if (exists(key)) return m_arguments.find(key)->second;
		else return std::string();
	}

	void Arguments::printContents(void) const
	{
		std::cout << "\n";
		for (store_type::const_iterator it = m_arguments.begin(); it != m_arguments.end(); ++it){
			std::cout << std::setw(10) << it->first << "\t" << it->second << "\n";
		}
		std::cout << "\n";
	}

}