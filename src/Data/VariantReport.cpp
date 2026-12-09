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

#include "src/Data/VariantReport.h"

#include "src/Data/Variant.h"

#if defined(_WIN64)
#include <windows.h>
#endif

#include <sql.h>
#include <sqlext.h>
#include <variant>


namespace DTA {

 Variant VariantReport::getSQLReport(const VariantReport::sql_result_type& report)
 {
     size_t cols = report.size();
     if (!cols)
         return DTA::VClass::newVariant();
     size_t rows = report.begin()->second.second.size();

     DTA::Variant res = DTA::VClass::newVariant(rows + 1, cols);
     size_t col = 0;
     for (auto it : report) {
         std::string colName = it.first;
         int type = it.second.first;
         DTA::VClass::setElement(res, DTA::VValue<std::string>::make(colName), 0, col);

         size_t row = 1;
         for (auto rrow : it.second.second)
         {
             switch (type) {
             case SQL_INTEGER:
             case SQL_BIGINT:
             case SQL_SMALLINT: {
                  DTA::VClass::setElement(res, DTA::VValue<int>::make(std::get<int>(rrow)), row, col);
                  break;
             }
             case SQL_CHAR:
             case SQL_VARCHAR:
             case SQL_UNKNOWN_TYPE: {
                  DTA::VClass::setElement(res, DTA::VValue<std::string>::make(std::get<std::string>(rrow)), row, col);
                  break;
             }
             case SQL_DOUBLE:
             case SQL_FLOAT: {
                  DTA::VClass::setElement(res, DTA::VValue<double>::make(std::get<double>(rrow)), row, col);
                  break;
             }
             default: {
                  OI_THROW("Unkown variant type!");
             }
             }
             ++row;
         }
         ++col;

     }return res;
 }


 Variant VariantReport::getQuantLibReport(const QuantLib::ext::shared_ptr<ore::data::InMemoryReport> report)
 {
     DTA::Variant res = DTA::VClass::newVariant(report->rows() + 1, report->columns());
     for (size_t col = 0; col < report->columns(); col++) {
         size_t ctype = report->columnType(col).which();

         DTA::Variant cell = DTA::VValue<std::string>::make(report->header(col));
         DTA::VClass::setElement(res, cell, 0, col);

         for (size_t row = 0; row < report->rows(); row++) {

             // typedef boost::variant<Size, Real, string, Date, Period> ReportType;
             switch (ctype) {
             case 0:
                 cell = DTA::VValue<int>::make(static_cast<int>(boost::get<size_t>(report->data(col, row))));
                 break;
             case 1:
             {
                 double d = boost::get<double>(report->data(col, row));
                 if (d == QuantLib::Null<double>() || !std::isfinite(d))
                      cell = DTA::VValue<std::string>::make("");
                 else
                      cell = DTA::VValue<double>::make(d);
                 break;
             }
             case 2:
                 cell = DTA::VValue<std::string>::make(boost::get<std::string>(report->data(col, row)));
                 break;
             case 3:
                 cell = DTA::VValue<long>::make(boost::get<QuantLib::Date>(report->data(col, row)).serialNumber());
                 break;
             case 4:
             {
                 QuantLib::Period pd = boost::get<QuantLib::Period>(report->data(col, row));
                 std::ostringstream ps;
                 ps << QuantLib::io::short_period(pd);
                 std::string pString = ps.str();
                 cell = DTA::VValue<std::string>::make(pString);
                 break;
             }
             default:
                 cell = DTA::VValue<std::string>::make("Unknown variant type!");
             }

             DTA::VClass::setElement(res, cell, row + 1, col);
         }
     }
     return res;
 }

}
