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
#include <sstream>

#include "src/Data/Data.h"
#include "src/Data/XML.h"
#include "src/Utilities/Utilities.h"

#include <boost/filesystem.hpp>


namespace DTA {

	const size_t XML::storage_id = DTA::TRAITS::FT_XML;

	// Helper function to trim leading whitespace
	std::string trimLeft(const std::string& str) {
		auto result = str;
		result.erase(result.begin(), std::find_if(result.begin(), result.end(),
			[](unsigned char ch) { return !std::isspace(ch); }));
		return result;
	}

	// Helper function to parse attribute=value format
	std::pair<std::string, std::string> parseAttribute(const std::string& modifier) {
		const size_t pos = modifier.find("=");
		if (pos == std::string::npos)
			OI_THROW("Invalid attribute spec " + modifier + "!");
		return { modifier.substr(0, pos), modifier.substr(pos + 1, modifier.size()) };
	}

	// Helper function to build ptree from NODES specification
	boost::property_tree::ptree buildTreeFromNodes(const DTA::Specification& spec) {
		const DTA::Variant xml_spec = spec.get("NODES");

		const size_t rows = DTA::VClass::rows(xml_spec);
		const size_t cols = DTA::VClass::cols(xml_spec);

		if (!rows || !cols)
			OI_THROW("Missing or invalid XML data!");

		return XML::serialise(xml_spec);
	}

	// Helper function to get the KEY value of an element: the attribute KEY (e.g. <Trade id="...">) or,
	// failing that, the text of the direct child element KEY (e.g. <Security><CurveId>...</CurveId>)
	boost::optional<std::string> keyValue(const boost::property_tree::ptree& element, const std::string& key) {
		if (key.empty())
			return boost::none;
		if (const auto attrs = element.get_child_optional("<xmlattr>")) {
			const auto attr = attrs->find(key);
			if (attr != attrs->not_found())
				return attr->second.data();
		}
		const auto child = element.find(key);
		if (child != element.not_found())
			return child->second.data();
		return boost::none;
	}

	// Helper function to add an item (name, element) to parent: if the item has a KEY value, an
	// existing child with the same name and the same KEY value is replaced in place, otherwise the
	// item is appended
	void mergeItem(boost::property_tree::ptree& parent, const std::string& name,
		const boost::property_tree::ptree& element, const std::string& key) {
		if (const auto value = keyValue(element, key)) {
			for (auto& [childName, child] : parent) {
				if (childName != name)
					continue;
				const auto childValue = keyValue(child, key);
				if (childValue && *childValue == *value) {
					child = element;
					return;
				}
			}
		}
		parent.push_back({ name, element });
	}

	// Helper function to merge the items (child elements) of a new section into an existing section
	// of the template; the template section keeps its attributes
	void mergeSection(boost::property_tree::ptree& target, const boost::property_tree::ptree& section,
		const std::string& key) {
		for (const auto& [name, item] : section) {
			if (name == "<xmlattr>")
				continue;
			mergeItem(target, name, item, key);
		}
	}

	// Helper function to merge the newly built tree into the template tree on the NODE level. The top
	// level elements of the new tree are sections (e.g. Securities, DefaultCurves), their children are
	// items (e.g. Security, DefaultCurve).
	// Items are matched by KEY (attribute or child element) and replaced, or appended without a match.
	void mergeIntoTemplate(boost::property_tree::ptree& templ, const boost::property_tree::ptree& tree,
		const std::string& key) {
		// determine the template's document root element (ignoring comments)
		boost::property_tree::ptree* templRoot = nullptr;
		std::string templRootName;
		size_t nRoots = 0;
		for (auto& [name, child] : templ) {
			if (name == "<xmlcomment>" || name == "<xmlattr>")
				continue;
			++nRoots;
			templRoot = &child;
			templRootName = name;
		}
		if (nRoots != 1)
			templRoot = nullptr;

		boost::property_tree::ptree& container = templRoot ? *templRoot : templ;
		for (const auto& [name, element] : tree) {
			if (name == "<xmlcomment>")
				continue;
			if (templRoot && name == templRootName) {
				mergeSection(*templRoot, element, key);
				continue;
			}
			if (keyValue(element, key)) {
				mergeItem(container, name, element, key);
				continue;
			}
			const auto existing = container.find(name);
			if (existing != container.not_found() && element.empty())
				existing->second = element;		// a plain value replaces the template's value
			else if (existing != container.not_found())
				mergeSection(existing->second, element, key);
			else
				container.push_back({ name, element });
		}
	}

	// Helper function to get the XML_TEMPLATE tree; relative file paths that cannot be found are
	// also looked up in XML_DIRECTORY. An in-memory XML object of that name (handle, with or without
	// '#') takes precedence over a file; a name with '#' must be an in-memory XML object.
	boost::property_tree::ptree readXmlTemplate(const DTA::Specification& spec) {
		const std::string templateFile = DTA::VValue<std::string>::get(spec.get("XML_TEMPLATE"));

		if (const auto object = DTA::Data::get<DTA::XML>(templateFile))
			return object->components();
		if (templateFile.find(OI_COUNT) != std::string::npos)
			OI_THROW("Error: XML template object " + templateFile + " not found!");

		boost::filesystem::path tf(templateFile);
		if (!boost::filesystem::exists(tf) && tf.is_relative() && spec.exists("XML_DIRECTORY")) {
			const boost::filesystem::path alt =
				boost::filesystem::path(DTA::VValue<std::string>::get(spec.get("XML_DIRECTORY"))) / tf;
			if (boost::filesystem::exists(alt))
				tf = alt;
		}
		if (!boost::filesystem::exists(tf))
			OI_THROW("Error: XML template " + templateFile + " does not exist!");

		boost::property_tree::ptree templ;
		try {
			boost::property_tree::read_xml(tf.string(), templ, boost::property_tree::xml_parser::trim_whitespace);
		}
		catch (const boost::property_tree::xml_parser_error& e) {
			OI_THROW("Error: Could not read XML template " + templateFile + ": " + e.what());
		}
		return templ;
	}

	// Helper function to build ptree from WRITE_XML specification
	boost::property_tree::ptree buildTreeFromWriteXml(const DTA::Specification& spec) {
		boost::property_tree::ptree root_, node_;

		const auto node = DTA::Data::get<DTA::XML>(DTA::VValue<std::string>::get(spec.get("NODE")));
		if (!node)
			OI_THROW("Missing or invalid node " + DTA::VValue<std::string>::get(spec.get("NODE")) + "!");

		node_ = node->components();
		for (const auto& [key, value] : node_) {
			root_.add_child(key, value);
		}

		// Merge into XML template, replacing template elements with the same KEY attribute if requested
		if (spec.exists("XML_TEMPLATE")) {
			const std::string keyAttr = spec.exists("KEY") ? DTA::VValue<std::string>::get(spec.get("KEY")) : std::string();
			boost::property_tree::ptree templ = readXmlTemplate(spec);
			mergeIntoTemplate(templ, root_, keyAttr);
			root_ = std::move(templ);
		}

		// Write to XML file
		if (spec.exists("WRITE_XML") && DTA::VValue<bool>::get(spec.get("WRITE_XML")))
		{
			const boost::filesystem::path xd(DTA::VValue<std::string>::get(spec.get("XML_DIRECTORY")));
			if (!boost::filesystem::exists(xd)) {
				if (!boost::filesystem::create_directories(xd)) {
					OI_THROW("Error: Could not create directory " + DTA::VValue<std::string>::get(spec.get("XML_DIRECTORY")) + "!");
				}
			}
			const auto xf = xd / DTA::VValue<std::string>::get(spec.get("XML_FILE"));
			const boost::property_tree::xml_writer_settings<std::string> settings(' ', 2);
			boost::property_tree::write_xml(xf.string(), root_, std::locale(), settings);
		}

		return root_;
	}

	// Helper function to build CPI leg amortization ptree
	boost::property_tree::ptree buildTreeCpiLegAmortization(const DTA::Specification& spec) {
		const std::string cpiLeg = DTA::VValue<std::string>::get(spec.get("CPI_LEG_AMORTIZATION"));
		const auto cpiLegPtr = DTA::Data::get<DTA::XML>(cpiLeg);
		if (!cpiLegPtr)
			OI_THROW("Missing or invalid CPI leg " + cpiLeg + "!");

		auto clxml = cpiLegPtr->components();

		const auto notionals = clxml.get_child("Notionals");
		clxml.erase("Notionals");

		auto &cpilegdata = clxml.get_child("CPILegData");
		cpilegdata.erase("Rates");
		boost::property_tree::ptree rates;
		rates.put("Rate", 1);
		cpilegdata.add_child("Rates", rates);

		clxml.erase("ScheduleData");

		boost::property_tree::ptree exc;
		exc.put("NotionalInitialExchange", "false");
		exc.put("NotionalFinalExchange", "true");

		// Loop through each Notional element
		boost::property_tree::ptree root_;
		double notional = 0, redemption = 0;
		for (const auto& [itemKey, itemValue] : notionals) {
			if (itemKey == "Notional") {
				const double notionalValue = std::stod(itemValue.data());
				const auto attr = itemValue.get_optional<std::string>("<xmlattr>.startDate");

				if (attr) {
					redemption = notional - notionalValue;
					notional = notionalValue;
				}
				else {
					notional = notionalValue;
					continue;
				}

				auto amortisation = clxml;
				boost::property_tree::ptree nts, scl, dts, scd;

				nts.put("Notional", std::max<double>(0.0, redemption));
				nts.add_child("Exchanges", exc);
				amortisation.add_child("Notionals", nts);

				scd.put("Date", *attr);
				dts.put("Calendar", "TARGET");
				dts.add_child("Dates", scd);
				scl.add_child("Dates", dts);
				amortisation.add_child("ScheduleData", scl);

				root_.add_child("LegData", amortisation);
			}
		}
		return root_;
	}

	XML XML::build(const DTA::Specification& spec) {
		XML xml_;

		if (spec.exists("NODES")) {
			xml_.m_xml = buildTreeFromNodes(spec);
		}
		else if (spec.exists("WRITE_XML")) {
			xml_.m_xml = buildTreeFromWriteXml(spec);
		}
		else if (spec.exists("CPI_LEG_AMORTIZATION")) {
			/* to add leg data for an amortizing CPI leg, we take the amortisation
			   information from the CPI leg specification (and where the amortisation
			   does not show up in the cashflow table) and add additional CPI leg data
			   for each CPI linked notional redemption */
			xml_.m_xml = buildTreeCpiLegAmortization(spec);
		}
		else if (spec.exists("XML_STRING")) {
			xml_ = fromString(DTA::VValue<std::string>::get(spec.get("XML_STRING")));
		}
		else {
			OI_THROW("Invalid XML specification: one of NODES, WRITE_XML, CPI_LEG_AMORTIZATION or XML_STRING is required!");
		}

		return xml_;
	}

	XML XML::fromString(const std::string& xml) {
		XML xml_;
		std::istringstream is(xml);
		boost::property_tree::read_xml(is, xml_.m_xml, boost::property_tree::xml_parser::trim_whitespace);
		return xml_;
	}

	std::string XML::str(void) const {
		std::ostringstream os;
		boost::property_tree::write_xml(os, m_xml);
		return os.str();
	}

	XML::xml_store_type XML::serialise(const DTA::Variant& xml_spec)
	{
		return serialiseRange(xml_spec, 0, DTA::VClass::rows(xml_spec), 0);
	}

	XML::xml_store_type XML::serialiseRange(const DTA::Variant& xml_spec, const size_t r0, const size_t r1, const size_t c0)
	{
		const size_t cols = DTA::VClass::cols(xml_spec) - c0;		// columns available from c0 on

		if (r0 >= r1 || cols < 2)
			OI_THROW("Missing or invalid XML data at position (" + std::to_string(r0) + ", " + std::to_string(c0) + ")!");

		boost::property_tree::ptree xmlTree;
		const DTA::Variant elem = DTA::VClass::getElement(xml_spec, r0, c0);
		if (DTA::VClass::isEmpty(elem))
			OI_THROW("Missing or invalid element at position (" + std::to_string(r0) + ", " + std::to_string(c0) + ")!");

		// try to figure out the xml structure of our input
		size_t row = r0;
		while (row < r1) {
			//do we have another block of xml statments or do we have a key/value entry?
			size_t block_end = row;
			while (block_end < r1 - 1 && DTA::VClass::isEmpty(DTA::VClass::getElement(xml_spec, block_end + 1, c0)))
				block_end++;

			if (block_end == row)
			{
				// we have a key/value entry that we add to the xml tree
				DTA::Variant key = DTA::VClass::getElement(xml_spec, row, c0);
				DTA::Variant val = DTA::VClass::getElement(xml_spec, row, c0 + 1);
				DTA::Variant modifier = DTA::VValue<std::string>::make("");
				if (cols > 2) {
					const DTA::Variant tmp = DTA::VClass::getElement(xml_spec, row, c0 + 2);
					if (!DTA::VClass::isEmpty(tmp))
					{
						// we have a key/value entry with a modifier like id or date
						modifier = val;
						val = tmp;
					}
				}

				if (DTA::VClass::isEmpty(key))
					OI_THROW("Missing or invalid key element at position (" + std::to_string(row) + ", " + std::to_string(c0) + ")!");

				// try to properly format the value strings
				// check whether val refers to another xml tree in storage
				std::string stringValue;
				switch (val.type()) {
				case DTA::VariantType::Bool:
				{
					stringValue = DTA::VValue<bool>::get(val) ? "true" : "false";
					break;
				}
				case DTA::VariantType::Integer:
				{
					stringValue = std::to_string(DTA::VValue<int>::get(val));
					break;
				}
				case DTA::VariantType::Long:
				{
					stringValue = std::to_string(DTA::VValue<long>::get(val));
					break;
				}
				case DTA::VariantType::Double:
				{
					stringValue = UTL::doubleToString(DTA::VValue<double>::get(val));
					break;
				}
				case DTA::VariantType::Empty:
				case DTA::VariantType::String:
				case DTA::VariantType::Variant_:
				default:
				{
					stringValue = DTA::VValue<std::string>::get(val);
				}
				}

				const std::string stringModifier = trimLeft(DTA::VValue<std::string>::get(modifier));

				// The easiest way to see whether we have another xml object underneath is to look
				// for the hash counter; but you could also check whether an xml object with that
				// string name exists in a try catch block
				const size_t hash = stringValue.find('#');
				if (hash != std::string::npos)
				{
					const auto childXmlPtr = DTA::Data::get<DTA::XML>(stringValue);
					if (!childXmlPtr)
						OI_THROW("Missing or invalid XML element '" + DTA::VValue<std::string>::get(key) + "' at position (" +
							std::to_string(row) + ", " + std::to_string(c0) + ")!");

					if (stringModifier.empty()) {
						const std::string stringKey = DTA::VValue<std::string>::get(key);
						if (stringKey == "ADD_DIRECT")
						{
							for (const auto& [childKey, childValue] : childXmlPtr->components()) {
								xmlTree.add_child(childKey, childValue);
							}
						}
						else
							xmlTree.add_child(stringKey, childXmlPtr->components());
					}
					else {
						const auto [attr, valu] = parseAttribute(stringModifier);

						boost::property_tree::ptree node;
						node.put("<xmlattr>." + attr, valu);

						for (const auto& [childKey, childValue] : childXmlPtr->components()) {
							node.add_child(childKey, childValue);
						}

						const std::string stringKey = DTA::VValue<std::string>::get(key);
						xmlTree.add_child(stringKey, node);
					}
				}
				else
				{
					if (!stringModifier.empty()) {
						const auto [attr, valu] = parseAttribute(stringModifier);

						boost::property_tree::ptree node;
						node.put("<xmlattr>." + attr, valu);
						node.put_value(stringValue);
						xmlTree.add_child(DTA::VValue<std::string>::get(key), node);
					}
					else
						xmlTree.add(DTA::VValue<std::string>::get(key), stringValue);	// add, not put: repeated keys (e.g. Quote) must all be kept
				}
				row = block_end + 1;
			}
			else {
				// we have a key and a new block of xml statements (rows below the key, columns right of it)
				const DTA::Variant key = DTA::VClass::getElement(xml_spec, row, c0);
				const DTA::Variant modifier = DTA::VClass::getElement(xml_spec, row, c0 + 1);

				boost::property_tree::ptree childTree = serialiseRange(xml_spec, row + 1, block_end + 1, c0 + 1);

				const std::string stringModifier = trimLeft(DTA::VValue<std::string>::get(modifier));
				if (!stringModifier.empty()) {
					const auto [attr, valu] = parseAttribute(stringModifier);
					childTree.put("<xmlattr>." + attr, valu);
				}

				if (DTA::VClass::isEmpty(key))
					OI_THROW("Missing or invalid key element at position (" + std::to_string(row) + ", " + std::to_string(c0) + ")!");
				xmlTree.add_child(DTA::VValue<std::string>::get(key), childTree);
				row = block_end + 1;
			}
		}
		return xmlTree;
	}

}
