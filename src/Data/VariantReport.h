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

#ifndef DATA_VARIANT_REPORT
#define DATA_VARIANT_REPORT

#include "src/Data/Variant.h"
#include "src/Data/ExcelLink/VariantUtils.h"

#include <variant>
#include <ored/report/inmemoryreport.hpp>


namespace DTA {

 class VariantReport {
 public:

     typedef std::map<std::string, std::pair<int, std::vector<std::variant<int, double, std::string>>>> sql_result_type;
     static Variant getSQLReport(const sql_result_type& report);

     static Variant getQuantLibReport(const QuantLib::ext::shared_ptr<ore::data::InMemoryReport> report);

 };
}


#endif
