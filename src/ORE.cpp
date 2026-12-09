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


#include <algorithm>
#include <filesystem>
#include <map>
#include <sstream>
#include <tuple>

#include "src/ORE.h"
#include "src/Data/Data.h"
#include "src/Data/ResultData.h"
#include "src/Data/Specification.h"
#include "src/Data/XML.h"
#include "src/Utilities/Definitions.h"
#include "src/Utilities/Utilities.h"

#include <orea/app/initbuilders.hpp>
#include <orea/app/marketdatainmemoryloader.hpp>
#include <qle/version.hpp>

#include <boost/algorithm/string/join.hpp>
#include <boost/chrono.hpp>
#include <boost/thread.hpp>


namespace ANS {

	bool ORE::initialised = false;
	const DTA::TRAITS::FunctionType ORE::storage_id = DTA::TRAITS::FT_RUN_ORE;


	ORE::ORE(const std::string& handle, const QuantLib::ext::shared_ptr<ore::analytics::OREApp>& ore,
		const QuantLib::ext::shared_ptr<ore::analytics::Parameters>& params,
		const QuantLib::ext::shared_ptr<ore::analytics::MarketDataLoader>& loader, bool writeOutput, const OREOptions& options)
		: m_handle(handle), m_ore(ore), m_params(params), m_loader(loader), m_writeOutput(writeOutput), m_options(options)
	{
		// Manage results
		if (DTA::ResultData::clear(m_handle))
			OI_THROW("Error clearing result structure!");
	}

	std::vector<std::string> ORE::dataLines(const DTA::Specification& spec, const std::string& key)
	{
		const std::string source = DTA::VValue<std::string>::get(spec.get(key));

		// not a stored Specification (handle, with or without '#'): a file in ORE's own format, one "date name value" per line
		const auto data = DTA::Data::get<DTA::Specification>(source);
		if (!data) {
			OI_CONDITION(std::filesystem::is_regular_file(source),
				source + " for " + key + " is neither a stored Specification nor a file!");
			auto lines = UTL::readLines(source);
			lines.erase(std::remove_if(lines.begin(), lines.end(), [](const std::string& l) {
				return l.find_first_not_of(" \t") == std::string::npos; }), lines.end());		// ORE rejects blank lines
			return lines;
		}

		// the vectors DATE (Excel serial numbers), NAME, VALUE of the stored Specification
		const auto date = DTA::VVector<int>::get(data->get("DATE"));
		const auto name = DTA::VVector<std::string>::get(data->get("NAME"));
		const auto value = DTA::VVector<double>::get(data->get("VALUE"));
		OI_CONDITION(date.size() == name.size() && value.size() == name.size(),
			"DATE, NAME and VALUE of " + key + " must have the same length!");

		std::vector<std::string> lines;
		lines.reserve(name.size());
		for (size_t i = 0; i < name.size(); ++i)
			if (date[i]>61)
				lines.push_back(UTL::excelDateToString(date[i]) + " " + name[i] + " " + UTL::doubleToString(value[i]));
			else
				lines.push_back("#   #");
		return lines;
	}

	std::vector<std::tuple<std::string, std::string, std::string>> ORE::parameterItems(const DTA::Specification& spec)
	{
		// shortcuts without group: the input files of ore.xml, each ("setup", <parameter>)
		static const std::map<std::string, std::string> inputFiles = {
			{ "PORTFOLIO_XML", "portfolioFile" },
			{ "CURVECONFIG_XML", "curveConfigFile" },
			{ "CONVENTIONS_XML", "conventionsFile" },
			{ "IBORFALLBACKCONFIG_XML", "iborFallbackConfig" },
			{ "TODAYSMARKET_XML", "marketConfigFile" },
			{ "PRICINGENGINE_XML", "pricingEnginesFile" } };

		std::vector<std::tuple<std::string, std::string, std::string>> items;		// (group, key, value)
		for (const auto& [item, value] : spec.specificationMap()) {
			std::string key = item.first, group = item.second;
			const auto file = inputFiles.find(key);
			if (group.empty() && file != inputFiles.end()) {
				key = file->second;
				group = "setup";
			}
			if (group.empty())
				continue;			

			// the text of a stored XML object (handle, with or without '#'), else the string as given, e.g. a file name or a flag.
			// ORE takes XML text wherever it expects a file name.
			std::string text = DTA::VValue<std::string>::get(value);
			if (const auto object = DTA::Data::get<DTA::XML>(text))
				text = object->str();
			else
				OI_CONDITION(text.find(OI_COUNT) == std::string::npos, "XML object " + text + " for " + group + "/" + key + " not found!");
			items.emplace_back(group, key, text);
		}
		return items;
	}

	ORE ORE::build(const DTA::Specification& spec)
	{
		OI_CONDITION(spec.exists("HANDLE") && spec.exists("ORE_XML"), "HANDLE and ORE_XML are required!");
		const std::string handle = DTA::VValue<std::string>::get(spec.get("HANDLE"));
		const std::string orexml = DTA::VValue<std::string>::get(spec.get("ORE_XML"));
		const bool inMemory = spec.exists("MARKET_DATA");
		OI_CONDITION(inMemory == spec.exists("FIXING_DATA"), "MARKET_DATA and FIXING_DATA must be given together!");
		const auto items = parameterItems(spec);
		OI_CONDITION(inMemory || items.empty(), "Parameters of ORE_XML (key, group, PORTFOLIO_XML, ...) require MARKET_DATA and FIXING_DATA!");

		auto params = QuantLib::ext::make_shared<ore::analytics::Parameters>();

		// option 1: path of ore.xml, ORE reads everything itself and writes its results as given in ore.xml
		if (!inMemory) {
			params->fromFile(orexml);
			return ORE(handle, QuantLib::ext::make_shared<ore::analytics::OREApp>(params, true), params, nullptr, true);
		}

		// options 2 and 3: ore.xml as XML object, market data and fixings from memory or file, parameter items (option 3) on top
		const auto xml = DTA::Data::get<DTA::XML>(orexml);
		OI_CONDITION(xml, "XML object " + orexml + " not found!");
		params->fromXMLString(xml->str());
		for (const auto& [group, key, text] : items)
			params->set(group, key, text);

		auto inputs = QuantLib::ext::make_shared<ore::analytics::OREAppInputParameters>(params);
		inputs->loadParameters();

		// WRITE_OUTPUT defaults to true: reports and log go to the output path of ore.xml. Without that parameter (and
		// WRITE_OUTPUT not given) nothing is written; no output path: no report files, no log files, the log stays in memory
		const bool hasOutputPath = params->has("setup", "outputPath") && !params->getString("setup", "outputPath").empty();
		const bool writeOutput = spec.exists("WRITE_OUTPUT") ? DTA::VValue<bool>::get(spec.get("WRITE_OUTPUT")) : hasOutputPath;
		std::string logFile;
		if (writeOutput) {
			OI_CONDITION(hasOutputPath, "WRITE_OUTPUT requires the parameter outputPath in ORE_XML!");
			logFile = inputs->resultsPath().string() + "/" +
				(params->has("setup", "logFile") ? params->getString("setup", "logFile") : std::string("log.txt"));
		}
		else
			inputs->setResultsPath(std::string());

		auto loader = QuantLib::ext::make_shared<ore::analytics::MarketDataInMemoryLoader>(inputs,
			dataLines(spec, "MARKET_DATA"), dataLines(spec, "FIXING_DATA"));

		return ORE(handle, QuantLib::ext::make_shared<ore::analytics::OREApp>(inputs, logFile), params, loader, writeOutput);
	}

	std::string ORE::run(void)
	{
		auto begin_ = boost::chrono::high_resolution_clock::now();

		// the log buffer is global and emptied when read: take it over into the object, also if the run throws
		const auto keepLog = [this]() {
			if (!m_loader || m_writeOutput)
				return;						// ORE logs to a file
			try {
				const auto log = m_ore->getLogger("BufferLogger");
				while (log->hasNext())
					m_log.push_back(log->next());
			}
			catch (...) { }					// no buffer logger
		};

		try {
			if (m_loader)
				m_ore->run(m_loader);
			else
				m_ore->run();
		}
		catch (...) {
			keepLog();
			throw;
		}
		keepLog();

		m_am = m_ore->getAnalyticsManager();

		// ORE can return without analytics manager (nothing ran), e.g. on incorrect inputs: no results, no crash
		if (!m_am)
			OI_THROW(std::string("ORE did not run any analytics, no results available!") +
				(m_writeOutput ? " See the log file in the output path." : " See item LOG of QRY_ORE."));


		if (m_loader && m_writeOutput) {
			const auto inputs = m_ore->getInputs();
			ore::analytics::OutputParameters outputs(m_params);
			m_am->toFile(m_am->reports(), inputs->resultsPath().string(), outputs.fileNameMap(), inputs->csvSeparator(),
				inputs->csvCommentCharacter(), inputs->csvQuoteChar(), inputs->reportNaString());
		}

		// ORE only logs a failed analytic: say which one and, without log file, why
		const auto failed = m_am->failedAnalytics();
		if (m_loader && !failed.empty()) {
			std::string errors;
			for (const std::string& m : m_log) {
				const auto pos = m.find("\"message\": \"");
				if (pos != std::string::npos && m.find("\"exceptionType\", \"value\": \"Failed Analytic\"") != std::string::npos)
					errors += "\n" + m.substr(pos + 12, m.find('"', pos + 12) - pos - 12);
			}
			if (m_writeOutput)
				errors += "\nSee the log file in the output path.";
			OI_THROW("ORE analytics failed: " + boost::algorithm::join(failed, ",") + errors);
		}

		auto end_ = boost::chrono::high_resolution_clock::now();
		double calcElapsed = boost::chrono::duration<double>(end_ - begin_).count();


		// Return with time stamp
		std::stringstream stream;
		stream << " in " << calcElapsed << "s";
		return std::string("RUN@") + UTL::currentTime() + stream.str();

	}

}
