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


#ifndef DATAOBJECT_
#define DATAOBJECT_

#include <assert.h>
#include <map>
#include <vector>
#include <string>
#include <sstream>
#include "src/Utilities/Definitions.h"

#include "src/Data/KeyID.h"


namespace DTA {

	template<class T> class DataObject
	{
	public:

		typedef std::string key_type;

	public:

		std::map<key_type, T > m_dataobjects;
		std::map<key_type, unsigned int> m_dataindices;

	public:

		std::string put(const std::string& objectname, T& object);
		T get(const std::string& objectname) const;
		void erase(const std::string& objectname);
		void clear();
		std::vector<key_type> keys() const;
	};

	template<class T> std::string DataObject<T>::put(const std::string& objectname, T& object)
	{
		size_t pos = objectname.find_last_of(OI_COUNT);
		key_type objectname_;
		std::ostringstream oo;

		if (pos == std::string::npos) objectname_ = objectname;
		else objectname_ = objectname.substr(0, pos);

		auto ito = m_dataobjects.find(objectname_);
		auto iti = m_dataindices.find(objectname_);
		
		if (ito == m_dataobjects.end() || iti == m_dataindices.end()){
			oo << 0;
			m_dataindices.insert(std::make_pair(objectname_, 0));
			m_dataobjects.insert(std::make_pair(objectname_, object));
		}else{
			unsigned int index = (1 + iti->second);
			oo << index;
			ito->second = object;
			iti->second = index;
		}
		return objectname_ + OI_COUNT + oo.str();
	}

	template<class T> T DataObject<T>::get(const std::string& objectname) const
	{
		size_t pos = objectname.rfind(OI_COUNT);
		key_type objectname_;

		if (pos == std::string::npos) objectname_ = objectname;
		else objectname_ = objectname.substr(0, pos);

		auto ito = m_dataobjects.find(objectname_);
		auto iti = m_dataindices.find(objectname_);
		
		if (ito == m_dataobjects.end() || iti == m_dataindices.end()){
			return T();
		}else{
			return ito->second;
		}
		return T();
	}

	template<class T> void DataObject<T>::erase(const std::string& objectname)
	{
		size_t pos = objectname.find_last_of(OI_COUNT);
		key_type objectname_;
		std::ostringstream oo;

		if (pos == std::string::npos) objectname_ = objectname;
		else objectname_ = objectname.substr(0, pos);

		m_dataobjects.erase(objectname_);
		m_dataindices.erase(objectname_);
	}

	template<class T> void DataObject<T>::clear(){
		m_dataobjects.clear();
		m_dataindices.clear();
	}

	template<class T> std::vector<typename DataObject<T>::key_type> DataObject<T>::keys() const
	{
		std::vector<key_type> ret;
		
		for(auto iter = m_dataobjects.begin(); iter != m_dataobjects.end(); ++iter)
			ret.push_back(iter->first);

		return ret;
	}

	// ***********************************************************************************************//

	template<class T> class KeyDataObject
	{
	public:

		typedef KeyID<std::string> key_type;
 
	private:

		std::map<key_type, T > m_dataobjects;
		std::map<key_type, unsigned int> m_dataindices;

	public:

		std::string put(const key_type& objectKey, T& object);
		T get(const key_type& objectKey) const;
		void erase(const key_type& objectKey);
		void clear();
		std::vector<typename KeyID<T>::return_string_type> keys() const;
	};

	template<class T> std::string KeyDataObject<T>::put(const key_type& objectKey, T& object)
	{
		size_t pos = objectKey.handle().find_last_of(OI_COUNT);
		std::string handle;
		std::ostringstream oo;

		if (pos == std::string::npos) handle = objectKey.handle();
		else handle = objectKey.handle().substr(0, pos);

		KeyDataObject<T>::key_type tkeyid(handle, objectKey.group(), objectKey.item(), objectKey.index());
		typename std::map<KeyDataObject<T>::key_type, T >::iterator ito = m_dataobjects.find(tkeyid);
		typename std::map<KeyDataObject<T>::key_type, unsigned int>::iterator iti = m_dataindices.find(tkeyid);
		
		if (ito == m_dataobjects.end() || iti == m_dataindices.end()){
			oo << 0;
			m_dataindices.insert(std::pair<KeyDataObject<T>::key_type, unsigned int>(tkeyid, 0));
			m_dataobjects.insert(std::pair<KeyDataObject<T>::key_type, T>(tkeyid, object));
		}else{
			unsigned int index = (1 + iti->second);
			oo << index;
			ito->second = object;
			iti->second = index;
		}
		return handle + OI_COUNT + oo.str();
	}

	template<class T> T KeyDataObject<T>::get(const key_type& objectKey) const
	{
		size_t pos = objectKey.handle().rfind(OI_COUNT);
		std::string handle;

		if (pos == std::string::npos) handle = objectKey.handle();
		else handle = objectKey.handle().substr(0, pos);

		KeyDataObject<T>::key_type tkeyid(handle, objectKey.group(), objectKey.item(), objectKey.index());
		typename std::map<KeyDataObject<T>::key_type, T>::const_iterator ito = m_dataobjects.find(tkeyid);
		typename std::map<KeyDataObject<T>::key_type, unsigned int>::const_iterator iti = m_dataindices.find(tkeyid);
		
		if (ito == m_dataobjects.end() || iti == m_dataindices.end()){
			return T();
		}else{
			return ito->second;
		}
		return T();
	}

	template<class T> void KeyDataObject<T>::erase(const key_type& objectKey)
	{
		size_t pos = objectKey.handle().rfind(OI_COUNT);
		std::string handle;

		if (pos == std::string::npos) handle = objectKey.handle();
		else handle = objectKey.handle().substr(0, pos);

		KeyDataObject<T>::key_type tkeyid(handle, objectKey.group(), objectKey.item(), objectKey.index());

		m_dataobjects.erase(tkeyid);
		m_dataindices.erase(tkeyid);
	}

	template<class T> void KeyDataObject<T>::clear(){
		m_dataobjects.clear();
		m_dataindices.clear();
	}

	template<class T> std::vector<typename KeyID<T>::return_string_type> KeyDataObject<T>::keys() const
	{
		std::vector<typename KeyID<T>::return_string_type> ret;
		
		for(auto iter = m_dataobjects.begin(); iter != m_dataobjects.end(); ++iter)
			ret.push_back(iter->first.KeyID_to_String());

		return ret;
	}
}

#endif // _DATAOBJECT_

