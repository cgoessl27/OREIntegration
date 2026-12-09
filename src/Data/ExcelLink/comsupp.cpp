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

#include <windows.h>

namespace _com_util {
	
	//------------------------//
	// Convert char * to BSTR //
	//------------------------//
	BSTR ConvertStringToBSTR(const char* pSrc)
	{
		if(!pSrc) return NULL;

		DWORD cwch;

		BSTR wsOut(NULL);

		if(cwch = ::MultiByteToWideChar(CP_ACP, 0, pSrc, 
			 -1, NULL, 0))//get size minus NULL terminator
		{
					cwch--;
				wsOut = ::SysAllocStringLen(NULL, cwch);

			if(wsOut)
			{
				if(!::MultiByteToWideChar(CP_ACP, 
						 0, pSrc, -1, wsOut, cwch))
				{
					if(ERROR_INSUFFICIENT_BUFFER == ::GetLastError())
						return wsOut;
					::SysFreeString(wsOut);//must clean up
					wsOut = NULL;
				}
			}

		};

		return wsOut;
	};

	//------------------------//
	// Convert BSTR to char * //
	//------------------------//
	char* ConvertBSTRToString(BSTR pSrc)
	{
		if(!pSrc) return NULL;

		//convert even embeded NULL
		DWORD cb,cwch = ::SysStringLen(pSrc);

		char *szOut = NULL;

		if(cb = ::WideCharToMultiByte(CP_ACP, 0, 
				   pSrc, cwch + 1, NULL, 0, 0, 0))
		{
			szOut = new char[cb];
			if(szOut)
			{
				szOut[cb - 1]  = '\0';

				if(!::WideCharToMultiByte(CP_ACP, 0, 
					pSrc, cwch + 1, szOut, cb, 0, 0))
				{
					delete []szOut;//clean up if failed;
					szOut = NULL;
				}
			}
		}

		return szOut;
	};
	
}