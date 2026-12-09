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


#include "src/Query/QueryYieldCurve.h"
#include "src/ORE.h"
#include "src/Data/Specification.h"

#include "ql/termstructures/yieldtermstructure.hpp"
#include "orea/app/oreapp.hpp"


namespace QRY {

 QueryYieldCurve::QueryYieldCurve(const std::string& item) : Query(DTA::TRAITS::QRY_YIELD_CURVE, item) { };

 DTA::Variant QueryYieldCurve::query(const DTA::Specification& spec) const
 {

     const std::string handle(DTA::VValue<std::string>::get(spec.get("HANDLE")));
     const std::string ccy(DTA::VValue<std::string>::get(spec.get("CCY")));
     const std::string scenario(DTA::VValue<std::string>::get(spec.get("SCENARIO")));
     const std::string index(DTA::VValue<std::string>::get(spec.get("INDEX")));

     auto ore = DTA::Data::get<ANS::ORE>(handle);
     if (!ore)
         OI_THROW("Run ORE first to initiate library objects!");
     auto am = ore->getAM();
     if (!am)
         OI_THROW("No AnalyticsManager found, check log fioles for errors!");
     auto gmt = am->getAnalytic("NPV")->getMarket();
     if (!gmt)
         OI_THROW("Could not find market data for scenario '" + scenario + "'!");
#
     if (m_item == "DISCOUNT_FACTOR")
     {
         QuantLib::Handle<QuantLib::YieldTermStructure> ycv = gmt->discountCurve(ccy, scenario);

         if (spec.exists("DATE")) {
             long date = DTA::VValue<long>::get(spec.get("DATE"));
             double dcf = ycv->discount(QuantLib::Date(date));
             return DTA::VValue<double>::make(dcf);
         }
         else if (spec.exists("DATES")) {
             std::vector<long> dates = DTA::VVector<long>::get(spec.get("DATES"));
             std::vector<double> dcf;
             std::for_each(dates.begin(), dates.end(), [&ycv, &dcf](const long& date) {dcf.push_back(ycv->discount(QuantLib::Date(date))); });

             return DTA::VVector<double>::make(dcf);
         }
         else
             OI_THROW("Dates for discount factor calculations required!");

     }
     else if(m_item == "FORWARD_RATE")
     {
         QuantLib::Handle<QuantLib::YieldTermStructure> ycv = gmt->discountCurve(ccy, scenario);

         if (!spec.exists("DAY_COUNT") || !spec.exists("COMPOUNDING"))
             OI_THROW("Period, Day Counter and Compounding needed for forward rate calculation!");

         auto d = ore::data::parseDayCounter(DTA::VValue<std::string>::get(spec.get("DAY_COUNT")));
         auto c = ore::data::parseCompounding(DTA::VValue<std::string>::get(spec.get("COMPOUNDING")));

         if (spec.exists("START_DATE")) {
             long sdate = DTA::VValue<long>::get(spec.get("START_DATE"));
             if (spec.exists("END_DATE")) {
                 long edate = DTA::VValue<long>::get(spec.get("END_DATE"));
                 double fwr = ycv->forwardRate(QuantLib::Date(sdate), QuantLib::Date(edate), d, c,ore::data::parseFrequency("Annual"), true);
                 return DTA::VValue<double>::make(fwr);
             }
             else
             {
                 if (!spec.exists("PERIOD"))
                     OI_THROW("Period or end dates needed for forward rate calculation!");
                 auto p = ore::data::parsePeriod(DTA::VValue<std::string>::get(spec.get("PERIOD")));
                 double fwr = ycv->forwardRate(QuantLib::Date(sdate), p, d, c, ore::data::parseFrequency("Annual"),true);
                 return DTA::VValue<double>::make(fwr);
             }
         }
         else if (spec.exists("START_DATES")) {
             std::vector<long> sdates = DTA::VVector<long>::get(spec.get("START_DATES"));
             std::vector<double> fwr;
             if (spec.exists("END_DATES")) {
                 std::vector<long> edates = DTA::VVector<long>::get(spec.get("END_DATES"));
                 if (sdates.size() != edates.size())
                     OI_THROW("Mismatch between start end end dates!");
                 for (size_t i = 0; i < sdates.size(); ++i)
                 {
                     fwr.push_back(ycv->forwardRate(QuantLib::Date(sdates[i]), QuantLib::Date(edates[i]), d, c,ore::data::parseFrequency("Annual"), true));
                 }
                 return DTA::VVector<double>::make(fwr);
             }
             else
             {
                 if (!spec.exists("PERIOD"))
                     OI_THROW("Period or end dates needed for forward rate calculation!");
                 auto p = ore::data::parsePeriod(DTA::VValue<std::string>::get(spec.get("PERIOD")));
                 std::for_each(sdates.begin(), sdates.end(), [&ycv, &fwr, p, d, c](const long& date) {fwr.push_back(ycv->forwardRate(QuantLib::Date(date), p, d, c, ore::data::parseFrequency("Annual"), true)); });
                 return DTA::VVector<double>::make(fwr);
             }
         }
         else
             OI_THROW("Start dates for forward rate calculations required!");

     }
     else if (m_item == "INDEX_FIXING")
     {
         QuantLib::Handle<QuantLib::IborIndex> idx = gmt->iborIndex(index, scenario);

         if (spec.exists("DATE")) {
             long date = DTA::VValue<long>::get(spec.get("DATE"));
             double idf = idx->forecastFixing(QuantLib::Date(date));
             return DTA::VValue<double>::make(idf);
         }
         else if (spec.exists("DATES")) {
             std::vector<long> dates = DTA::VVector<long>::get(spec.get("DATES"));
             std::vector<double> idf;
             std::for_each(dates.begin(), dates.end(), [&idx, &idf](const long& date) {idf.push_back(idx->forecastFixing(QuantLib::Date(date))); });

             return DTA::VVector<double>::make(idf);
         }
         else
             OI_THROW("Dates for index fixing calculations required!");

     }
     else
         return DTA::VValue<std::string>::make("Not implemented yet!");

     return DTA::VValue<std::string>::make("That didn't go down too well! Maybe next time.");

 }

}
