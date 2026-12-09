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


#include "src/Data/Specification.h"

#include "src/Traits/Traits.h"
#include "src/Utilities/Exception.h"


namespace DTA {

	const size_t Specification::storage_id = DTA::TRAITS::FT_SPECIFICATION;
 
	Variant Specification::emptyVariant = Variant();

	Specification::Specification(const Variant& args)
	{
		// Variant args is supposed to have the structure
		// -- key		(e.g. SECURITY_HANDLE)
		// -- value(s)
		// or
		// -- key		(e.g. RUNNING_FEE)
		// -- value(s)
		// -- group		(e.g. security_payments)

		size_t rows = DTA::VClass::rows(args);
		size_t cols = DTA::VClass::cols(args);
		if (cols != 2 && cols != 3){
			std::stringstream s;
			s << "Incompatible variant dimensions: expected 2 or 3 columns but got (rows,columns)=(" << rows << ", " << cols << ")!";
			OI_THROW(s.str());
		}
		if (cols == 2){
			for (size_t i=0; i<rows; ++i){
				key_type mapkey(DTA::VValue<std::string>::get(DTA::VClass::getElement(args,i,0)), std::string());
				m_specification_map.insert(std::pair<key_type, Variant>(mapkey, DTA::VClass::getElement(args,i,1)));
			}
		}else if (cols == 3){
			for (size_t i=0; i<rows; ++i){
				key_type mapkey(DTA::VValue<std::string>::get(DTA::VClass::getElement(args,i,0)), DTA::VValue<std::string>::get(DTA::VClass::getElement(args,i,2)));
				m_specification_map.insert(std::pair<key_type, Variant>(mapkey, DTA::VClass::getElement(args,i,1)));
			}
		}
	}

#if defined(_WIN64) && defined(_XL)	
	Specification::Specification(const XLL::OPER* keys, const XLL::OPER* values, 
								 const XLL::OPER* keys_1, const XLL::OPER* values_1, const XLL::OPER* keys_2, const XLL::OPER* values_2,
								 const XLL::OPER* keys_3, const XLL::OPER* values_3, const XLL::OPER* keys_4, const XLL::OPER* values_4,
								 const XLL::OPER* keys_5, const XLL::OPER* values_5, const XLL::OPER* keys_6, const XLL::OPER* values_6,
								 const XLL::OPER* keys_7, const XLL::OPER* values_7, const XLL::OPER* keys_8, const XLL::OPER* values_8)
	{
		m_group_keys = std::vector<std::string>(8, std::string());
		if (!XLL::OPERGet::isEmpty(keys))
			decode(keys, values);
		if (!XLL::OPERGet::isEmpty(keys_1))
			decode(keys_1, values_1, m_group_keys[0]);
		if (!XLL::OPERGet::isEmpty(keys_2))
			decode(keys_2, values_2, m_group_keys[1]);
		if (!XLL::OPERGet::isEmpty(keys_3))
			decode(keys_3, values_3, m_group_keys[2]);
		if (!XLL::OPERGet::isEmpty(keys_4))
			decode(keys_4, values_4, m_group_keys[3]);
		if (!XLL::OPERGet::isEmpty(keys_5))
			decode(keys_5, values_5, m_group_keys[4]);
		if (!XLL::OPERGet::isEmpty(keys_6))
			decode(keys_6, values_6, m_group_keys[5]);
		if (!XLL::OPERGet::isEmpty(keys_7))
			decode(keys_7, values_7, m_group_keys[6]);
		if (!XLL::OPERGet::isEmpty(keys_8))
			decode(keys_8, values_8, m_group_keys[7]);
	}


	bool Specification::decode(const XLL::OPER* keys, const XLL::OPER* values, const std::string& group)
	{
		if (!keys && !values) return false;

		// Determine rows and columns of keys and values
		size_t krows = (XLL::OPERGet::isMatrix(keys) ? XLL::OPERGet::rows(keys) : 1);
		size_t kcols = (XLL::OPERGet::isMatrix(keys) ? XLL::OPERGet::cols(keys) : 1);
		size_t vrows = (XLL::OPERGet::isMatrix(values) ? XLL::OPERGet::rows(values) : 1);
		size_t vcols = (XLL::OPERGet::isMatrix(values) ? XLL::OPERGet::cols(values) : 1);

		// Check for dimension mismatches
		if (kcols < 1 || krows < 1 || vcols < 1 || vrows < 1)
			return false;
		if (kcols == 1 && krows != 1 && krows != vrows)
			return false;			// key column size doesn't match value rows size
		if (krows == 1 && kcols != 1 && kcols != vcols)
			return false;			// key row size doesn't match value columns size

		// First tackle case where we want to read in a whole matrix where the 'keys' are just a single value
		if (kcols == 1 && krows == 1 && vcols > 1 && vrows > 1) {
			std::string lkey = XLL::OPERValue<std::string>::get(keys);
			map_type::key_type mapkey(lkey, "");
			m_specification_map.insert(std::pair<key_type, Variant>(mapkey, DTA::VClass::getOPER(values)));
			return true;
		}

			// Standard case: allow only one dimensional rows or columns of keys
		if (kcols == 1 || krows == 1){
			XLL::OPER tkey_, tval_;
			XLL::OPER *tkey = &tkey_;
			XLL::OPER *tval = &tval_;
			XLL::OPERGet::makeEmpty(tkey);
			XLL::OPERGet::makeEmpty(tval);

			// How many entries are ther
			size_t dimension = (kcols==1 ? krows : kcols);
			for (size_t i=0; i<dimension; ++i){
				// Get ith key entry ...
				std::string lkey;
				if (XLL::OPERGet::isVector(keys) || XLL::OPERGet::isMatrix(keys)){
					tkey = XLL::OPERGet::vectorCell(keys, i);
					lkey = XLL::OPERValue<std::string>::get(tkey);
					XLL::OPERGet::clear(tkey);
				}else{
					// ... or the only entry
					lkey = XLL::OPERValue<std::string>::get(keys);
				}

				// Now get the value entries
				Variant lval = DTA::VValue<double>::make(0);
				if (XLL::OPERGet::isVector(values) || XLL::OPERGet::isMatrix(values)){
					// Get entries
					if (kcols > 1){
						// Keys in a row => get ith column
						XLL::OPERGet::matrixCol(values, tval, i);
					}else if (krows > 1){
						// Keys in a column => get ith row
						XLL::OPERGet::matrixRow(values, tval, i);
					}else if (kcols == 1 && krows == 1 && vrows == 1){
						// Keys just one cell, one row of values
						XLL::OPERGet::matrixRow(values, tval, i);
					}else if (kcols == 1 && krows == 1 && vcols == 1){
						// Keys just one cell, one column of values
						XLL::OPERGet::matrixCol(values, tval, i);
					}
					lval = DTA::VClass::getOPER(tval);
				}else{
					// Just one value
					lval = DTA::VClass::getOPER(values);
				}

				// Do we have an indirection to one of the slots?
				if (DTA::TRAITS::getValue_SlotType(DTA::VValue<std::string>::get(lval)) != DTA::TRAITS::SlotType::SlotTypeInvalid)
					m_group_keys[static_cast<size_t>(DTA::TRAITS::getValue_SlotType(DTA::VValue<std::string>::get(lval)))] = lkey;
				map_type::key_type mapkey(lkey, group);
				if (lkey.size() && lval.type() != DTA::VariantType::Empty)
					m_specification_map.insert(std::pair<key_type, Variant>(mapkey, lval));

				XLL::OPERGet::clear(tval);
			}
			return true;
		}
		return false;
	}
	#endif

	Specification::Specification(const Specification& spec)	{
		m_specification_map = spec.m_specification_map;
		m_group_keys = spec.groupKeys();
	}

	Specification& Specification::operator= (const Specification& spec) {
		if (this != &spec) {
			m_specification_map = spec.m_specification_map;
			m_group_keys = spec.groupKeys();
		}
		return *this;
	}

	const Variant& Specification::get(const std::string& handle, const std::string& group, const std::string& desc) const
	{
		map_type::key_type mapkey(handle, group);
		map_type::const_iterator it = m_specification_map.find(mapkey), ed = m_specification_map.end();
		if (it != ed){
			return it->second;
		}else{
			Variant not_found = DTA::VValue<std::string>::make("Specification item not found!");
			return emptyVariant;
		}
	}

	const Specification Specification::getGroup(const std::string& group) const
	{
		Specification spec = Specification();
		map_type::const_iterator it = m_specification_map.begin(), ed = m_specification_map.end();
		for ( ; it != ed; ++it){
			if ( it->first.second == group ) spec.put(it->second, it->first.first, std::string());
		}
		return spec;
	}

	void Specification::put(const Variant& specitem, const std::string& handle, const std::string& group)
	{
		map_type::key_type mapkey(handle, group);
		m_specification_map[mapkey] = specitem;
	}

	void Specification::putGroup(const Specification& spec, const std::string& group)
	{
		size_t i = 0;
		DTA::TRAITS::SlotType s = DTA::TRAITS::SlotType(i);
		m_group_keys = std::vector<std::string>(static_cast<size_t>(DTA::TRAITS::SlotType::SlotTypeInvalid), std::string());
		while (!m_group_keys[static_cast<size_t>(s)].empty() && s != DTA::TRAITS::SlotType::SlotTypeInvalid) 
			++i;
		if (DTA::TRAITS::SlotType(i) == DTA::TRAITS::SlotType::SlotTypeInvalid)
			OI_THROW("Unable to add group " + group + " to specification. All slots used.");
		m_group_keys[static_cast<size_t>(s)] = group;
		map_type::key_type mapkey(group, "");
		m_specification_map[mapkey] = DTA::VValue<std::string>::make(DTA::TRAITS::getKey(s));

		map_type::const_iterator it = spec.m_specification_map.begin(), ed = spec.m_specification_map.end();
		for (  ; it != ed; ++it) {
			map_type::key_type mapkey(it->first.first, group);
			m_specification_map[mapkey] = it->second;
		}
	}

	void Specification::includeSpec(const Specification& spec)
	{
		// include key-value-pairs
		for (auto it : spec.m_specification_map) {
			m_specification_map.insert(std::pair<key_type, Variant>(it.first, it.second));
		}
		// update group keys
		for (auto it : spec.m_group_keys) {
			m_group_keys.push_back(it);
		}
		std::sort(m_group_keys.begin(), m_group_keys.end());
		m_group_keys.erase(std::unique(m_group_keys.begin(), m_group_keys.end()), m_group_keys.end());
		if (!m_group_keys.empty() && m_group_keys.front().empty()) m_group_keys.erase(m_group_keys.begin());
		while (m_group_keys.size() < 8)
			m_group_keys.push_back("");
	}

	void Specification::remove(const std::string& handle, bool removeGroup)
	{
		std::list<std::pair<key_type, Variant>> l;
		for (auto it : m_specification_map) {
			if (it.first.first == handle || (removeGroup && it.first.second == handle ))
				l.push_back(it);
		}
		for (auto it : l) {
			m_specification_map.erase(it.first);
		}

	}

	void Specification::clear()
	{
		#if defined(_WIN64) && defined(_XL)
			m_group_keys = std::vector<std::string>(8, std::string());
		#endif
		m_specification_map.clear();
	}

	const bool Specification::redirect(const std::string& handle) const
	{
		map_type::key_type mapkey(handle, "");
		map_type::const_iterator it = m_specification_map.find(mapkey), ed = m_specification_map.end();
		if ( it != ed ){
			if ( DTA::TRAITS::getValue_SlotType(DTA::VValue<std::string>::get(it->second)) != DTA::TRAITS::SlotType::SlotTypeInvalid ) return true;
		}
		return false;
	}

	bool Specification::exists(const std::string& handle, const std::string& group) const
	{
		map_type::key_type mapkey(handle, group);
		map_type::const_iterator it = m_specification_map.find(mapkey), ed = m_specification_map.end();
		return ( it != ed );
	}


	void Specification::serialiseXML(std::list<std::string>& serialisation, const std::string& indent) const
	{
		serialisation.push_back(indent + "<Specification>");
		map_type::const_iterator it = m_specification_map.begin(), ed = m_specification_map.end();
		for ( ; it!=ed; ++it) {
			serialisation.push_back(indent+indent + "<SItem>");
			serialisation.push_back(indent+indent+indent + "<SHandle>" + it->first.first + "</SHandle>");
			serialisation.push_back(indent+indent+indent + "<SGroup>" + it->first.second + "</SGroup>");
			it->second.serialiseXML(serialisation, indent+indent+indent);
			serialisation.push_back(indent+indent + " </SItem>");
		}
		serialisation.push_back(indent+" </Specification>");
	}

	Specification Specification::deserialiseXML(const std::list<std::string>& serialisation)
	{
		Specification spec;
		std::string handle, group; 
		std::list<std::string> block;
		std::list<std::string>::const_iterator it_, it = serialisation.begin(), ed = serialisation.end();
		for ( ; it != ed; ++it) {
			block.clear(); handle.clear(); group.clear();
			if (it->find("<SItem>") < it->size()) {
				++it;
				while (it != ed && it->find("</SItem>") > it->size()) {
					if (it->find("<SHandle>") < it->size()) {
						handle = it->substr(it->find("<SHandle>")+9, it->find("</SHandle>")-it->find("<SHandle>")-9);
					} else if (it->find("<SGroup>") < it->size()) {
						group  = it->substr(it->find("<SGroup>")+8,it->find("</SGroup>")-it->find("<SGroup>")-8);
					}else 
						block.push_back(*it);
					++it;
				}
				DTA::Variant v = DTA::Variant::deserialiseXML(block);
				spec.put(v, handle, group);
			}
		}
		return spec;
	}

}