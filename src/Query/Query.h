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


#ifndef QUERY_
#define QUERY_

#include "src/Traits/Traits.h"
#include "src/Data/Variant.h"

namespace DTA {
	class Specification;
}

namespace QRY {

	class Query
	{
	protected:
		const DTA::TRAITS::QueryType m_type;
		const std::string m_item;
		
	public:
		Query(const DTA::TRAITS::QueryType& type, const std::string& item);
		virtual ~Query();

		static DTA::Variant build(const DTA::TRAITS::QueryType queryType, const std::string& item, const DTA::Specification& spec);
		virtual DTA::Variant query(const DTA::Specification& spec) const = 0; 

		const DTA::TRAITS::QueryType type() const;
		const std::string itemType() const;
	private:
		
	};

	

}

#endif // QUERY_