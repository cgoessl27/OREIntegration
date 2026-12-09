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


#ifndef _EASYXLL_
#define _EASYXLL_

#include <assert.h>
#include <vector>
#pragma warning(disable:4786)

#include <src/Data/ExcelLink/OperUtils.h>


namespace XLL {

	// ***********************************************************************************************//
	//! Function wizard registration helper
	/*! This helper allows easy registration of functions within the Excel
	**  Function Wizard. Just instanciate a static instance of the Registrar
	**  for each exported function.
	*/
	class Registrar {
	public:
		//! Register a function with the Function Wizard
		/*! \param function      The "C" function name
		**  \param category      The Function Wizard category
		**  \param argsHelp      The list of parameters, coma separated
		**  \param helpFile      The full path to a HLP or CHM help file
		**  \param helpTopic     A numeric index within the HLP or CHM file
		**  \param longHelp      The full description of the function
		**  \param hidden        If 'true', the function is registered, but hidden
		**  \param nargs         Number of arguments 
		**  \param ...           One help string per argument
		*/
		Registrar(
				const char *function,  const char *category,
				const char *argsHelp,  const char *helpFile, int helpTopic,
				const char *longHelp,  bool hidden, int nargs, ...);
		~Registrar();

	private:
		void do_register_();
		void do_unregister_();
		friend class Controller;

		const char *function_;
		const char *category_;
		const char *argsHelp_;
		const char *helpFile_;
		int helpTopic_;
		const char *longHelp_;
		bool hidden_;
		int nArgs_;
		std::vector<const char*> detailedArgsHelp_;
	};


	// ***********************************************************************************************//
	//! Main Controller class
	/*! This class implements the controller code for EasyXLL features.
	**  It is mostly used internally within the library, but clients can
	**  also benefit from its public methods.
	*/
	class Controller {
	public:
		static Controller* instance();

		//! Retrieve the handle to the MsExcel Window
		HWND excelWindow();

		//! Guess whether we have been called from the Excel's Function Wizard
		/*! If a function's implementation triggers lengthy calculations,
		**  it may be necessary not to launch those when the user is navigating
		**  in the Function Wizard. This method can be used to check this 
		**  condition and shortcut the computation and return (for intance), an
		**  error.
		*/
		bool isCalledByFunctionWizard();

	private:
		// Singleton-like access
		Controller();
		~Controller();
		static Controller* instance_;

		// repository of registrars (accessed from Registrar class)
		typedef std::vector<Registrar*> Registrars;
		Registrars registrars_;
		friend class Registrar;

	public:
		// initialization / registration (accessed from Excel callbacks only)
		static void init_();
		static void done_();
		void do_register_();
		void do_unregister_();
	};


	// ***********************************************************************************************//





} // namespace XLL

#endif // _EASYXLL_
