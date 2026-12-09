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

#ifndef __XML__
#define __XML__

#include <string>
#include "src/Data/Data.h"
#include "src/Data/Specification.h"
#include "src/Utilities/Definitions.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>


namespace DTA {

    class XML
    {
    public:
        typedef XML storage_type;
        static const size_t storage_id;

    private:

        typedef boost::property_tree::ptree xml_store_type;

        xml_store_type m_xml;
        static xml_store_type serialiseRange(const DTA::Variant& xml_spec, size_t r0, size_t r1, size_t c0);

    public:

        XML() {};

        static XML build(const DTA::Specification& spec);

        static XML fromString(const std::string& xml);
        std::string str(void) const;

        static xml_store_type serialise(const DTA::Variant& xml_spec);
        const xml_store_type& components(void) const { return m_xml; }

    };



}

#endif // __XML__
