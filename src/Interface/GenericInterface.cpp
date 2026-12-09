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


#include "src/Interface/GenericInterface.h"
#include "src/Interface/Functions.h"

#include "src/Data/Variant.h"
#include "src/Data/Specification.h"
#include "src/Utilities/Exception.h"

#if defined(_WIN64) && defined(_XL)
#include "src/Data/ExcelLink/EasyXLL.h"
#include "src/Data/ExcelLink/ExcelLink.h"
#include "src/Data/ExcelLink/OperUtils.h"
#endif


// *********************************************************************************************** //

namespace MRA 
{
	DLLAPI std::string OREIntGeneric(const std::string& function, const DTA::Specification& spec)
	{

		// Add your analyses here
		if (function == "TEST") {

			return std::string("Run your generic interface code here for function " + function + ".");;

		}else 
			return std::string("No analytics associated with function " + function + "!");

	}
}

// *********************************************************************************************** //

#if defined(_WIN64) && defined(_XL)
DLLAPI VARIANT __stdcall OI_Generic_VBA(VARIANT FAR* vFunction, VARIANT FAR* vKeyValueGroupTriplets)
{
	VARIANT vException, vResult;
	try{

		std::string function = XLL::VValue<std::string>::get(*vFunction);

		DTA::Variant tva = DTA::VClass::getVARIANT(*vKeyValueGroupTriplets);
		DTA::Specification spec(tva);

		XLL::VClass::setElement(vResult, XLL::VValue<std::string>::make(MRA::OREIntGeneric(function, spec)), 0, 0);

		return vResult;

	}catch (std::exception &e) { 
		vException = XLL::VValue<std::string>::make(std::string(e.what())); 
		return vException; 
	}catch (...) { 
		vException = XLL::VValue<std::string>::make(std::string("Unknown exception!")); 
		return vException; 
	}
}

// ***********************************************************************************************//

DLLAPI XLL::LPOPER WINAPI OI_Generic(	XLL::LPOPER xlFunction,
								XLL::LPOPER xlKeys1,	XLL::LPOPER xlValues1,
								XLL::LPOPER xlKeys2,	XLL::LPOPER xlValues2,
								XLL::LPOPER xlKeys3,	XLL::LPOPER xlValues3,
								XLL::LPOPER xlKeys4,	XLL::LPOPER xlValues4,
								XLL::LPOPER xlKeys5,	XLL::LPOPER xlValues5)
{
	OI_TRY
	static XLL::OPER xlResult;
	XLL::OPERGet::makeEmpty(&xlResult);

	if (!XLL::OPERGet::isError(xlFunction)	&&
		!XLL::OPERGet::isError(xlKeys1)  && !XLL::OPERGet::isError(xlValues1) &&
		!XLL::OPERGet::isError(xlKeys2)  && !XLL::OPERGet::isError(xlValues2) &&
		!XLL::OPERGet::isError(xlKeys3)  && !XLL::OPERGet::isError(xlValues3) &&
		!XLL::OPERGet::isError(xlKeys4)  && !XLL::OPERGet::isError(xlValues4) &&
		!XLL::OPERGet::isError(xlKeys5)  && !XLL::OPERGet::isError(xlValues5) ){

		std::string function = XLL::OPERValue<std::string>::get(xlFunction);
		DTA::Specification spec(xlKeys1, xlValues1, xlKeys2, xlValues2, xlKeys3, xlValues3, xlKeys4, xlValues4, xlKeys5, xlValues5);

		XLL::OPERValue<std::string>::make(&xlResult, MRA::OREIntGeneric(function, spec));

	}

	return &xlResult;
	OI_CATCH
}

XLL::Registrar xll_oi_generic(
	"OI_Generic",										// "C" Function name
	"ORE",											// Function wizard category
	"string, \n"
	"strOrStrVec1, numOrVec1, strOrStrVec2, numOrVec2, \n"
	"strOrStrVec3, numOrVec3, strOrStrVec4, numOrVec4, \n"
	"strOrStrVec5, numOrVec5",							// Arguments help
	"",													// Full path to a .HLP or .CHM help file
	0,													// Entry point number in the help file
	"Generic ORE Excel Function Interface",			// Help line for this function
	false,												// Should this function be hidden from the Function Wizard
	11,													// Number of arguments
	"Function to perform",
	"First key or vector of keys",						// Help line for first argument
	"First value or vector of values",					// Help line for second argument
	"Second key or vector of keys",						// Help line for third argument
	"Second value or vector of values",					// Help line for fourth argument
	"Third key or vector of keys",						// Help line for fifth argument
	"Third value or vector of values",					// Help line for sixth argument
	"Fourth key or vector of keys",						// Help line for seventh argument
	"Fourth value or vector of values",					// Help line for eighth argument
	"Fifth key or vector of keys",						// Help line for nineth argument
	"Fifth value or vector of values");					// Help line for tenth argument

#endif

// ***********************************************************************************************//

