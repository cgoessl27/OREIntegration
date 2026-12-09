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


#include "src/Traits/Traits.h"
#include "src/Query/QueryCalendar.h"
#include "src/Data/Specification.h"

#include <ored/utilities/calendarparser.hpp>
#include <ored/utilities/parsers.hpp>

namespace QRY {

	QueryCalendar::QueryCalendar(const std::string& item) : Query(DTA::TRAITS::QRY_CALENDAR, item) { };

	DTA::Variant QueryCalendar::query(const DTA::Specification& spec) const
    {
        const std::string calendar(DTA::VValue<std::string>::get(spec.get("CALENDAR")));
        long date = DTA::VValue<long>::get(spec.get("DATE"));
        long start_date = DTA::VValue<long>::get(spec.get("START_DATE"));
        long end_date = DTA::VValue<long>::get(spec.get("END_DATE"));
        const std::string period(DTA::VValue<std::string>::get(spec.get("PERIOD")));

        const std::string rollmode(DTA::VValue<std::string>::get(spec.get("ROLL_MODE")));
        const std::string daycount(DTA::VValue<std::string>::get(spec.get("DAY_COUNT")));
        bool endofmonth(DTA::VValue<bool>::get(spec.get("END_OF_MONTH")));

        try
        {
            if (m_item == "ADVANCE") {
                auto cal = QuantLib::ext::make_shared<QuantLib::Calendar>(ore::data::parseCalendar(calendar));
                auto rm = ore::data::parseBusinessDayConvention(rollmode);
                auto pd = ore::data::parsePeriod(period);
                return DTA::Variant(cal->advance(QuantLib::Date(date), pd, rm, endofmonth).serialNumber());
            }
            else if (m_item == "IS_HOLIDAY") {
                auto cal = QuantLib::ext::make_shared<QuantLib::Calendar>(ore::data::parseCalendar(calendar));
                return DTA::Variant(cal->isHoliday(QuantLib::Date(date)));
            }
            else if (m_item == "BUSINESS_DAYS") {
                auto cal = QuantLib::ext::make_shared<QuantLib::Calendar>(ore::data::parseCalendar(calendar));
                return DTA::Variant(cal->businessDaysBetween(QuantLib::Date(start_date), QuantLib::Date(end_date)));
            }
            else if (m_item == "YEAR_FRACTION") {
                auto dc = ore::data::parseDayCounter(daycount);
                return DTA::Variant(dc.yearFraction(QuantLib::Date(start_date), QuantLib::Date(end_date)));
            }
            else if (m_item == "DAY_COUNT")
            {
                auto dc = ore::data::parseDayCounter(daycount);
                return DTA::Variant(dc.dayCount(QuantLib::Date(start_date), QuantLib::Date(end_date)));
            }
            else
                return DTA::Variant("Invalid query specification for item '" + m_item + "'!");
        }
        catch (const std::exception& exc) {
            OI_THROW(exc.what());
        }
        return DTA::Variant("Invalid query specification!");
    }

}