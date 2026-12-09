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

#include "src/Interface/ExcelInterface.h"

#include "src/Interface/Functions.h"
#include "src/Data/ExcelLink/EasyXLL.h"
#include "src/Data/ResultData.h"
#include "src/Data/Specification.h"


// ***********************************************************************************************//

DLLAPI XLL::LPOPER WINAPI OI_Function(XLL::LPOPER xlFunction,
						 XLL::LPOPER xlKeys,		XLL::LPOPER xlValues,
						 XLL::LPOPER xlKeysSlot1,	XLL::LPOPER xlValuesSlot1,
						 XLL::LPOPER xlKeysSlot2,	XLL::LPOPER xlValuesSlot2,
						 XLL::LPOPER xlKeysSlot3,	XLL::LPOPER xlValuesSlot3,
						 XLL::LPOPER xlKeysSlot4,	XLL::LPOPER xlValuesSlot4,
						 XLL::LPOPER xlKeysSlot5,	XLL::LPOPER xlValuesSlot5,
						 XLL::LPOPER xlKeysSlot6,	XLL::LPOPER xlValuesSlot6,
						 XLL::LPOPER xlKeysSlot7,	XLL::LPOPER xlValuesSlot7,
						 XLL::LPOPER xlKeysSlot8,	XLL::LPOPER xlValuesSlot8)
{
	OI_TRY
	static XLL::OPER xlResult;
	XLL::OPERGet::makeEmpty(&xlResult);
	if (!XLL::OPERGet::isError(xlFunction)	 &&
		!XLL::OPERGet::isError(xlKeys)		 && !XLL::OPERGet::isError(xlValues) &&
		!XLL::OPERGet::isError(xlKeysSlot1)  && !XLL::OPERGet::isError(xlValuesSlot1) &&
		!XLL::OPERGet::isError(xlKeysSlot2)  && !XLL::OPERGet::isError(xlValuesSlot2) &&
		!XLL::OPERGet::isError(xlKeysSlot3)  && !XLL::OPERGet::isError(xlValuesSlot3) &&
		!XLL::OPERGet::isError(xlKeysSlot4)  && !XLL::OPERGet::isError(xlValuesSlot4) &&
		!XLL::OPERGet::isError(xlKeysSlot5)  && !XLL::OPERGet::isError(xlValuesSlot5) &&
		!XLL::OPERGet::isError(xlKeysSlot6)  && !XLL::OPERGet::isError(xlValuesSlot6) &&
		!XLL::OPERGet::isError(xlKeysSlot7)  && !XLL::OPERGet::isError(xlValuesSlot7) &&
		!XLL::OPERGet::isError(xlKeysSlot8)  && !XLL::OPERGet::isError(xlValuesSlot8)){

		std::string function = XLL::OPERValue<std::string>::get(xlFunction);
		DTA::Specification spec(xlKeys, xlValues, xlKeysSlot1, xlValuesSlot1, xlKeysSlot2, xlValuesSlot2, xlKeysSlot3, xlValuesSlot3, xlKeysSlot4, xlValuesSlot4, xlKeysSlot5, xlValuesSlot5, xlKeysSlot6, xlValuesSlot6, xlKeysSlot7, xlValuesSlot7, xlKeysSlot8, xlValuesSlot8);

		DTA::TRAITS::FunctionType functiontype = DTA::TRAITS::getValue_FunctionType(function);
		XLL::OPERValue<std::string>::make(&xlResult, MRA::OREIntFunction(functiontype, spec));

	}else{
		XLL::OPERValue<std::string>::make(&xlResult, std::string("Invalid function specification!"));
	}

	return &xlResult;
	}
	catch (const std::exception &e) {
		XLL::OPERValue<std::string>::make(&xlException, std::string(e.what()));
		return &xlException;
	}
	catch (...) {
		XLL::OPERValue<std::string>::make(&xlException, std::string("Unknown exception!"));
		return &xlException;
	}
	//OI_CATCHLOG

}

XLL::Registrar xll_oi_function(
	"OI_Function",										// "C" Function name
	"ORE",											// Function wizard category
	"string, \n"
	"strOrStrVec, numOrVec, \n"
	"strOrStrVec1, numOrVec1, strOrStrVec2, numOrVec2, \n"
	"strOrStrVec3, numOrVec3, strOrStrVec4, numOrVec4, \n"
	"strOrStrVec5, numOrVec5, strOrStrVec6, numOrVec6, \n"
	"strOrStrVec7, numOrVec7, strOrStrVec8, numOrVec8",	// Arguments help
	"",													// Full path to a .HLP or .CHM help file
	0,													// Entry point number in the help file
	"Generic ORE Excel Function Interface",			// Help line for this function
	false,												// Should this function be hidden from the Function Wizard
	19,													// Number of arguments
	"Function to perform",
	"Key or vector of keys",							// Help line for first argument
	"Value or vector of values",						// Help line for second argument
	"First key or vector of keys",						// Help line for third argument
	"First value or vector of values",					// Help line for fourth argument
	"Second key or vector of keys",						// Help line for fifth argument
	"Second value or vector of values",					// Help line for sixth argument
	"Third key or vector of keys",						// Help line for seventh argument
	"Third value or vector of values",					// Help line for eighth argument
	"Fourth key or vector of keys",						// Help line for nineth argument
	"Fourth value or vector of values",					// Help line for tenth argument
	"Fifth key or vector of keys",						// Help line for eleventh argument
	"Fifth value or vector of values",					// Help line for twelfth argument
	"Sixth key or vector of keys",						// Help line for thirteenth argument
	"Sixth value or vector of values",					// Help line for fourteenth argument
	"Seventh key or vector of keys",					// Help line for fifteenth argument
	"Seventh value or vector of values",				// Help line for sixteenth argument
	"Eighth key or vector of keys",						// Help line for seventeenth argument
	"Eighth value or vector of values"					// Help line for eightteenth argument
	);					

// ***********************************************************************************************//

DLLAPI XLL::LPOPER WINAPI OI_Link(XLL::LPOPER xlTarget, XLL::LPOPER xlLink)
{
	OI_TRY
	if (!XLL::OPERGet::isError(xlTarget) && !XLL::OPERGet::isError(xlLink)){
		if (XLL::OPERValue<std::string>::isValue(xlTarget)){
			return xlTarget;
		}
	}
	static XLL::OPER xlResult;
	XLL::OPERGet::makeEmpty(&xlResult);
	XLL::OPERValue<std::string>::make(&xlResult, std::string("Invalid target or link specification!"));
	return &xlResult;
	OI_CATCH
}

XLL::Registrar xll_oi_link(
	"OI_Link",											// "C" Function name
	"ORE",											// Function wizard category
	"string, cellOrRange",								// Arguments help
	"",													// Full path to a .HLP or .CHM help file
	0,													// Entry point number in the help file
	"ORE Excel Link Function",						// Help line for this function
	false,												// Should this function be hidden from the Function Wizard
	2,													// Number of arguments
	"String target",									// Help line for first argument
	"Linked cell or range");							// Help line for second argument

// ***********************************************************************************************//

DLLAPI XLL::LPOPER WINAPI OI_Result(XLL::LPOPER xlObject, XLL::LPOPER xlKey1, XLL::LPOPER xlKey2, XLL::LPOPER xlKey3, XLL::LPOPER xlKey4, XLL::LPOPER xlOptions)
{
	OI_TRY
	static XLL::OPER xlResult;
	XLL::OPERGet::makeEmpty(&xlResult);

	if ( XLL::OPERValue<std::string>::isValue(xlObject)	&&	!XLL::OPERGet::isError(xlObject)	&&
		!XLL::OPERGet::isError(xlKey1)					&&	!XLL::OPERGet::isError(xlKey2)		&&
		!XLL::OPERGet::isError(xlKey3)					&&	!XLL::OPERGet::isError(xlKey4)		&&
		!XLL::OPERGet::isError(xlOptions) ) {

		std::string object = XLL::OPERValue<std::string>::get(xlObject);
		DTA::KeyID<std::string> tkey(XLL::OPERValue<std::string>::get(xlKey1), XLL::OPERValue<std::string>::get(xlKey2), XLL::OPERValue<std::string>::get(xlKey3), XLL::OPERValue<std::string>::get(xlKey4));
		switch ( DTA::ResultData::getType(object, tkey) ){
			case DTA::TRAITS::DT_DOUBLE:
				XLL::OPERValue<double>::make(&xlResult, DTA::ResultData::getDouble(object, tkey));
				return &xlResult;
				break;
			case DTA::TRAITS::DT_VECTOR:
				XLL::OPERVector<double>::make(&xlResult, *DTA::ResultData::getVector(object, tkey));
				return &xlResult;
				break;
			case DTA::TRAITS::DT_MATRIX:
				XLL::OPERMatrix<double>::make(&xlResult, *DTA::ResultData::getMatrix(object, tkey));
				return &xlResult;
				break;
			case DTA::TRAITS::DT_STRING:
				XLL::OPERValue<std::string>::make(&xlResult, *DTA::ResultData::getString(object, tkey));
				return &xlResult;
				break;
			case DTA::TRAITS::DT_STRINGVECTOR:
				XLL::OPERVector<std::string>::make(&xlResult, *DTA::ResultData::getStringVector(object, tkey));
				return &xlResult;
				break;
			case DTA::TRAITS::DT_STRINGMATRIX:
				XLL::OPERMatrix<std::string>::make(&xlResult, *DTA::ResultData::getStringMatrix(object, tkey));
				return &xlResult;
				break;
			default:
				if (object.empty())	XLL::OPERValue<std::string>::make(&xlResult, std::string("Invalid result specification!"));
				else{
					DTA::Variant tva;
					DTA::ResultData::get(object, tkey, tva);
					DTA::VClass::setOPER(&xlResult, tva);
				}
				return &xlResult;
		}
	}

	XLL::OPERValue<std::string>::make(&xlResult, std::string("Invalid object or result specification!"));
	return &xlResult;
	OI_CATCH
}

XLL::Registrar xll_oi_result(
	"OI_Result",											// "C" Function name
	"ORE",											// Function wizard category
	"string, string, string, string, string, string",	// Arguments help
	"",													// Full path to a .HLP or .CHM help file
	0,													// Entry point number in the help file
	"ORE Excel Result Function",					// Help line for this function
	false,												// Should this function be hidden from the Function Wizard
	6,													// Number of arguments
	"String object",									// Help line for first argument
	"String result key first argument",					// Help line for second argument
	"String result key second argument",				// Help line for third argument
	"String result key third argument",					// Help line for fourth argument
	"String result key fourth argument",				// Help line for fifth argument
	"String option");									// Help line for sixth argument

// ***********************************************************************************************//

DLLAPI XLL::LPOPER WINAPI OI_Query(	XLL::LPOPER xlQuery,	XLL::LPOPER xlItem,
								XLL::LPOPER xlKeysSlot1,	XLL::LPOPER xlValuesSlot1,
								XLL::LPOPER xlKeysSlot2,	XLL::LPOPER xlValuesSlot2,
								XLL::LPOPER xlKeysSlot3,	XLL::LPOPER xlValuesSlot3,
								XLL::LPOPER xlKeysSlot4,	XLL::LPOPER xlValuesSlot4,
								XLL::LPOPER xlKeysSlot5,	XLL::LPOPER xlValuesSlot5)
{
	OI_TRY
	static XLL::OPER xlResult;
	XLL::OPERGet::makeEmpty(&xlResult);

	if (!XLL::OPERGet::isError(xlItem)   && !XLL::OPERGet::isError(xlQuery)   &&
		!XLL::OPERGet::isError(xlKeysSlot1)  && !XLL::OPERGet::isError(xlValuesSlot1) &&
		!XLL::OPERGet::isError(xlKeysSlot2)  && !XLL::OPERGet::isError(xlValuesSlot2) &&
		!XLL::OPERGet::isError(xlKeysSlot3)  && !XLL::OPERGet::isError(xlValuesSlot3) &&
		!XLL::OPERGet::isError(xlKeysSlot4)  && !XLL::OPERGet::isError(xlValuesSlot4) &&
		!XLL::OPERGet::isError(xlKeysSlot5)  && !XLL::OPERGet::isError(xlValuesSlot5) ){

		std::string query  = XLL::OPERValue<std::string>::get(xlQuery);
		std::string item   = XLL::OPERValue<std::string>::get(xlItem);
		DTA::Specification spec(xlKeysSlot1, xlValuesSlot1, xlKeysSlot2, xlValuesSlot2, xlKeysSlot3, xlValuesSlot3, xlKeysSlot4, xlValuesSlot4, xlKeysSlot5, xlValuesSlot5);

		DTA::Variant tva = MRA::OREIntQuery(DTA::TRAITS::getValue_QueryType(query), item, spec);
		DTA::VClass::setOPER(&xlResult, tva);

	}else{
		XLL::OPERValue<std::string>::make(&xlResult, std::string("Invalid query specification!"));
	}

	return &xlResult;
	OI_CATCH
}

XLL::Registrar xll_oi_query(
	"OI_Query",											// "C" Function name
	"ORE",											// Function wizard category
	"string, string, \n"
	"strOrStrVec1, numOrVec1, strOrStrVec2, numOrVec2, \n"
	"strOrStrVec3, numOrVec3, strOrStrVec4, numOrVec4, \n"
	"strOrStrVec5, numOrVec5",							// Arguments help
	"",													// Full path to a .HLP or .CHM help file
	0,													// Entry point number in the help file
	"Generic ORE Excel Query Interface",			// Help line for this function
	false,												// Should this function be hidden from the Function Wizard
	12,													// Number of arguments
	"Query to perform",
	"Item to be queried",									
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

// ***********************************************************************************************//

