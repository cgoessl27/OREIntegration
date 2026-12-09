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


#include "src/Interface/VBAInterface.h"

#include "src/Interface/Functions.h"
#include "src/Utilities/Exception.h"
#include "src/Data/ResultData.h"
#include "src/Data/Specification.h"
#include "src/Traits/Traits.h"

// *********************************************************************************************** //

extern VARIANT __stdcall OI_Function_VBA(VARIANT FAR* vFunction, VARIANT FAR* vKeyValueGroupTriplets)
{
	VARIANT vException, vResult;
	try{

 		std::string function = XLL::VValue<std::string>::get(*vFunction);

		DTA::Variant tva = DTA::VClass::getVARIANT(*vKeyValueGroupTriplets);
		DTA::Specification spec(tva);

		DTA::TRAITS::FunctionType functiontype = DTA::TRAITS::getValue_FunctionType(function);
		vResult = XLL::VValue<std::string>::make(MRA::OREIntFunction(functiontype, spec));

		return vResult;

	}catch (std::exception &e) { 
		vException = XLL::VValue<std::string>::make(std::string(e.what())); 
		return vException; 
	}catch (...) { 
		vException = XLL::VValue<std::string>::make(std::string("Unknown exception!")); 
		return vException; 
	}
}


// *********************************************************************************************** //

extern VARIANT __stdcall OI_Result_VBA(VARIANT FAR* vObject, VARIANT FAR* vKey1, VARIANT FAR* vKey2, VARIANT FAR* vKey3, VARIANT FAR* vKey4)
{
	VARIANT vException, vResult;
	try{

		std::string object = XLL::VValue<std::string>::get(*vObject);
		DTA::KeyID<std::string> tkey(XLL::VValue<std::string>::get(*vKey1), XLL::VValue<std::string>::get(*vKey2), XLL::VValue<std::string>::get(*vKey3), XLL::VValue<std::string>::get(*vKey4));
		switch ( DTA::ResultData::getType(object, tkey) ){
			case DTA::TRAITS::DT_DOUBLE:
				vResult = XLL::VValue<double>::make(DTA::ResultData::getDouble(object, tkey));
				return vResult;
				break;
			case DTA::TRAITS::DT_VECTOR:
				vResult = XLL::VVector<double>::make(*DTA::ResultData::getVector(object, tkey));
				return vResult;
				break;
			case DTA::TRAITS::DT_MATRIX:
				vResult = XLL::VMatrix<double>::make(*DTA::ResultData::getMatrix(object, tkey));
				return vResult;
				break;
			case DTA::TRAITS::DT_STRING:
				vResult = XLL::VValue<std::string>::make(*DTA::ResultData::getString(object, tkey));
				return vResult;
				break;
			case DTA::TRAITS::DT_STRINGVECTOR:
				vResult = XLL::VVector<std::string>::make(*DTA::ResultData::getStringVector(object, tkey));
				return vResult;
				break;
			case DTA::TRAITS::DT_STRINGMATRIX:
				vResult = XLL::VMatrix<std::string>::make(*DTA::ResultData::getStringMatrix(object, tkey));
				return vResult;
				break;
			default:
				if (object.empty())	vResult = XLL::VValue<std::string>::make(std::string("Invalid result specification!"));
				else {
					DTA::Variant tva;
					DTA::ResultData::get(object, tkey, tva);
					DTA::VClass::setVARIANT(vResult, tva);
				}
				return vResult;
				break;
		}
		return vResult;

	}catch (std::exception &e) { 
		vException =XLL:: VValue<std::string>::make(std::string(e.what())); 
		return vException; 
	}catch (...) { 
		vException = XLL::VValue<std::string>::make(std::string("Unknown exception!")); 
		return vException; 
	}
}


// *********************************************************************************************** //

extern VARIANT __stdcall OI_Query_VBA(VARIANT FAR* vQuery, VARIANT FAR* vItem, VARIANT FAR* vKeyValueGroupTriplets)
{
	VARIANT vException, vResult;
	try{

		std::string query   = XLL::VValue<std::string>::get(*vQuery);
		std::string item    = XLL::VValue<std::string>::get(*vItem);
		
		DTA::Variant tva = DTA::VClass::getVARIANT(*vKeyValueGroupTriplets);
		DTA::Specification spec(tva);

		tva = MRA::OREIntQuery(DTA::TRAITS::getValue_QueryType(query), item, spec);
		DTA::VClass::setVARIANT(vResult, tva);

		return vResult;

	}catch (std::exception &e) { 
		vException = XLL::VValue<std::string>::make(std::string(e.what())); 
		return vException; 
	}catch (...) { 
		vException = XLL::VValue<std::string>::make(std::string("Unknown exception!")); 
		return vException; 
	}
}

// *********************************************************************************************** //


