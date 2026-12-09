/*----------------------------------------------------------------------------
	EasyXLL - An easy MsExcel/C++ interfacing library
	Copyright (C) 2002-2004 Eric NICOLAS, http://www.erik-n.net/
	----------------------------------------------------------------------------
	EasyXLL is free software; you can redistribute it and/or modify
	it under the terms of the GNU Lesser General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.

	EasyXLL is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU Lesser General Public License for more details.

	You should have received a copy of the GNU Lesser General Public License
	along with EasyXLL; if not, write to the Free Software
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
	----------------------------------------------------------------------------

   Modifications Copyright (c) 2026 Christoff Gössl

   As permitted by the "or (at your option) any later version" clause above, this
   modified version is distributed under version 3 of the GNU Lesser General Public
   License or (at your option) any later version, see LICENSE.md and COPYING.LESSER.

	----------------------------------------------------------------------------*/

#include <sstream>
#include <algorithm>
#include "src/Data/ExcelLink/OperUtils.h"

#undef min

namespace XLL {

	OPERGet::Error OPERGet::getError(const OPER* oper)
	{
		if (!oper){
			return Err;
		}
		if (oper->type != xltypeErr)
		return Err;

		switch(oper->val.err) {
			case xlerrNull:  return ErrNull;
			case xlerrDiv0:  return ErrDiv0;
			case xlerrValue: return ErrValue;
			case xlerrRef:   return ErrRef;
			case xlerrName:  return ErrName;
			case xlerrNum:   return ErrNum;
			case xlerrNA:    return ErrNA;
			default:
				// should not happen
				return Err;
		}
	}

	void OPERGet::makeError(OPER* oper, const OPERGet::Error error)
	{
		if (!oper){
			return;
		}
		oper->type = xltypeErr;
		switch(error) {
			case ErrNull:  oper->val.err = xlerrNull;  break;
			case ErrDiv0:  oper->val.err = xlerrDiv0;  break;
			case ErrValue: oper->val.err = xlerrValue; break;
			case ErrRef:   oper->val.err = xlerrRef;   break;
			case ErrName:  oper->val.err = xlerrName;  break;
			case ErrNum:   oper->val.err = xlerrNum;   break;
			case ErrNA:    oper->val.err = xlerrNA;    break;
			default:
				// should not happen
				;
		}
	}


	static inline void OPERfreeString_(XLOPER* oper)
	{
		::free(oper->val.str);
	}

	static inline void OPERfreeMulti_(XLOPER* oper)
	{
		size_t rows = oper->val.array.rows;
		size_t cols = oper->val.array.columns;

		// free elements if necessary
		for(size_t i=0; i<rows*cols; ++i)
		OPERFree(oper->val.array.lparray+i);

		// free the array
		::free(oper->val.array.lparray);
	}

	void OPERFree(XLOPER* oper)
	{
		if ((oper->xltype & xlbitDLLFree) == 0)
			return;

		switch(oper->xltype & (~xlbitDLLFree)) {
			case xltypeStr:   OPERfreeString_(oper); return;
			case xltypeMulti: OPERfreeMulti_(oper); return;
			default:
				assert(false);
		}
	}

	void OPERGet::makeString(OPER* oper, const std::string& value)
	{
		OPERGet::clear(oper);
		size_t size = std::min(static_cast<size_t>(CHAR_MAX),value.size());
		char *buffer = (char*)malloc(size+2);
		memset(buffer,'\0',size+1);
		buffer[0] = static_cast<char>(size);
		memcpy(buffer+1, value.c_str(), size);
		oper->type    = xltypeStr | xlbitDLLFree;
		oper->val.str = buffer;
	}
} // namespace XLL
