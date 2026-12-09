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


#ifndef _RUNPYTHON_
#define _RUNPYTHON_

#include <string>
#include <memory>
#include "src/Data/Data.h"


namespace DTA {
 class Specification;
 class ResultData;
}

namespace ANS {

 class RunPython {

 public:
     struct RunPythonOptions {
         std::string analytics;
         RunPythonOptions(void) : analytics() { };
     };

 private:
     const std::string m_handle;
     const std::string m_analytics;
     const RunPythonOptions m_options;

 public:
     RunPython(const std::string& handle, const RunPythonOptions& options);
     static const std::string run(const std::string& handle, const DTA::Specification& spec);

     void writeResults(DTA::ResultData& results, const std::string& tag) const;

 };

}

#endif // _RUNPYTHON_


