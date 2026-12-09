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
#include <regex>

#include "src/Data/Variant.h"
#include "src/Utilities/Utilities.h"

namespace DTA {

	void Variant::serialiseXML(std::list<std::string>& serialisation, std::string indent) const {
		serialisation.push_back(indent + "<Variant>");
		std::ostringstream os, os_;

		std::visit([&](auto&& arg) {
			using T = std::decay_t<decltype(arg)>;
			if constexpr (std::is_same_v<T, Empty>) {
				serialisation.push_back(indent + "  <VType>EMPTY</VType>");
				serialisation.push_back(indent + "  <VValue></VValue>");
			}
			else if constexpr (std::is_same_v<T, int>) {
				os << arg;
				serialisation.push_back(indent + "  <VType>INTEGER</VType>");
				serialisation.push_back(indent + "  <VValue>" + os.str() + "</VValue>");
			}
			else if constexpr (std::is_same_v<T, long>) {
				os << arg;
				serialisation.push_back(indent + "  <VType>LONG</VType>");
				serialisation.push_back(indent + "  <VValue>" + os.str() + "</VValue>");
			}
			else if constexpr (std::is_same_v<T, double>) {
				os << arg;
				serialisation.push_back(indent + "  <VType>DOUBLE</VType>");
				serialisation.push_back(indent + "  <VValue>" + os.str() + "</VValue>");
			}
			else if constexpr (std::is_same_v<T, std::string>) {
				serialisation.push_back(indent + "  <VType>STRING</VType>");
				serialisation.push_back(indent + "  <VValue>" + arg + "</VValue>");
			}
			else if constexpr (std::is_same_v<T, bool>) {
				serialisation.push_back(indent + "  <VType>BOOL</VType>");
				serialisation.push_back(indent + (arg ? "  <VValue>TRUE</VValue>" : "  <VValue>FALSE</VValue>"));
			}
			else if constexpr (std::is_same_v<T, VariantArray>) {
				serialisation.push_back(indent + "  <VType>VARIANT</VType>");
				os << arg->size();
				os_ << arg->operator[](0).size();
				serialisation.push_back(indent + "  <VDim>Rows=" + os.str() + " Cols=" + os_.str() + "</VDim>");
				std::regex pattern("<VValue>([^<]+)</VValue>");
				std::smatch match;
				for (size_t i = 0; i < arg->size(); ++i) {
					std::string tRow = indent + "      ";
					for (size_t j = 0; j < arg->operator[](0).size(); ++j) {
						std::list<std::string> tValue;
						arg->operator[](i)[j].serialiseXML(tValue);
						if (i == 0 && j == 0) {
							serialisation.push_back(indent + "  " + *(++tValue.begin()));
							serialisation.push_back(indent + "    <VValue> [");
						}
						std::string r(*(++tValue.rbegin()));
						if (j == 0)
							tRow = tRow + "[";
						std::regex_search(r, match, pattern);
						tRow = tRow + std::string(match[1]);
						if (j + 1 < arg->operator[](0).size())
							tRow = tRow + ",";
						else {
							tRow = tRow + "]";
							if (i + 1 < arg->size())
								tRow = tRow + ",";
						}
					}
					serialisation.push_back(tRow);
				}
				serialisation.push_back(indent + "     ]");
				serialisation.push_back(indent + "     </VValue>");
			}
			else if constexpr (std::is_same_v<T, Error>) {
				serialisation.push_back(indent + "  <VType>ERROR</VType>");
				serialisation.push_back(indent + "  <VValue>" + arg.message + "</VValue>");
			}
		}, value);

		serialisation.push_back(indent + " </Variant>");
	}

	void Variant::serialiseCPP(std::list<std::string>& serialisation, std::string v) const {
		std::ostringstream os, os_;

		std::visit([&](auto&& arg) {
			using T = std::decay_t<decltype(arg)>;
			if constexpr (std::is_same_v<T, Empty>) {
				serialisation.push_back(v + " = DTA::StdVClass::newVariant();");
			}
			else if constexpr (std::is_same_v<T, int>) {
				os << arg;
				serialisation.push_back(v + " = DTA::StdVValue<int>::make(" + os.str() + ");");
			}
			else if constexpr (std::is_same_v<T, long>) {
				os << arg;
				serialisation.push_back(v + " = DTA::StdVValue<long>::make(" + os.str() + ");");
			}
			else if constexpr (std::is_same_v<T, double>) {
				os << arg;
				serialisation.push_back(v + " = DTA::StdVValue<double>::make(" + os.str() + ");");
			}
			else if constexpr (std::is_same_v<T, std::string>) {
				serialisation.push_back(v + " = DTA::StdVValue<std::string>::make(\"" + arg + "\");");
			}
			else if constexpr (std::is_same_v<T, bool>) {
				serialisation.push_back(v + " = DTA::StdVValue<bool>::make(" + std::string(arg ? "TRUE" : "FALSE") + ");");
			}
			else if constexpr (std::is_same_v<T, VariantArray>) {
				os << arg->size();
				os_ << arg->operator[](0).size();
				serialisation.push_back(v + " = DTA::StdVClass::newVariant(" + os.str() + ", " + os_.str() + ");");

				for (size_t i = 0; i < arg->size(); ++i) {
					std::string tRow;
					for (size_t j = 0; j < arg->operator[](0).size(); ++j) {
						std::list<std::string> tValue;
						arg->operator[](i)[j].serialiseCPP(tValue, v);
						std::string r(*tValue.begin());

						tRow = tRow + "DTA::StdVClass::setElement(" + v + ", " +
							r.substr(r.find("DTA::"), r.size() - r.find("DTA::") - 1) + ", " +
							std::to_string(i) + ", " + std::to_string(j) + "); \t ";
					}
					serialisation.push_back(tRow);
				}
			}
		}, value);
	}

	Variant Variant::deserialiseXML(const std::list<std::string>& serialisation) {
		std::string tstring, vstring, rstring, cstring;
		size_t tpos, tpos_, vpos, vpos_, rpos, rpos_, cpos, cpos_;
		std::list<std::string>::const_iterator it_, it = serialisation.begin(), ed = serialisation.end();
		std::list<std::string> block;

		for (; it != ed; ++it) {
			while (it != ed && !it->size()) ++it;
			if (it == ed)
				OI_THROW("Error deserialising variant structure: expected <Variant> statement!");

			if (it->find("<Variant>") < it->size()) {
				++it;
				while (it != ed && UTL::isBlank(*it, true)) ++it;
				if (it == ed)
					OI_THROW("Error deserialising variant structure: expected <VType> statement!");

				tpos = it->find("<VType>");
				tpos_ = it->find("</VType");
				if (tpos < it->size() && tpos_ < it->size())
					tstring = it->substr(tpos + 7, tpos_ - tpos - 7);
				else
					OI_THROW("Error deserialising variant structure!");

				++it;
				while (it != ed && UTL::isBlank(*it, true)) ++it;
				if (it == ed)
					OI_THROW("Error deserialising variant structure: expected <VValue> statement!");

				vpos = it->find("<VValue>");
				vpos_ = it->find("</VValue>");
				if (vpos < it->size() && vpos_ < it->size())
					vstring = it->substr(vpos + 8, vpos_ - vpos - 8);

				if (tstring == "EMPTY")
					return Variant();
				else if (tstring == "INTEGER")
					return VValue<int>::make(atoi(vstring.c_str()));
				else if (tstring == "LONG")
					return VValue<long>::make(atoi(vstring.c_str()));
				else if (tstring == "DOUBLE")
					return VValue<double>::make(atof(vstring.c_str()));
				else if (tstring == "STRING")
					return VValue<std::string>::make(vstring);
				else if (tstring == "BOOL")
					return VValue<bool>::make(vstring == "TRUE");
				else if (tstring == "VARIANT") {
					while (it != ed && UTL::isBlank(*it, true)) ++it;
					if (it == ed)
						OI_THROW("Error deserialising variant structure: expected <VDim> statement!");

					if (it->find("<VDim>") != it->size()) {
						rpos = it->find("Rows=");
						rpos_ = it->find(" Cols=");
						cpos = it->find(" Cols=");
						cpos_ = it->find("</VDim>");
						if (rpos < it->size() && rpos_ < it->size())
							rstring = it->substr(rpos + 5, rpos_ - rpos - 5);
						else
							OI_THROW("Error deserialising variant structure!");
						if (cpos < it->size() && cpos_ < it->size())
							cstring = it->substr(cpos + 6, cpos_ - cpos - 6);
						else
							OI_THROW("Error deserialising variant structure!");
					} else
						OI_THROW("Error deserialising variant structure!");

					size_t i = 0, rows = atoi(rstring.c_str()), cols = atoi(cstring.c_str());
					Variant v = VClass::newVariant(rows, cols);

					++it;
					while (it != ed && UTL::isBlank(*it, true)) ++it;
					if (it == ed)
						OI_THROW("Error deserialising variant structure: expected <VType> statement!");

					block.clear();
					block.push_back("<Variant>");
					block.push_back(*it);
					block.push_back(" ");
					block.push_back(" </Variant>");
					std::list<std::string>::iterator vt = block.begin();
					++(++vt);

					++it;
					while (it != ed && UTL::isBlank(*it, true)) ++it;
					if (it == ed)
						OI_THROW("Error deserialising variant structure: expected <VValue> statement!");

					while (it != ed && (it->find("</VVariant>") > it->size())) {
						++it;
						if (it->find("<VValue>") < it->size()) {
							++it;
							while (it != ed && (it->find("</VValue>") > it->size())) {
								if (it->find("]") != it->find_first_not_of(" ")) {
									std::string::size_type lastPos = it->find_first_not_of(" , ", 0);
									std::string::size_type pos = it->find_first_of(" , ", lastPos);
									std::string::size_type oldPos = 0;
									std::vector<std::string> vvs;
									while (std::string::npos != pos || std::string::npos != lastPos) {
										vvs.push_back(it->substr(lastPos, pos - lastPos));
										lastPos = it->find_first_not_of(" , ", pos);
										oldPos = pos;
										pos = it->find_first_of(" , ", lastPos);
									}
									for (size_t j = 0; j < vvs.size(); ++j) {
										std::string ts = "<VValue>" + vvs[j] + "</VValue>";
										*vt = ts;
										VClass::setElement(v, Variant::deserialiseXML(block), i, j);
									}
									++i;
								}

								++it;
								if (it == ed)
									OI_THROW("Error deserialising variant structure: expected </VValue> statement!");
							}
						} else
							OI_THROW("Error deserialising variant structure: expected <VValue> statement!");

						++it;
						while (it != ed && UTL::isBlank(*it, true)) ++it;
						if (it->find("</Variant>") > it->size())
							OI_THROW("Error deserialising variant structure: expected </Variant> statement!");
					}
					return v;
				} else
					OI_THROW("Error deserialising variant structure: expected <Variant> statement!");
			}
		}
		OI_THROW("Error deserialising variant structure!");
		return Variant();
	}

	VariantException::~VariantException() throw() {}

	void VClass::clear(Variant& variant) {
		variant.value = Empty{};
	}

	bool VClass::isError(const Variant& variant) {
		return variant.type() == VariantType::Error;
	}

	bool VClass::isEmpty(const Variant& variant) {
		auto t = variant.type();
		return (t == VariantType::Empty || t == VariantType::Unknown);
	}

	bool VClass::isScalar(const Variant& variant) {
		switch (variant.type()) {
			case VariantType::Double:
			case VariantType::Integer:
			case VariantType::Long:
			case VariantType::String:
			case VariantType::Bool:
				return true;
			default:
				return false;
		}
	}

	bool VClass::isNumber(const Variant& variant) {
		const auto t = variant.type();
		return t == VariantType::Integer || t == VariantType::Long || t == VariantType::Double;
	}

	bool VClass::isVector(const Variant& variant) {
		return (variant.type() == VariantType::Variant_ && (rows(variant) == 1 || cols(variant) == 1));
	}

	bool VClass::isSingleTypeVector(const Variant& variant, std::string& message) {
		bool isVector = (variant.type() == VariantType::Variant_ && (rows(variant) == 1 || cols(variant) == 1));
		if (isVector) {
			size_t nbRows = rows(variant);
			size_t nbCols = cols(variant);
			VariantType refTypeID = getElement(variant, 0, 0).type();
			for(size_t i = 0; isVector && i < nbRows; ++i) {
				for(size_t j = 0; isVector && j < nbCols; ++j) {
					if (refTypeID == VariantType::Empty) {
						refTypeID = getElement(variant, i, j).type();
					}
					isVector &= (refTypeID == getElement(variant, i, j).type() || isEmpty(getElement(variant, i, j)));
					if (!isVector) {
						std::stringstream sstr;
						sstr << "differing types: type at [0]='" << typeString(refTypeID)
							 << "' but at [" << (nbCols > 1 ? i : j) << "]=" << typeString(getElement(variant, i, j).type());
						message = sstr.str();
					}
				}
			}
		}
		return isVector;
	}

	bool VClass::isMatrix(const Variant& variant) {
		if (variant.type() == VariantType::Variant_) {
			if (auto* arr = std::get_if<VariantArray>(&variant.value)) {
				if (!(*arr))
					throw VariantException("Variant array not set!");
				else
					return rows(variant) >= 1 && cols(variant) >= 1;
			}
			return false;
		}
		return false;
	}

	bool VClass::isSingleTypeMatrix(const Variant& variant, std::string& message) {
		bool isMatrix = (variant.type() == VariantType::Variant_ && (rows(variant) >= 1 && cols(variant) >= 1));
		if (isMatrix) {
			size_t nbRows = rows(variant);
			size_t nbCols = cols(variant);
			const VariantType refTypeID = getElement(variant, 0, 0).type();
			for(size_t i = 0; isMatrix && i < nbRows; ++i) {
				for(size_t j = 0; isMatrix && j < nbCols; ++j) {
					isMatrix &= refTypeID == getElement(variant, i, j).type();
					if (!isMatrix) {
						std::stringstream sstr;
						sstr << "differing types: type at [0,0]='" << typeString(refTypeID)
							 << "' but at [" << i << ", " << j << "]=" << typeString(getElement(variant, i, j).type());
						message = sstr.str();
					}
				}
			}
		}
		return isMatrix;
	}

	Variant VClass::newVariant() {
		return Variant();
	}

	Variant VClass::newVariant(const size_t rows, const size_t cols) {
		if (rows > 0 && cols > 0) {
			return Variant(rows, cols);
		}
		throw VariantException("Variant index out of range!");
	}

	size_t VClass::rows(const Variant& variant) {
		if (auto* arr = std::get_if<VariantArray>(&variant.value)) {
			return (*arr)->size();
		}
		return 0;
	}

	size_t VClass::cols(const Variant& variant) {
		if (auto* arr = std::get_if<VariantArray>(&variant.value)) {
			return (*arr)->operator[](0).size();
		}
		return 0;
	}

	Variant VClass::getElement(const Variant& variant, const size_t row, const size_t col) {
		if (auto* arr = std::get_if<VariantArray>(&variant.value)) {
			if (row >= 0 && row < rows(variant) && col >= 0 && col < cols(variant)) {
				return (*arr)->operator[](row)[col];
			}
			throw VariantException("Variant index out of range!");
		} else if (row == 0 && col == 0) {
			return variant;
		}
		throw VariantException("Variant index out of range!");
	}

	std::vector<Variant> VClass::getRow(const Variant& variant, const size_t row) {
		std::vector<Variant> result;
		const size_t n = isScalar(variant) ? 1 : cols(variant);
		for (size_t j = 0; j < n; ++j)
			result.push_back(getElement(variant, row, j));
		return result;
	}

	std::vector<Variant> VClass::getColumn(const Variant& variant, const size_t col) {
		std::vector<Variant> result;
		const size_t n = isScalar(variant) ? 1 : rows(variant);
		for (size_t i = 0; i < n; ++i)
			result.push_back(getElement(variant, i, col));
		return result;
	}

	void VClass::setElement(Variant& variant, const Variant& value, const size_t row, const size_t col) {
		if (auto* arr = std::get_if<VariantArray>(&variant.value)) {
			if (row >= 0 && row < rows(variant) && col >= 0 && col < cols(variant)) {
				(*arr)->operator[](row)[col] = value;
			} else {
				throw VariantException("Variant index out of range!");
			}
		} else if (row == 0 && col == 0) {
			variant = value;
		} else {
			throw VariantException("Variant index out of range!");
		}
	}

	void VClass::transpose(Variant& variant) {
		if (variant.type() == VariantType::Variant_) {
			Variant tva = newVariant(cols(variant), rows(variant));
			for (size_t row = 0; row < rows(variant); ++row) {
				for (size_t col = 0; col < cols(variant); ++col) {
					setElement(tva, getElement(variant, row, col), col, row);
				}
			}
			variant.value = tva.value;
		}
	}

#if defined(_WIN64) && defined(_XL)

	Variant VClass::getOPER(const XLL::OPER* xl) {
		if (XLL::OPERValue<double>::isValue(xl))
			return VValue<double>::make(XLL::OPERValue<double>::get(xl));
		if (XLL::OPERValue<int>::isValue(xl))
			return VValue<int>::make(XLL::OPERValue<int>::get(xl));
		if (XLL::OPERValue<std::string>::isValue(xl))
			return VValue<std::string>::make(XLL::OPERValue<std::string>::get(xl));
		if (XLL::OPERValue<bool>::isValue(xl))
			return VValue<bool>::make(XLL::OPERValue<bool>::get(xl));

		if (XLL::OPERGet::isVector(xl) || XLL::OPERGet::isMatrix(xl)) {
			size_t rows = XLL::OPERGet::rows(xl);
			size_t cols = XLL::OPERGet::cols(xl);
			if (rows == 1 && cols == 1) {
				Variant nv = newVariant();
				XLL::OPER* tmp = XLL::OPERGet::matrixCell(xl, 0, 0);
				if (XLL::OPERValue<double>::isValue(tmp))
					nv = VValue<double>::make(XLL::OPERValue<double>::get(tmp));
				else if (XLL::OPERValue<int>::isValue(tmp))
					nv = VValue<int>::make(XLL::OPERValue<int>::get(tmp));
				else if (XLL::OPERValue<std::string>::isValue(tmp))
					nv = VValue<std::string>::make(XLL::OPERValue<std::string>::get(tmp));
				else if (XLL::OPERValue<bool>::isValue(tmp))
					nv = VValue<bool>::make(XLL::OPERValue<bool>::get(tmp));
				return nv;
			}
			Variant nv = newVariant(static_cast<unsigned int>(rows), static_cast<unsigned int>(cols));
			Variant nv_element;
			for (size_t row = 0; row < rows; ++row) {
				for (size_t col = 0; col < cols; ++col) {
					XLL::OPER* tmp = XLL::OPERGet::matrixCell(xl, row, col);
					if (XLL::OPERValue<double>::isValue(tmp))
						nv_element = VValue<double>::make(XLL::OPERValue<double>::get(tmp));
					else if (XLL::OPERValue<int>::isValue(tmp))
						nv_element = VValue<int>::make(XLL::OPERValue<int>::get(tmp));
					else if (XLL::OPERValue<std::string>::isValue(tmp))
						nv_element = VValue<std::string>::make(XLL::OPERValue<std::string>::get(tmp));
					else if (XLL::OPERValue<bool>::isValue(tmp))
						nv_element = VValue<bool>::make(XLL::OPERValue<bool>::get(tmp));
					else
						nv_element = newVariant();
					setElement(nv, nv_element, row, col);
				}
			}
			return nv;
		}
		throw VariantException("OPER Variant conversion failed!");
	}

	void VClass::setOPER(XLL::OPER* xl, const Variant& va) {
		XLL::OPERValue<std::string>::make(xl, "");

		if (VValue<double>::isValue(va))
			XLL::OPERValue<double>::make(xl, VValue<double>::get(va));
		if (VValue<int>::isValue(va))
			XLL::OPERValue<int>::make(xl, VValue<int>::get(va));
		if (VValue<bool>::isValue(va))
			XLL::OPERValue<bool>::make(xl, VValue<bool>::get(va));
		if (VValue<std::string>::isValue(va))
			XLL::OPERValue<std::string>::make(xl, VValue<std::string>::get(va));

		if (isVector(va) || isMatrix(va)) {
			size_t va_rows = rows(va), va_cols = cols(va);

			std::vector<unsigned int> oper_start_row(va_rows, 0), oper_row(va_rows, 0),
				oper_start_col(va_cols, 0), oper_col(va_cols, 0);
			for (size_t row = 0; row < va_rows; ++row) {
				for (size_t col = 0; col < va_cols; ++col) {
					Variant nv = getElement(va, row, col);
					if (isMatrix(nv) || isVector(nv)) {
						XLL::OPER element;
						setOPER(&element, nv);
						oper_row[row] = std::max<unsigned int>(oper_row[row],
							std::max<unsigned int>(1, static_cast<unsigned int>(XLL::OPERGet::rows(&element))));
						oper_col[col] = std::max<unsigned int>(oper_col[col],
							std::max<unsigned int>(1, static_cast<unsigned int>(XLL::OPERGet::cols(&element))));
						XLL::OPERGet::clear(&element);
					} else {
						oper_row[row] = std::max<unsigned int>(oper_row[row], 1);
						oper_col[col] = std::max<unsigned int>(oper_col[col], 1);
					}
				}
			}
			unsigned int oper_rows = 0, oper_cols = 0;
			for (size_t row = 0; row < va_rows; ++row) {
				oper_start_row[row] = oper_rows;
				oper_rows += oper_row[row];
			}
			for (size_t col = 0; col < va_cols; ++col) {
				oper_start_col[col] = oper_cols;
				oper_cols += oper_col[col];
			}

			if (oper_rows * oper_cols > 25000000)
				throw VariantException("Variant too big for OPER conversion!");

			XLL::OPERGet::resize(xl, oper_rows, oper_cols);
			for (unsigned int oper_row = 0; oper_row < oper_rows; ++oper_row) {
				for (unsigned int oper_col = 0; oper_col < oper_cols; ++oper_col) {
					XLL::OPERValue<std::string>::make(XLL::OPERGet::matrixCell(xl, oper_row, oper_col), "");
				}
			}
			for (size_t row = 0; row < va_rows; ++row) {
				for (size_t col = 0; col < va_cols; ++col) {
					Variant nv = getElement(va, row, col);
					XLL::OPER element;
					setOPER(&element, nv);

					size_t rows = (XLL::OPERGet::isMatrix(&element) ? XLL::OPERGet::rows(&element) : 1);
					size_t cols = (XLL::OPERGet::isMatrix(&element) ? XLL::OPERGet::cols(&element) : 1);
					for (size_t oper_row = 0; oper_row < rows; ++oper_row) {
						for (size_t oper_col = 0; oper_col < cols; ++oper_col) {
							XLL::OPER* xl_element = XLL::OPERGet::matrixCell(xl, oper_start_row[row] + oper_row, oper_start_col[col] + oper_col);
							if (XLL::OPERValue<double>::isValue(&element))
								XLL::OPERValue<double>::make(xl_element, XLL::OPERValue<double>::get(&element));
							if (XLL::OPERValue<int>::isValue(&element))
								XLL::OPERValue<int>::make(xl_element, XLL::OPERValue<int>::get(&element));
							if (XLL::OPERValue<bool>::isValue(&element))
								XLL::OPERValue<bool>::make(xl_element, XLL::OPERValue<bool>::get(&element));
							if (XLL::OPERValue<std::string>::isValue(&element))
								XLL::OPERValue<std::string>::make(xl_element, XLL::OPERValue<std::string>::get(&element));
							if (XLL::OPERGet::isVector(&element) || XLL::OPERGet::isMatrix(&element)) {
								XLL::OPER* el_element = XLL::OPERGet::matrixCell(&element, oper_row, oper_col);
								if (XLL::OPERValue<double>::isValue(el_element))
									XLL::OPERValue<double>::make(xl_element, XLL::OPERValue<double>::get(el_element));
								if (XLL::OPERValue<int>::isValue(el_element))
									XLL::OPERValue<int>::make(xl_element, XLL::OPERValue<int>::get(el_element));
								if (XLL::OPERValue<bool>::isValue(el_element))
									XLL::OPERValue<bool>::make(xl_element, XLL::OPERValue<bool>::get(el_element));
								if (XLL::OPERValue<std::string>::isValue(el_element))
									XLL::OPERValue<std::string>::make(xl_element, XLL::OPERValue<std::string>::get(el_element));
							}
						}
					}
					XLL::OPERGet::clear(&element);
				}
			}
		}
	}

	Variant VClass::getVARIANT(const VARIANT& va) {
		Variant va_out;
		switch (va.vt) {
			case VT_NULL:
			case VT_EMPTY:
				va_out = Variant();
				break;
			case VT_R8:
				va_out = Variant(XLL::VValue<double>::get(va));
				break;
			case VT_I2:
				va_out = Variant(XLL::VValue<int>::get(va));
				break;
			case VT_I4:
				va_out = Variant(static_cast<long>(XLL::VValue<int>::get(va)));
				break;
			case VT_BSTR:
				va_out = Variant(XLL::VValue<std::string>::get(va));
				break;
			case VT_BOOL:
				va_out = Variant(XLL::VValue<bool>::get(va));
				break;
			case (VT_ARRAY | VT_VARIANT): {
				size_t rows = XLL::VClass::rows(va);
				size_t cols = XLL::VClass::cols(va);

				va_out = newVariant(rows, cols);
				for (size_t i = 0; i < rows; ++i) {
					for (size_t j = 0; j < cols; ++j) {
						setElement(va_out, getVARIANT(XLL::VClass::getElement(va, i, j)), i, j);
					}
				}
				break;
			}
			default:
				break;
		}
		return va_out;
	}

	void VClass::setVARIANT(VARIANT& va, const Variant& va_in) {
		XLL::VClass::clear(va);
		switch (va_in.type()) {
			case VariantType::Empty:
			case VariantType::Unknown:
				va.vt = VT_EMPTY;
				break;
			case VariantType::Double:
				va.vt = VT_R8;
				va.dblVal = VValue<double>::get(va_in);
				break;
			case VariantType::Integer:
				va.vt = VT_I2;
				va.iVal = VValue<int>::get(va_in);
				break;
			case VariantType::Long:
				va.vt = VT_I4;
				va.lVal = VValue<long>::get(va_in);
				break;
			case VariantType::String:
				va.vt = VT_BSTR;
				va.bstrVal = XLL::s2b(VValue<std::string>::get(va_in));
				break;
			case VariantType::Bool:
				va.vt = VT_BOOL;
				va.boolVal = VValue<bool>::get(va_in);
				break;
			case VariantType::Variant_: {
				size_t rows = VClass::rows(va_in);
				size_t cols = VClass::cols(va_in);

				va = XLL::VClass::newVARIANT(rows, cols);
				for (size_t i = 0; i < rows; ++i) {
					for (size_t j = 0; j < cols; ++j) {
						VARIANT va_element;
						setVARIANT(va_element, getElement(va_in, i, j));
						XLL::VClass::setElement(va, va_element, i, j);
					}
				}
				break;
			}
			default:
				break;
		}
	}

#endif

}
