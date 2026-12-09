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


#include <cmath>
#include <string>
#include <iostream>

#include "src/Utilities/Arguments.h"
#include "src/Utilities/Exception.h"
#include "src/Traits/Traits.h"

#include "src/Data/Specification.h"
#include "src/Interface/Functions.h"
#include "src/Interface/GenericInterface.h"

#include <ql/userconfig.hpp>
#include <orea/app/oreapp.hpp>
#include <orea/app/initbuilders.hpp>
#include <qle/version.hpp>

#if defined(_WIN64) && defined(_XL)
#include "src/Data/ExcelLink/ExcelLink.h"
#include "src/Interface/VBAInterface.h"
#endif


int main(int argc, char* argv[])
{
	UTL::Arguments args(argc, argv);
	args.printContents();

	try {

		// Add your test code here
		if (true) {


			ore::analytics::initBuilders();
			std::string inputFile = args.get("ORE_XML");
			auto params = QuantLib::ext::make_shared<ore::analytics::Parameters>();
			params->fromFile(inputFile);
			ore::analytics::OREApp ore(params, true);
			ore.run();

			/*
			// Excel Link
			XLL::ExcelLink el = XLL::ExcelLink("C:/Library/OREIntegration/ExcelLink_Test.xls", "CRG", true);
			el.write(755309, "C2");

			std::vector<std::vector<std::string>> mtx = std::vector<std::vector<std::string>>(99, std::vector<std::string>(5, std::to_string(5.5)));
			el.write(mtx, "C4");

			//el.quit();
			*/


			// ...
			std::cout << "Hi, this is my library!" << std::endl << std::endl << std::endl;
			return 0;

		}
		std::cout << std::endl;
		return 0;

	}
	catch(...)  {
		std::cout << "Application error: unknown error" << std::endl;
	}
	return 1;

}