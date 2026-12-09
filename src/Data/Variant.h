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

#ifndef VARIANT___
#define VARIANT___

#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <iomanip>
#include <map>
#include <list>
#include <variant>
#include <type_traits>

#include "src/Utilities/Definitions.h"
#include "src/Utilities/Exception.h"

#if defined(_WIN64) && defined(_XL)
#include "src/Data/ExcelLink/OperUtils.h"
#include "src/Data/ExcelLink/VariantUtils.h"
#endif


namespace DTA {

	struct Empty {
		bool operator==(const Empty&) const { return true; }
	};
	struct Error {
		std::string message;
		bool operator==(const Error& other) const { return message == other.message; }
	};

	class Variant;
	using VariantArray = QuantLib::ext::shared_ptr<std::vector<std::vector<Variant>>>;
	using VariantValue = std::variant<Empty, int, long, double, bool, std::string, VariantArray, Error>;

	enum class VariantType {
		Empty = 0,
		Integer = 2,
		Long = 4,
		Double = 8,
		String = 16,
		Bool = 32,
		Variant_ = 64,
		Error = 128,
		Unknown = 256,
	};

	inline std::string typeString(const VariantType vtype) {
		switch (vtype) {
			case VariantType::Empty:
				return "EMPTY";
			case VariantType::Integer:
				return "INTEGER";
			case VariantType::Long:
				return "LONG";
			case VariantType::Double:
				return "DOUBLE";
			case VariantType::String:
				return "STRING";
			case VariantType::Bool:
				return "BOOL";
			case VariantType::Variant_:
				return "VARIANT";
			case VariantType::Error:
				return "ERROR";
			default:
				OI_THROW("error: unknown type!");
		}
	}

	class Variant {
	public:
		VariantValue value;

		Variant() : value(Empty{}) {}

		Variant(int ival) : value(ival) {}
		Variant(long lval) : value(lval) {}
		Variant(double dval) : value(dval) {}
		Variant(bool bval) : value(bval) {}
		Variant(const std::string& sval) : value(sval) {}
		Variant(const char* sval) : value(std::string(sval)) {}
		Variant(size_t rows, size_t cols)
			: value(QuantLib::ext::make_shared<std::vector<std::vector<Variant>>>(
				rows, std::vector<Variant>(cols))) {}

		VariantType type() const {
			return static_cast<VariantType>(
				std::visit([](auto&& arg) -> int {
					using T = std::decay_t<decltype(arg)>;
					if constexpr (std::is_same_v<T, Empty>) return 0;
					else if constexpr (std::is_same_v<T, int>) return 2;
					else if constexpr (std::is_same_v<T, long>) return 4;
					else if constexpr (std::is_same_v<T, double>) return 8;
					else if constexpr (std::is_same_v<T, std::string>) return 16;
					else if constexpr (std::is_same_v<T, bool>) return 32;
					else if constexpr (std::is_same_v<T, VariantArray>) return 64;
					else if constexpr (std::is_same_v<T, Error>) return 128;
					else return 256;
				}, value)
			);
		}

		bool operator==(const Variant& other) const {
			return value == other.value;
		}

		std::string typeString() const {
			return DTA::typeString(type());
		}

		void serialiseXML(std::list<std::string>& serialisation, std::string indent = std::string()) const;
		void serialiseCPP(std::list<std::string>& serialisation, std::string v = std::string()) const;
		static Variant deserialiseXML(const std::list<std::string>& serialisation);
	};

	class VariantException : public std::exception {
	private:
		std::string message;
	public:
		VariantException(const char *msg) : message(msg) {}
		virtual ~VariantException() throw();
		virtual const char *what() const throw() { return message.c_str(); }
	};

	class VClass {
	public:
		static void clear(Variant& variant);
		static bool isError(const Variant& variant);
		static bool isEmpty(const Variant& variant);
		static bool isScalar(const Variant& variant);
		static bool isNumber(const Variant& variant);
		static bool isVector(const Variant& variant);
		static bool isMatrix(const Variant& variant);
		static bool isSingleTypeVector(const Variant& variant, std::string& message);
		static bool isSingleTypeMatrix(const Variant& variant, std::string& message);

		static Variant newVariant();
		static Variant newVariant(const size_t rows, const size_t cols);
		static size_t rows(const Variant& variant);
		static size_t cols(const Variant& variant);
		static Variant getElement(const Variant& variant, const size_t row, const size_t col);
		static std::vector<Variant> getRow(const Variant& variant, const size_t row);
		static std::vector<Variant> getColumn(const Variant& variant, const size_t col);
		static void setElement(Variant& variant, const Variant& value, const size_t row, const size_t col);
		static void transpose(Variant& variant);

#if defined(_WIN64) && defined(_XL)
		static Variant getOPER(const XLL::OPER* xl);
		static void setOPER(XLL::OPER* xl, const Variant& va);
		static Variant getVARIANT(const VARIANT& va);
		static void setVARIANT(VARIANT& va, const Variant& va_in);
#endif
	};

	template<typename T>
	class VValue {
	public:
		static bool isValue(const Variant& variant) {
			if constexpr (std::is_same_v<T, int>) {
				auto t = variant.type();
				return t == VariantType::Integer || t == VariantType::Long;
			} else {
				return std::holds_alternative<T>(variant.value);
			}
		}

		static T get(const Variant& variant) {
			return std::visit([](auto&& arg) -> T {
				using V = std::decay_t<decltype(arg)>;

				if constexpr (std::is_same_v<V, T>) {
					return arg;
				}
				else if constexpr (std::is_arithmetic_v<T> && std::is_arithmetic_v<V>) {
					return static_cast<T>(arg);
				}
				else if constexpr (std::is_same_v<T, std::string>) {
					if constexpr (std::is_same_v<V, std::string>) {
						return arg;
					}
					else if constexpr (std::is_same_v<V, bool>) {
						return arg ? "TRUE" : "FALSE";
					}
					else if constexpr (std::is_same_v<V, double>) {
						std::ostringstream str;
						str.setf(std::ios_base::fixed, std::ios_base::floatfield);
						str << std::setprecision(16) << arg;
						return str.str();
					}
					else if constexpr (std::is_arithmetic_v<V>) {
						return std::to_string(arg);
					}
					else if constexpr (std::is_same_v<V, Error>) {
						return arg.message;
					}
					else {
						return "";
					}
				}
				else if constexpr (std::is_same_v<T, bool>) {
					if constexpr (std::is_same_v<V, bool>) {
						return arg;
					}
					else if constexpr (std::is_arithmetic_v<V>) {
						return arg != 0;
					}
					else if constexpr (std::is_same_v<V, std::string>) {
						return (arg == "TRUE") || (arg == "True") || (arg == "true");
					}
					else {
						return false;
					}
				}
				else {
					return T{};
				}
			}, variant.value);
		}

		static Variant make(const T& value) {
			if constexpr (std::is_same_v<T, int>) {
				return Variant(static_cast<long>(value));
			} else {
				return Variant(value);
			}
		}
	};

	template<typename T>
	class VVector {
	public:
		static std::vector<T> get(const Variant& variant, const bool ignoreEmpty = false);
		static Variant make(const std::vector<T>& value);
	};

	template<typename T>
	class VMatrix {
	public:
		static std::vector<std::vector<T>> get(const Variant& variant);
		static Variant make(const std::vector<std::vector<T>>& value);
	};

	template<typename T, typename U>
	class VMap {
	public:
		static std::map<T,U> get(const Variant& variant);
		static Variant make(const std::map<T,U>& value);
	};

	template<typename T>
	std::vector<T> VVector<T>::get(const Variant& variant, const bool ignoreEmpty) {
		std::vector<T> result;
		if (VClass::isVector(variant)) {
			size_t rows = VClass::rows(variant);
			size_t cols = VClass::cols(variant);
			size_t size = (rows == 1 ? cols : rows);

			if (rows > 1 && cols > 1)
				throw VariantException("Error: vector initialised with a matrix!");

			for(size_t i = 0; i < rows; ++i) {
				for(size_t j = 0; j < cols; ++j) {
					Variant element = VClass::getElement(variant, i, j);
					if (!(ignoreEmpty && VClass::isEmpty(element)))
						result.push_back(VValue<T>::get(element));
				}
			}
		} else if (VClass::isScalar(variant) && !(VClass::isEmpty(variant) || VClass::isError(variant))) {
			result.push_back(VValue<T>::get(variant));
		}
		result.shrink_to_fit();
		return result;
	}

	template<typename T>
	Variant VVector<T>::make(const std::vector<T>& value) {
		if (value.size() == 0) {
			return VClass::newVariant();
		} else if (value.size() == 1) {
			return VValue<T>::make(value[0]);
		} else {
			Variant variant = VClass::newVariant(value.size(), 1);
			for(size_t i = 0; i < value.size(); ++i) {
				Variant element = VValue<T>::make(value[i]);
				VClass::setElement(variant, element, i, 0);
			}
			return variant;
		}
	}

	template<typename T>
	std::vector<std::vector<T>> VMatrix<T>::get(const Variant& variant) {
		std::vector<std::vector<T>> result;
		if (VClass::isVector(variant) || VClass::isMatrix(variant)) {
			size_t rows = VClass::rows(variant);
			size_t cols = VClass::cols(variant);
			result = std::vector<std::vector<T>>(rows, std::vector<T>(cols, T()));

			for(size_t i = 0; i < rows; ++i) {
				for(size_t j = 0; j < cols; ++j) {
					Variant element = VClass::getElement(variant, i, j);
					result[i][j] = VValue<T>::get(element);
				}
			}
		} else if (VClass::isScalar(variant) && !(VClass::isEmpty(variant) || VClass::isError(variant))) {
			result.push_back(std::vector<T>());
			result[0].push_back(VValue<T>::get(variant));
		}
		return result;
	}

	template<typename T>
	Variant VMatrix<T>::make(const std::vector<std::vector<T>>& value) {
		if (value.size() == 0) {
			return VClass::newVariant();
		} else {
			size_t rows = value.size();
			size_t cols = 0;
			for(size_t i = 0; i < rows; ++i)
				if (value[i].size() > cols)
					cols = value[i].size();

			Variant variant = VClass::newVariant(rows, cols);
			for(size_t i = 0; i < rows; ++i) {
				for(size_t j = 0; j < value[i].size(); ++j) {
					Variant element = VValue<T>::make(value[i][j]);
					VClass::setElement(variant, element, i, j);
				}
			}
			return variant;
		}
	}

	template<typename T, typename U>
	std::map<T,U> VMap<T,U>::get(const Variant& variant) {
		std::map<T,U> result;
		if (VClass::isMatrix(variant)) {
			size_t rows = VClass::rows(variant);
			size_t columns = VClass::cols(variant);

			if (rows != 2 && columns != 2)
				OI_THROW("matrix passed is neither of dimension 2xn nor nx2!");

			bool rowWise;
			if (rows == 2 && columns == 2) {
				if (VValue<T>::isValue(VClass::getElement(variant, 0, 1)))
					rowWise = true;
				else
					rowWise = false;
			} else {
				rowWise = rows == 2;
			}

			if (rowWise) {
				for(size_t i = 0; i < columns; ++i) {
					if (!VValue<T>::isValue(VClass::getElement(variant, 0, i)))
						OI_THROW("Error: type mismatch in column " + std::to_string(i) + " on element " +
							VValue<std::string>::get(VClass::getElement(variant, 0, i)));
					if (!VValue<U>::isValue(VClass::getElement(variant, 1, i)))
						OI_THROW("Error: type mismatch in column " + std::to_string(i) + " on element " +
							VValue<std::string>::get(VClass::getElement(variant, 1, i)));
					result[VValue<T>::get(VClass::getElement(variant, 0, i))] =
						VValue<U>::get(VClass::getElement(variant, 1, i));
				}
			} else {
				for(size_t i = 0; i < rows; ++i) {
					if (!VValue<T>::isValue(VClass::getElement(variant, i, 0)))
						OI_THROW("Error: type mismatch in row " + std::to_string(i) + " on element " +
							VValue<std::string>::get(VClass::getElement(variant, i, 0)));
					if (!VValue<U>::isValue(VClass::getElement(variant, i, 1)))
						OI_THROW("Error: type mismatch in row " + std::to_string(i) + " on element " +
							VValue<std::string>::get(VClass::getElement(variant, i, 1)));
					result[VValue<T>::get(VClass::getElement(variant, i, 0))] =
						VValue<U>::get(VClass::getElement(variant, i, 1));
				}
			}
		}
		return result;
	}

	template<typename T, typename U>
	Variant VMap<T,U>::make(const std::map<T,U>& value) {
		if (value.empty()) {
			return VClass::newVariant();
		} else {
			size_t rows = value.size();
			Variant variant = VClass::newVariant(rows, 2);
			for(auto mapIt = value.begin(); mapIt != value.end(); ++mapIt) {
				const size_t index = std::distance(value.begin(), mapIt);
				Variant key = VValue<T>::make(mapIt->first);
				VClass::setElement(variant, key, index, 0);
				Variant val = VValue<U>::make(mapIt->second);
				VClass::setElement(variant, val, index, 1);
			}
			return variant;
		}
	}
}

#endif // VARIANT___
