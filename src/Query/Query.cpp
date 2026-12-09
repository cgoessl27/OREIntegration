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
#include "src/Query/Query.h"
#include "src/Data/Data.h"
#include "src/Data/Specification.h"

#include "src/Query/QueryCalendar.h"
#include "src/Query/QueryNumerics.h"
#include "src/Query/QueryORE.h"
#include "src/Query/QueryYieldCurve.h"
#include "src/Query/QueryTemplate.h"


namespace QRY {

	Query::Query(const DTA::TRAITS::QueryType& type, const std::string& item) : m_type(type), m_item(item) { };

	Query::~Query() { };

	DTA::Variant Query::build(const DTA::TRAITS::QueryType query, const std::string& queryItem, const DTA::Specification& spec){
		switch (query) {
		case DTA::TRAITS::QRY_NUMERICS :
			{
				QRY::QueryNumerics qry(queryItem);
				return qry.query(spec);
			}
		case DTA::TRAITS::QRY_CALENDAR:
		{
			QRY::QueryCalendar qry(queryItem);
			return qry.query(spec);
		}
		case DTA::TRAITS::QRY_ORE:
		{
			QRY::QueryORE qry(queryItem);
			return qry.query(spec);
		}
		case DTA::TRAITS::QRY_YIELD_CURVE:
		{
			QRY::QueryYieldCurve qry(queryItem);
			return qry.query(spec);
		}
		default :
			{
				QRY::QueryTemplate qry(queryItem);
				return qry.query(spec);
				OI_THROW("Invalid query type!");
			}
		}
		return DTA::Variant();
	}

	const DTA::TRAITS::QueryType Query::type() const
	{
		return m_type;
	}

	const std::string Query::itemType() const 
	{
		return m_item;
	}


}