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


#include "src/Query/QueryNumerics.h"

#include "src/Data/Data.h"
#include "src/Data/Specification.h"

#include <ql/pricingengines/blackformula.hpp>

namespace QRY {

	QueryNumerics::QueryNumerics(const std::string& item) : Query(DTA::TRAITS::QRY_NUMERICS, item) { };

	template <class T, class U>
	inline void joint_sort(std::vector<T>& v1, std::vector<U>& v2) {
		if (v1.size() != v2.size()){
			OI_THROW("size mismatch!");
		}
		//sort elements via map
		std::map<T, U> tmpMap;
		for(size_t i=0; i<v1.size(); ++i){
			tmpMap.insert(std::make_pair(v1[i], v2[i]));
		}
		for(auto mIt=tmpMap.begin(); mIt!=tmpMap.end(); ++mIt){
			auto ind = std::distance(tmpMap.begin(), mIt);
			v1[ind] = mIt->first;
			v2[ind] = mIt->second;
		}
	}

	DTA::Variant QueryNumerics::query(const DTA::Specification& spec) const
	{
		DTA::Variant result = DTA::VValue<std::string>::make("Invalid NUMERICS query specification!");
		if (m_item == "BLACK76")
		{
			double strike = DTA::VValue<double>::get(spec.get("STRIKE"));
			double rate   = DTA::VValue<double>::get(spec.get("FWD_RATE"));
				
			std::string capfloortype = DTA::VValue<std::string>::get(spec.get("TYPE"));

			QuantLib::Option::Type optionType = QuantLib::Option::Call;
			if (capfloortype == "FLOOR") 
				optionType = QuantLib::Option::Put;
			else if (capfloortype != "CAP") 
				OI_THROW("Invalid Black formula option type!");

			if (spec.exists("VOLA") && spec.exists("T")) {
				double vola = DTA::VValue<double>::get(spec.get("VOLA"));
				double time = DTA::VValue<double>::get(spec.get("T"));
				OI_CONDITION(time>0, "No negative times allowed in Black formula!");
				OI_CONDITION(vola>0, "No negative vola allowed in Black formula!");
				result = DTA::VValue<double>::make(QuantLib::blackFormula(optionType, strike, rate, vola*sqrt(time)));
			} else if (spec.exists("STD_DEV")) {
				double stddev = DTA::VValue<double>::get(spec.get("STD_DEV"));
				OI_CONDITION(stddev>0, "No negative standard deviation allowed in Black formula!");
				result = DTA::VValue<double>::make(QuantLib::blackFormula(optionType, strike, rate, stddev));
			} else OI_THROW("Invalid Black formula specification!");
				
		}
		else {
				OI_THROW("Invalid numerics query item!");
		}
		return result;
	}
	
}
