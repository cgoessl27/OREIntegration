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

#include "src/Interface/RInterface.h"

#include "src/Data/R/SEXPUtils.h"
#include "src/Data/Specification.h"
#include "src/Interface/Functions.h"
#include "src/Interface/GenericInterface.h"

#include <string>
#include <iostream>
#include <fstream>

extern "C" __declspec(dllexport) SEXP OI_Function_R(SEXP rFunction, SEXP rKeyValueGroupList) { 
	
	try {
		auto sbfunction = DTA::TRAITS::getValue_FunctionType(SBR::SValue<std::string>::get(rFunction));
		DTA::Specification spec = SBR::SClass::Specification(rKeyValueGroupList);
		return SBR::SValue<std::string>::make(MRA::OREIntFunction(sbfunction, spec));
	}
	catch (std::exception &e) {
		return Rf_mkString(e.what());
	}
	catch (...) {
		return Rf_mkString(std::string("Unknown exception in OREIntFunction!").c_str());
	}

}

extern "C" __declspec(dllexport) SEXP OI_Query_R(SEXP rQuery, SEXP rItem, SEXP rKeyValueGroupList) { 

	try {
		SEXP sexp;
		auto sbquery = DTA::TRAITS::getValue_QueryType(SBR::SValue<std::string>::get(rQuery));
		auto sbitem = SBR::SValue<std::string>::get(rItem);
		DTA::Specification spec = SBR::SClass::Specification(rKeyValueGroupList);
		SBR::SClass::setSEXP(sexp, MRA::OREIntQuery(sbquery, sbitem, spec));
		return sexp;
	}
	catch (std::exception &e) {
		return Rf_mkString(e.what());
	}
	catch (...) {
		return Rf_mkString(std::string("Unknown exception in OREQuery!").c_str());
	}

}

extern "C" __declspec(dllexport) SEXP OI_Result_R(SEXP rHandle, SEXP rKey1, SEXP rKey2, SEXP rKey3, SEXP rKey4)  { 
	return Rf_mkString((std::string("Call to OI_Result_R!")).c_str()); 
}

extern "C" __declspec(dllexport) SEXP OI_Generic_R(SEXP rFunction, SEXP rKeyValueGroupList) { 
	
	try {
		auto sbgeneric = SBR::SValue<std::string>::get(rFunction);
		DTA::Specification spec = SBR::SClass::Specification(rKeyValueGroupList);
		return SBR::SValue<std::string>::make(MRA::OREIntGeneric(sbgeneric, spec));
	}
	catch (std::exception &e) {
		return Rf_mkString(e.what());
	}
	catch (...) {
		return Rf_mkString(std::string("Unknown exception in OREGeneric!").c_str());
	}
	
}

