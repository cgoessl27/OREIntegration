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

/*----------------------------------------------------------------------------
	_oper type 
----------------------------------------------------------------------------*/

#ifndef __OPERTYPE_
#define __OPERTYPE_

#include <windows.h>
#pragma warning(disable:4786)

#include "src/Data/ExcelLink/xlcall.h"


namespace XLL {

	// ***********************************************************************************************//
	
	typedef struct _oper {
	  union{
		double num;
		LPSTR  str;
		unsigned short int boolean;
		unsigned short int err;
		struct{
		  struct _oper *lparray;
		  unsigned short int rows;
		  unsigned short int columns;
		} array;
	  } val;
	  unsigned short int type;
	} OPER, FAR *LPOPER;


	// ***********************************************************************************************//

} // namespace XLL

#endif // __OPERTYPE_
