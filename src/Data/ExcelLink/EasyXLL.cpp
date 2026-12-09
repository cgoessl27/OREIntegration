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


#include "src/Data/ExcelLink/EasyXLL.h"
#include <stdexcept>

extern "C"
{
	//! Main API function to Excel.
	static int(__cdecl *gccExcel4)(int xlfn, LPXLOPER operRes, int count, ...);
	//! Main API function to Excel, passing the argument as an array.
	static int(__stdcall *gccExcel4v)(int xlfn, LPXLOPER operRes, int count, const LPXLOPER far opers[]);
}

namespace XLL {

	// ***********************************************************************************************//
	// REGISTRAR *************************************************************************************//
	// --- Excel4 memory management routines

#define MEMORYSIZE 10000
	char   tempMemoryBlock_[MEMORYSIZE];   // Memory for temporary XLOPERs to Excel4
	size_t tempMemoryBlockOffset_;         // Offset of next memory block to allocate

	void* getTempMemory(size_t size)
	{
		assert(tempMemoryBlockOffset_ + size <= MEMORYSIZE);

		void *result = tempMemoryBlock_ + tempMemoryBlockOffset_;
		tempMemoryBlockOffset_ += size;

		// prevent odd pointers
		if (tempMemoryBlockOffset_ & 1) tempMemoryBlockOffset_++;

		return result;
	}

	void freeTempMemory()
	{
		tempMemoryBlockOffset_ = 0;
	}

	LPXLOPER allocXLOPER()
	{
		return (LPXLOPER)getTempMemory(sizeof(XLOPER));
	}

	LPXLOPER allocXLOPERString(const char *name, const char *nameExt)
	{
		LPXLOPER oper = allocXLOPER();
		size_t size1 = strlen(name);
		size_t size2 = strlen(nameExt);
		char *buffer = (char*)getTempMemory(size1+size2+1);
		buffer[0] = (BYTE)(size1+size2);
		memcpy(buffer+1,       name,    size1);
		memcpy(buffer+1+size1, nameExt, size2);

		oper->xltype  = xltypeStr;
		oper->val.str = buffer;

		return oper;
	}

	LPXLOPER allocXLOPERMissing()
	{
		LPXLOPER oper = allocXLOPER();
		oper->xltype = xltypeMissing;
		return oper;
	}

	LPXLOPER allocXLOPERInt(int value)
	{
		LPXLOPER oper = allocXLOPER();
		oper->xltype = xltypeInt;
		oper->val.w = value;
		return oper;
	}

	// ---

	Registrar::Registrar(
		const char *function,  const char *category,
    const char *argsHelp,  const char *helpFile, int helpTopic,
    const char *longHelp,  bool hidden, int nArgs, ...)
	{
		function_ = function;
		category_ = category;
		argsHelp_ = argsHelp;
		helpFile_ = helpFile;
		helpTopic_ = helpTopic;
		longHelp_ = longHelp;
		hidden_ = hidden;
		nArgs_ = nArgs;
		
		va_list args;
		va_start(args, nArgs);
		for(int i=0; i<nArgs_; ++i)
		{
			const char *argumentHelp = va_arg(args, const char*);
			detailedArgsHelp_.push_back(argumentHelp);
		}
	  va_end(args);

		//

		Controller::instance()->registrars_.push_back(this);
	}

	Registrar::~Registrar()
	{
	}

	void Registrar::do_register_()
	{

		HINSTANCE handle = LoadLibrary("XLCALL32.DLL");
		if (handle == 0)
			throw std::runtime_error("Could not load library XLCALL32.DLL");
		gccExcel4 = (int(__cdecl *)(int, struct xloper *, int, ...))GetProcAddress(handle, "Excel4");
		if (gccExcel4 == 0)
			throw std::runtime_error("Could not get address of Excel4 callback");
		gccExcel4v = (int(__stdcall *)(int, LPXLOPER, int, const LPXLOPER[]))GetProcAddress(handle, "Excel4v");
		if (gccExcel4v == 0)
			throw std::runtime_error("Could not get address of Excel4v callback");


		XLOPER   xModule;
		LPXLOPER pxArguments[30];
		//
		char helpTopicStr[10];
		sprintf_s(helpTopicStr, "!%d", helpTopic_);
		//
		char arguments[35];
		memset(arguments, 'P', nArgs_+1);
		arguments[nArgs_+1]=0;
		//
		char functionName[255];
		strcpy_s(functionName, function_);
		functionName[0]=toupper(functionName[0]);
		//
		gccExcel4(xlGetName, &xModule, 0);									// Module
		pxArguments[0]   = &xModule;
		pxArguments[1]   = allocXLOPERString (function_,      "");		// Procedure
		pxArguments[2]   = allocXLOPERString (arguments,      "");		// TypeText
		pxArguments[3]   = allocXLOPERString (functionName,   "");		// FunctionText
		pxArguments[4]   = allocXLOPERString (argsHelp_,      "");		// ArgumentText
		if (hidden_)
			pxArguments[5] = allocXLOPERInt(0);							// MacroType 0 (none) : hidden func
		else
			pxArguments[5] = allocXLOPERInt(1);                         // MacroType 1 (function)
		pxArguments[6]   = allocXLOPERString (category_,      "");		// Category
		pxArguments[7]   = allocXLOPERMissing();						// ShortcutText
		pxArguments[8]   = allocXLOPERString (helpFile_,      helpTopicStr);    // HelpEntry
		pxArguments[9]   = allocXLOPERString (longHelp_,      "");		// LongHelp
		//
		for(int i=0; i<nArgs_; ++i)
		{
			const char *argumentHelp = detailedArgsHelp_[i];
			//log("help for argument %d is %s\n", i, argumentHelp);
			//
			if (i==nArgs_-1)
				pxArguments[10+i] = allocXLOPERString(argumentHelp, ". ");
			else
				pxArguments[10+i] = allocXLOPERString(argumentHelp, "");
		}

		gccExcel4v(xlfRegister, 0, 10+nArgs_, pxArguments);

		gccExcel4(xlFree, 0, 1, &xModule);
		freeTempMemory();
	}

	void Registrar::do_unregister_()
	{
		XLOPER xModule;
		gccExcel4(xlGetName, &xModule, 0);

		gccExcel4(xlfRegister, 0, 6,
						&xModule,
						allocXLOPERString("xlAutoRemove", ""),
						allocXLOPERString("J", ""),
						allocXLOPERString(function_, ""),
						allocXLOPERMissing(),
						allocXLOPERInt(0));

		gccExcel4(xlFree, 0, 1, &xModule);
		freeTempMemory();
	}


	// ***********************************************************************************************//
	// CONTROLLER ************************************************************************************//
	// defined in Registrar.cpp
	extern size_t tempMemoryBlockOffset_;

	// defined in Controller.h
	Controller* Controller::instance_ = 0;
	static HWND excelWindow_;

	// --- Obtain MsExcel main window handle
	//     technique according to Microsoft Excel SDK documentation

	typedef struct _EnumStruct {
		HWND        hwnd;
		unsigned short    wLoword;
	} EnumStruct;

	#define CLASS_NAME_BUFFER    50

	BOOL CALLBACK _ExlEnumProc(HWND hwnd, EnumStruct * pEnum)
	{
		// if low-order word is the one for Excel, there is a chance
		// it is the right one !
		if ((intptr_t)(hwnd) == (unsigned int)(pEnum->wLoword))
		{
			// then check class name of the window, which must be "XLMAIN"
			char szClass[CLASS_NAME_BUFFER+1];
			GetClassName(hwnd, szClass, CLASS_NAME_BUFFER);
			if(!lstrcmpi(szClass, "XLMAIN"))
			{
				pEnum->hwnd = hwnd;
				return FALSE;
			}
		}
		// no match continue the enumeration
		return TRUE;
	}

	HWND Controller::excelWindow()
	{
		if (excelWindow_==NULL)
		{
			XLOPER x;
			// Get the loword of the hwnd
			if(gccExcel4(xlGetHwnd, &x, 0) == xlretSuccess)
			{
				// Set up the structure
				EnumStruct enm;
				enm.hwnd    = NULL;
				enm.wLoword = x.val.w;

				// Start the enumeration
				EnumWindows((WNDENUMPROC)_ExlEnumProc, (LPARAM)&enm);

				// Check results
				excelWindow_ = enm.hwnd;
			}
		}
		return excelWindow_;
	}

	// --- Check if we are called by functions wizard

	BOOL CALLBACK _WizEnumProc(HWND hwnd, LPARAM lpIsFuncWiz)
	{
		bool *isFuncWiz=(bool*)lpIsFuncWiz;
		// Function wizard window have the class "bosa_sdm_xl"
		char className[50];
		GetClassName(hwnd,(LPSTR)className,50);
		_strlwr_s(className,50);
		if (!strncmp(className,"bosa_sdm_xl",11))
		{
			// Function wizard must be a son of our Excel
			if (GetParent(hwnd) == excelWindow_)
			{
				*isFuncWiz=true;
				// Found. Stop the enumeration.
				return FALSE;
			}
		}
		// Not found. Continue the enumeration.
		return TRUE;
	}

	bool Controller::isCalledByFunctionWizard()
	{
		// Get handle to EXCEL main window
		excelWindow();

		// Check function wizard
		if (excelWindow_ != NULL)
		{
			bool isFuncWiz=false;
			EnumWindows((WNDENUMPROC)_WizEnumProc,(LPARAM)&isFuncWiz);
			if (isFuncWiz) return true;
		}
		return false;
	}

	// ---
	Controller::Controller()
	{
		excelWindow_ = NULL;
	}

	Controller::~Controller()
	{
	}

	void Controller::done_()
	{
		delete instance_;
	}

	Controller* Controller::instance()
	{
		if (instance_ == 0)
		{
			instance_ = new Controller();
			tempMemoryBlockOffset_ = 0;
		}
		return instance_;
	}

	void Controller::do_register_()
	{
		for(Registrars::iterator i = registrars_.begin(); i < registrars_.end(); ++i)
		{
			(*i)->do_register_();
		}
	}

	void Controller::do_unregister_()
	{
		for(Registrars::iterator i = registrars_.begin(); i < registrars_.end(); ++i)
		{
			(*i)->do_unregister_();
		}
	}

} // namespace XLL


	// CALLBACK **************************************************************************************//
	// ***********************************************************************************************//
	extern "C" __declspec(dllexport) int WINAPI xlAutoOpen()
	{
		XLL::Controller::instance()->do_register_();
	  return 1;
	}

	extern "C" __declspec(dllexport) int WINAPI xlAutoClose()
	{
	  return 1;
	}

	extern "C" __declspec(dllexport) int WINAPI xlAutoRemove()
	{
		XLL::Controller::instance()->do_unregister_();
		XLL::Controller::done_();
	  return 1;
	}

	extern "C" __declspec(dllexport) void WINAPI xlAutoFree(LPXLOPER oper)
	{
	  XLL::OPERFree(oper);
	}










