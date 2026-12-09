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


#ifndef OI_EXCEPTION
#define OI_EXCEPTION

#include <exception>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>

#include "src/Utilities/Utilities.h"


class Exception : public std::exception
{
private:
	const std::string m_exception;

public:
	Exception(const std::string& exception);
	virtual ~Exception() throw();
	virtual const char* what() const throw() { return m_exception.c_str(); }
};

#define OI_TRY \
	static XLL::OPER xlException; \
	XLL::OPERGet::makeEmpty(&xlException); \
	try{ 

#define OI_THROW( __MSG__ ) {\
	throw Exception( /*std::string(__FUNCTION__) + " " +*/ std::string(__MSG__)); \
}

#define OI_CATCH } \
	catch (const std::exception& e) { \
		std::string mess(e.what()); \
		if (mess.size() > 255){ \
			XLL::OPERVector<std::string>::make(&xlException, UTL::chopString(mess, 255U)); \
		}\
		else{ \
		XLL::OPERValue<std::string>::make(&xlException, std::string(e.what())); \
		}\
		return &xlException; \
	} \
	catch (...) { \
		XLL::OPERValue<std::string>::make(&xlException, std::string("Unknown exception!")); \
		return &xlException; \
	}

#define OI_MISSING( OBJ, HDL, TAG ) {\
	std::string sThrow; \
	sThrow = std::string(__FUNCTION__) + ": there is no object of type '" + typeid(OBJ).name() + "' with handle '" + HDL + (TAG.empty() ? "" : "' and tag " + TAG ) + "'!"; \
	throw Exception(sThrow); \
}
	
#define OI_CONDITION( __CONDITION__ , __MSG__) \
	if (!( __CONDITION__ )) throw Exception( std::string(__FUNCTION__) + " " + std::string(__MSG__) + std::string(" - Condition ") + std::string(#__CONDITION__) ); 
	
#define OI_POINTER_CHECK( PTR ) \
	if (!(PTR)) throw Exception( std::string(__FUNCTION__) + " empty pointer of inner type " + typeid(PTR).name() + "!");


#endif // OI_EXCEPTION