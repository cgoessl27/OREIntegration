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


#include "src/Interface/Functions.h"

#include "src/ORE.h"
#include "src/RunPython.h"
#include "src/Data/XML.h"
#include "src/Data/Data.h"
#include "src/Data/KeyID.h"
#include "src/Data/ResultData.h"
#include "src/Data/Specification.h"
#include "src/Query/Query.h"
#include "src/Traits/Traits.h"

#include <ql/userconfig.hpp>
#include <orea/app/oreapp.hpp>
#include <orea/app/initbuilders.hpp>
#include <qle/version.hpp>

#include <boost/chrono.hpp>

namespace MRA {

	// *********************************************************************************************** //

	DLLAPI std::string OREIntFunction(const DTA::TRAITS::FunctionType& functiontype, const DTA::Specification& spec)
	{
		std::string resultString = "Invalid function specification!";

		if (spec.exists("INCLUDE_SPEC")) {
			auto s = DTA::VValue<std::string>::get(spec.get("INCLUDE_SPEC"));
			auto spec_ = DTA::Data::get<DTA::Specification>(s);
			OI_CONDITION(spec_, "Error: Unknown specification " + s + "!");
			const_cast<DTA::Specification&>(spec).includeSpec(*spec_);
		}
		switch (functiontype) {
		case DTA::TRAITS::FT_INIT_ORE:
		{
			if (ANS::ORE::initialised)
				return "ORE already initialised!";

			ore::analytics::initBuilders();
			resultString = "ORE initialised!";

			ANS::ORE::initialised = true;
		}
		break;
		case DTA::TRAITS::FT_RUN_ORE:
		{
			std::string handle(DTA::VValue<std::string>::get(spec.get("HANDLE")));
			auto ore = QuantLib::ext::shared_ptr<ANS::ORE>(new ANS::ORE(ANS::ORE::build(spec)));
			// stored before the run: if the run fails, the log can still be queried (QRY_ORE item LOG)
			std::string hdl = DTA::Data::put(QuantLib::ext::static_pointer_cast<const ANS::ORE>(ore), handle);
			resultString = ore->run();

		}
		break;
		case DTA::TRAITS::FT_RUN_PYTHON:
		{
			std::string handle(DTA::VValue<std::string>::get(spec.get("HANDLE")));
			return ANS::RunPython::run(handle, spec);
		}
		break;
		case DTA::TRAITS::FT_SPECIFICATION:
		{
			std::string handle(DTA::VValue<std::string>::get(spec.get("HANDLE")));
			resultString = DTA::Data::put(QuantLib::ext::make_shared<const DTA::Specification>(spec), handle);
		}
		break;
		case DTA::TRAITS::FT_XML:
		{
			std::string handle(DTA::VValue<std::string>::get(spec.get("HANDLE")));
			return DTA::Data::put(QuantLib::ext::make_shared<const DTA::XML>(DTA::XML::build(spec)), handle);
		}
		case DTA::TRAITS::FT_TRAIT_DOCUMENTATION:
		{
			return DTA::ResultData::put("TRAIT_DOCUMENTATION", DTA::KeyID<std::string>("TRAIT_DOCUMENTATION", DTA::TRAITS::getKey(DTA::TRAITS::FT_TRAIT_DOCUMENTATION)), DTA::TRAITS::TraitDocumentation::getTraitDocumentation());
		}
		}

		return resultString;
	}

	// *********************************************************************************************** //

	DLLAPI DTA::Variant OREIntQuery(const DTA::TRAITS::QueryType& querytype, const std::string& queryitem, const DTA::Specification& spec)
	{
		return QRY::Query::build(querytype, queryitem, spec);
	}

	// *********************************************************************************************** //

	DLLAPI DTA::Variant OREIntResult(const std::string& object, const std::string& handle, const std::string& group, const std::string& item, const std::string& index) {
		DTA::Variant variant;
		DTA::KeyID<std::string> key(handle, group, item, index);

		switch (DTA::ResultData::getType(object, key))
		{
		case DTA::TRAITS::DT_DOUBLE:
		{
			variant = DTA::VValue<double>::make(DTA::ResultData::getDouble(object, key));
			return variant;
			break;
		}
		case DTA::TRAITS::DT_VECTOR:
		{
			variant = DTA::VVector<double>::make(*DTA::ResultData::getVector(object, key));
			return variant;
			break;
		}
		case DTA::TRAITS::DT_MATRIX:
		{
			std::vector<std::vector<double> > matrixDoubles = *DTA::ResultData::getMatrix(object, key);
			variant = DTA::VMatrix<double>::make(matrixDoubles);
			return variant;
			break;
		}
		case DTA::TRAITS::DT_STRING:
		{
			variant = DTA::VValue<std::string>::make(*DTA::ResultData::getString(object, key));
			return variant;
			break;
		}
		case DTA::TRAITS::DT_STRINGVECTOR:
		{
			variant = DTA::VVector<std::string>::make(*DTA::ResultData::getStringVector(object, key));
			return variant;
			break;
		}
		case DTA::TRAITS::DT_STRINGMATRIX:
		{
			std::vector<std::vector<std::string> > matrixStrings = *DTA::ResultData::getStringMatrix(object, key);
			variant = DTA::VMatrix<std::string>::make(matrixStrings);
			return variant;
			break;
		}
		default:
		{
			if (object.empty()) {
				variant = DTA::VValue<std::string>::make(std::string("Invalid result specification!"));
				//variant.type() = DTA::VariantType::Error;
			} else 
				DTA::ResultData::get(object, key, variant);
			
			return variant;
		}
		}
	}

	// *********************************************************************************************** //

}