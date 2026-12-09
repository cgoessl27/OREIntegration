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


#include "src/Query/QueryORE.h"
#include "src/ORE.h"
#include "src/Data/Specification.h"

#include "src/Data/VariantReport.h"

#include "ql/termstructures/yieldtermstructure.hpp"
#include "orea/app/oreapp.hpp"

namespace QRY {

    QueryORE::QueryORE(const std::string& item) : Query(DTA::TRAITS::QRY_ORE, item) { };

    DTA::Variant QueryORE::query(const DTA::Specification& spec) const
    {
        std::string handle(DTA::VValue<std::string>::get(spec.get("HANDLE")));
        auto ore = DTA::Data::get<ANS::ORE>(handle);
        if (!ore)
            OI_THROW("Run ORE first to initiate library objects!");

        // messages of ORE's in-memory log, one per row
        if (m_item == "LOG") {
            if (ore->getLog().empty())
                OI_THROW("No in-memory log for ORE run '" + handle + "' (ORE logs to a file or has not run yet)!");
            return DTA::VVector<std::string>::make(ore->getLog());
        }

        auto am = ore->getAM();
        if (!am)
            OI_THROW("No AnalyticsManager found, check log fioles for errors!");

        if (am) {

            auto rpt = am->reports();
            if (!rpt.size())
                OI_THROW("Could not find reports for ORE run '" + handle + "'!");
            if ((rpt.find(m_item) == rpt.end()) && !(m_item == "CURVES" && rpt.find("NPV") != rpt.end())) {
                OI_THROW("Could not find report " + m_item + " for ORE run '" + handle + "'!");
            }

            if (m_item == "NPV")
            {
                auto rpt_ = rpt["NPV"]["npv"];
                return DTA::VariantReport::getQuantLibReport(rpt_);
            }
            else if (m_item == "CASHFLOW")
            {
                auto rpt_ = rpt["CASHFLOW"]["cashflow"];
                return DTA::VariantReport::getQuantLibReport(rpt_);
            }
            else if (m_item == "SENSITIVITY")
            {
                auto rpt_ = rpt["SENSITIVITY"]["sensitivity"];
                return DTA::VariantReport::getQuantLibReport(rpt_);
            }
            else if (m_item == "CURVES")
            {
                auto rpt_ = rpt["CURVES"]["curves"];
                return DTA::VariantReport::getQuantLibReport(rpt_);
            }
            else
                return DTA::VValue<std::string>::make("Could not find query implementation for item '" + m_item + "'!");

        }
        else
            return DTA::VValue<std::string>::make("Could not find analytics manager for ORE run '" + handle + "'!");

    }
}
