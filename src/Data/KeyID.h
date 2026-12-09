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


#ifndef KEYID_
#define KEYID_

#include <sstream>
#include <string>
#include <vector>
#include "src/Utilities/Definitions.h"

namespace DTA {

	template<class T> class KeyID
	{
	public:
		typedef typename std::vector<std::string> return_string_type;

	private:
		const T m_handle, m_group, m_item, m_index;

	public:
		bool operator==(const KeyID& id_) const;
		bool operator<(const KeyID& id_) const;
		bool select(const KeyID& id_) const;
		const T& handle() const;
		const T& group() const;
		const T& item() const;
		const T& index() const;
		KeyID(const T& handle, const T& group=T(), const T& item=T(), const T& index=T());
		return_string_type KeyID_to_String() const;
	};


	// Helper function

	template<class T> const T toString(const T& t)
	{
		std::ostringstream oo;
		oo << t;
		return oo.str();
	}

	const std::string toString(const std::string& str);

	template<class T> const T cleanCount(const T& t)
	{
		return t;
	}

	const std::string cleanCount(const std::string& str);

	template<class T> const bool null(const T& t)
	{
		return t==0;
	}

	const bool null(const std::string& str);

	// Class member functions

	template<class T> KeyID<T>::KeyID(const T& handle, const T& group, const T& item, const T& index) : m_handle(cleanCount<T>(handle)), m_group(cleanCount<T>(group)), m_item(cleanCount<T>(item)), m_index(cleanCount<T>(index)) { }

	template<class T> bool KeyID<T>::operator==(const KeyID<T>& id_) const {
		if (m_handle != id_.m_handle) return false; 
		if (m_group  != id_.m_group)  return false; 
		if (m_item   != id_.m_item)   return false; 
		if (m_index  != id_.m_index)  return false; 
		return true;
	}

	template<class T> bool KeyID<T>::operator<(const KeyID<T>& id_) const {
		if (m_handle >  id_.m_handle) return false; 
		if (m_handle == id_.m_handle && m_group  >  id_.m_group)  return false; 
		if (m_handle == id_.m_handle && m_group  == id_.m_group && m_item   >  id_.m_item)   return false; 
		if (m_handle == id_.m_handle && m_group  == id_.m_group && m_item   == id_.m_item && m_index  >= id_.m_index)  return false; 
		return true;
	}

	template<class T> bool KeyID<T>::select(const KeyID<T>& id_) const {
		if (!null(id_.m_handle) && m_handle != id_.m_handle) return false; 
		if (!null(id_.m_group)	&& m_group  != id_.m_group)  return false; 
		if (!null(id_.m_item)	&& m_item   != id_.m_item)   return false; 
		if (!null(id_.m_index)	&& m_index  != id_.m_index)  return false; 
		return true;
	}

	template<class T> const T& KeyID<T>::handle() const 
	{
		return m_handle;
	}
		
	template<class T> const T& KeyID<T>::group() const 
	{
		return m_group;
	}
		
	template<class T> const T&  KeyID<T>::item() const 
	{
		return m_item;
	}
		
	template<class T> const T&  KeyID<T>::index() const 
	{
		return m_index;
	}

	template<class T> typename KeyID<T>::return_string_type KeyID<T>::KeyID_to_String() const
	{
		return_string_type returnString;
		returnString.push_back(toString(m_handle));
		returnString.push_back(toString(m_group));
		returnString.push_back(toString(m_item));
		returnString.push_back(toString(m_index));
		return returnString;
	}
}

#endif // _KEYID

