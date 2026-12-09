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


#include "src/Traits/Traits.h"

#include <map>

// ***********************************************************************************************//

#define BUILD_TRAIT_FUNCTIONS(__ENUM_NAME__, __KEY_GROUP__, __KEY_STRING__) \
		std::string   getKey(__ENUM_NAME__ value)     { return value > __ENUM_NAME__##Invalid ? __KEY_STRING__[__ENUM_NAME__##Invalid] : __KEY_STRING__[ value ];} \
		inline std::unordered_map<std::string,__ENUM_NAME__> getStringMap##__ENUM_NAME__() \
		{ \
			std::unordered_map<std::string,__ENUM_NAME__> strmap; \
			for(int i=0; i<=__ENUM_NAME__##Invalid; i++) { \
				strmap[__KEY_STRING__[i]] = __ENUM_NAME__(i); \
			} \
			return strmap; \
		} \
		__ENUM_NAME__ getValue_##__ENUM_NAME__(const std::string& key) { \
			static const std::unordered_map<std::string,__ENUM_NAME__> strmap = DTA::TRAITS::getStringMap##__ENUM_NAME__(); \
            auto it = strmap.find(key); \
            return it != strmap.end() ? it->second : __ENUM_NAME__(__ENUM_NAME__##Invalid); \
        } \
		std::ostream& operator<<(std::ostream& out, __ENUM_NAME__ val) { out << getKey(val); return out; } \

// ***********************************************************************************************//


namespace DTA {

	namespace TRAITS{

		std::vector< std::vector<std::string> > TraitDocumentation::traitDocumentation;

		TraitDocumentation::TraitDocumentation(const std::string& handle, const std::string& group, const char* keys[], size_t size ) : m_handle(handle), m_key_group(group) 
		{
			std::vector<std::string> t_key(1000);
			t_key.clear();
			t_key.push_back(m_handle);
			t_key.push_back(m_key_group);
			for ( size_t i=2; i<size; i++ )
				t_key.push_back(keys[i-2]);

			if (TraitDocumentation::traitDocumentation.size())
				TraitDocumentation::traitDocumentation.push_back(t_key);
			else
				TraitDocumentation::traitDocumentation = std::vector< std::vector<std::string> >(1, t_key);

		}

		std::vector< std::vector<std::string> > TraitDocumentation::getTraitDocumentation() 
		{
			size_t rows = traitDocumentation.size();
			size_t cols=0;
			std::map<std::string, unsigned int> index_map;
			for (unsigned int i=0; i<rows; ++i){
				cols = std::max<size_t>(cols, traitDocumentation[i].size());
				index_map[traitDocumentation[i][0]] = i;
			}
			std::vector< std::vector<std::string> > doc;
			for (std::map<std::string, unsigned int>::const_iterator it = index_map.begin(); it != index_map.end(); ++it){
				std::vector<std::string> doc_row(cols, "");
				for (unsigned int j=0; j!=traitDocumentation[it->second].size(); ++j) doc_row[j] = traitDocumentation[it->second][j];
				doc.push_back(doc_row);
			}		
			return doc;
		}


		BUILD_TRAIT_FUNCTIONS(DataType, DataTypeGroup, DataTypeString);
		BUILD_TRAIT_FUNCTIONS(DayType, DayTypeGroup, DayTypeString);
		BUILD_TRAIT_FUNCTIONS(FunctionType, FunctionTypeGroup, FunctionTypeString);
		BUILD_TRAIT_FUNCTIONS(NumericsType, NumericsTypeGroup, NumericsTypeString);
		BUILD_TRAIT_FUNCTIONS(QueryType, QueryTypeGroup, QueryTypeString);
		BUILD_TRAIT_FUNCTIONS(Rating, RatingGroup, RatingString);
		BUILD_TRAIT_FUNCTIONS(SecurityType, SecurityTypeGroup, SecurityTypeString);
		BUILD_TRAIT_FUNCTIONS(SlotType, SlotTypeGroup, SlotTypeString);

	}

}
