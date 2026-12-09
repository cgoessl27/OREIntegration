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


#include "src/RunPython.h"

#include "src/Data/Data.h"
#include "src/Data/Specification.h"
#include "src/Data/ResultData.h"
#include "src/Utilities/Exception.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/json_parser.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/filesystem.hpp>
#include <fstream>
#include <cstdlib>
#include <iostream>
#include <filesystem>


namespace ANS {

 RunPython::RunPython(const std::string& handle, const RunPythonOptions& options) : m_handle(handle),m_analytics(options.analytics), m_options(options)
 {

     // Run Python
     DTA::ResultData results;

     std::string tag = "STANDARD";
     writeResults(results, tag);

 }

 const std::string RunPython::run(const std::string& handle, const DTA::Specification& spec)
 {

     // Load additional options and specs
     RunPythonOptions options;

     // Instantiate analytics object
     RunPython rp(handle, options);

     std::string fname;
     if (spec.exists("DEBUG_SPEC")) {
         fname = DTA::VValue<std::string>::get(spec.get("DEBUG_SPEC"));
     }
     else {
         boost::filesystem::path temp = boost::filesystem::temp_directory_path() / boost::filesystem::unique_path();
         fname = temp.string();
     }
     std::ofstream temp_file(fname);

     std::string script(DTA::VValue<std::string>::get(spec.get("SCRIPT")));
     if (!script.size()) {
         script = std::string("C:\\Library\\Python\\SandBox\\src\\SandBox\\SBORE\\runXML.py");
     }
     std::list<std::string> sspec;
     spec.serialiseXML(sspec, " ");

     temp_file << "<?xml version=\"1.0\" ?>\n";
     temp_file << "<RunPython file=\"" << script.c_str() << "\"> \n";
     for (const auto& str : sspec) {
         temp_file << str << std::endl;
     }
     temp_file << "</RunPython>\n";
     temp_file.close();


     if (std::filesystem::exists(fname) && !std::filesystem::is_directory(fname))
     {
         // Call the Python script with the temporary file as input
         std::string command = "python " + script + " specs=" + fname + " && pause";
         std::system(command.c_str());
     }

     // Delete the temporary file
     if (!spec.exists("DEBUG_SPEC")) {
         std::filesystem::remove(fname);
     }

     // Return with time stamp
     time_t rawtime;
     struct tm timeinfo;
     char buffer[50];
     time(&rawtime);
     localtime_s(&timeinfo, &rawtime);
     strftime(buffer, 50, "%I:%M:%S", &timeinfo);
     return std::string("RunPython@") + std::string(buffer);

 }

 void RunPython::writeResults(DTA::ResultData& results, const std::string& tag) const
 {
 }

}
