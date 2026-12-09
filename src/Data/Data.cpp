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


#include <sstream>
#include <time.h>

#include "src/Data/Data.h"
#include "src/Utilities/Exception.h"


namespace DTA {

	ObjKey::ObjKey(const std::string& hdl, const std::string& tag)
		: m_hdl(hdl), m_tag(tag)
	{
	}

	const std::string& ObjKey::handle() const
	{
		return m_hdl;
	}

	const std::string& ObjKey::tag() const
	{
		return m_tag;
	}

	std::vector<std::string> ObjKey::keyVector() const
	{
		std::vector<std::string> ret(2U, m_hdl);
		ret[1] = m_tag;
		return ret;
	}

	bool ObjKey::isValid() const
	{
		return !m_hdl.empty();
	}

	bool ObjKey::operator<(const ObjKey& oKey) const
	{
		return m_hdl == oKey.m_hdl ? m_tag < oKey.m_tag : m_hdl < oKey.m_hdl;
	}

	std::ostream& operator<<(std::ostream& out, const ObjKey& objKey)
	{
		out << objKey.m_hdl;
		return out;
	}


	// Static containers	
	DataRepository& getRepository()
	{
		static DataRepository dRep;
		return dRep;
	}

	std::string stripCounter(const std::string& keyCounter)
	{
		auto it = keyCounter.find(OI_COUNT);
		return keyCounter.substr(0U, it);
	}


	DataObject<Data::numerics_type> Data::m_numerics = DataObject<Data::numerics_type>();
	
	// Static functions
	std::string Data::putNumerics(numerics_type& numerics, const std::string& nname){
		return m_numerics.put(nname, numerics);
	}

	Data::numerics_type Data::getNumerics(const std::string& nname){
		return m_numerics.get(nname);
	}

	std::vector<std::string> Data::keysNumerics(){
		return m_numerics.keys();
	}


	std::string Data::clear(){
		m_numerics.clear();

		getRepository().clear();

		// Return with time stamp
		time_t rawtime;
		struct tm timeinfo;
		char buffer [50];
		time ( &rawtime );
		// localtime_s(&timeinfo, &rawtime);
		strftime (buffer, 50, "%I:%M:%S", &timeinfo);
		return std::string("All objects cleared @") + std::string(buffer) +  " !";
	} 

	std::vector<std::vector<std::string>> Data::keys(DTA::TRAITS::FunctionType fType)
	{
		auto keyVec = getRepository().keys(fType);
		std::vector<std::vector<std::string>> ret;
		std::for_each(keyVec.cbegin(), keyVec.cend(), [&](const ObjKey& key) { ret.push_back(key.keyVector()); });
		return ret;
	}

}