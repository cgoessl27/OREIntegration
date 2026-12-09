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

#ifndef __ORE__
#define __ORE__

#include <string>
#include <map>
#include <memory>
#include <tuple>
#include <vector>

#include "src/Traits/Traits.h"
#include "src/Utilities/Definitions.h"

#include <ql/userconfig.hpp>
#include <orea/app/oreapp.hpp>

namespace DTA {
	class Specification;
	class ResultSet;
}

namespace ANS {

	class ORE{
	public:
		typedef ORE storage_type;
		static bool initialised;
		static const DTA::TRAITS::FunctionType storage_id;

		struct OREOptions {
			std::string analytics;
			OREOptions(void) : analytics() { };
		};

	private:
		const std::string m_handle;
		const QuantLib::ext::shared_ptr<ore::analytics::OREApp> m_ore;
		const QuantLib::ext::shared_ptr<ore::analytics::Parameters> m_params;
		const QuantLib::ext::shared_ptr<ore::analytics::MarketDataLoader> m_loader;		
		const bool m_writeOutput;		
		const OREOptions m_options;

		QuantLib::ext::shared_ptr<ore::analytics::AnalyticsManager> m_am;
		std::vector<std::string> m_log;		

		static std::vector<std::string> dataLines(const DTA::Specification& spec, const std::string& key);
		static std::vector<std::tuple<std::string, std::string, std::string>> parameterItems(const DTA::Specification& spec);

	public:
		ORE(const std::string& handle, const QuantLib::ext::shared_ptr<ore::analytics::OREApp>& ore,
			const QuantLib::ext::shared_ptr<ore::analytics::Parameters>& params,
			const QuantLib::ext::shared_ptr<ore::analytics::MarketDataLoader>& loader = nullptr, bool writeOutput = false,
			const OREOptions& options = OREOptions());
		static ORE build(const DTA::Specification& spec);
		std::string run(void);

		QuantLib::ext::shared_ptr<ore::analytics::AnalyticsManager> getAM() const { return m_am; };
		const std::vector<std::string>& getLog() const { return m_log; };

	};
}

#endif // __ORE__
