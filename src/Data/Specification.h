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


#ifndef SPECIFICATION_
#define SPECIFICATION_

#include <vector>
#include <string>
#include <tuple>
#include <memory>
#include <map>

#include "src/Data/Data.h"
#include "src/Data/Variant.h"
#include "src/Traits/Traits.h"

#if defined(_WIN64) && defined(_XL)
#include "src/Data/ExcelLink/ExcelLink.h"
#include "src/Data/ExcelLink/OperUtils.h"
#endif


namespace DTA {
	
	class Specification
	{
	public:	
		typedef Specification storage_type;
		static const size_t storage_id;

		typedef std::pair<std::string, std::string> key_type;
		typedef std::map<key_type, Variant> map_type;

	private:
		static Variant emptyVariant;
		
		map_type m_specification_map;
		std::vector<std::string> m_group_keys;

		#if defined(_WIN64) && defined(_XL)
			bool decode(const XLL::OPER* keys, const XLL::OPER* values, const std::string& group = std::string() );
		#endif

	public:
		Specification() { };
		Specification(const Variant& args);
		Specification(const Specification& spec); 

		#if defined(_WIN64) && defined(_XL)
			Specification(	const XLL::OPER* keys, const XLL::OPER* values, 
							const XLL::OPER* keys_1, const XLL::OPER* values_1, const XLL::OPER* keys_2, const XLL::OPER* values_2, 
							const XLL::OPER* keys_3, const XLL::OPER* values_3, const XLL::OPER* keys_4, const XLL::OPER* values_4,
							const XLL::OPER* keys_5 = 0, const XLL::OPER* values_5 = 0, const XLL::OPER* keys_6 = 0, const XLL::OPER* values_6 = 0,
							const XLL::OPER* keys_7 = 0, const XLL::OPER* values_7 = 0, const XLL::OPER* keys_8 = 0, const XLL::OPER* values_8 = 0); 
		#endif

		Specification& operator= (const Specification& spec);  

		const Variant& get (const std::string& handle, const std::string& group = std::string(), const std::string& desc = std::string()) const;
		const Specification getGroup(const std::string& group) const;
		void put(const Variant& specitem, const std::string& handle, const std::string& group = std::string());
		void putGroup(const Specification& spec, const std::string& group);
		void includeSpec(const Specification& spec);
		void remove(const std::string& handle, bool removeGroup = true);
		void clear();

		bool exists(const std::string& handle, const std::string& group = std::string()) const;
		const bool redirect(const std::string& handle) const;

		const map_type& specificationMap() const { return m_specification_map; }
		const std::vector<std::string>& groupKeys() const { return m_group_keys; }
		
		void serialiseXML(std::list<std::string>& serialisation, const std::string& indent) const;
		static Specification deserialiseXML(const std::list<std::string>& serialisation);

	};

	// Helper functions
	template <class O> QuantLib::ext::shared_ptr<const O> build(const std::string& trait, const Specification& spec) {
		if (!spec.redirect(trait)) {
			return DTA::Data::get<O>(DTA::VValue<std::string>::get(spec.get(trait)));
		}
		else {
			DTA::Specification spec_ts = spec.getGroup(trait);
			spec_ts.put(DTA::VValue<std::string>::make(trait), "HANDLE");
			return QuantLib::ext::make_shared<const O>(O::build(spec_ts));
		}
	}


}

#endif // SPECIFICATION_