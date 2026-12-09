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


#ifndef VARIANTUTILS_ 
#define VARIANTUTILS_ 

#if defined(_WIN64) && defined(_XL)

#include <string>
#include <vector>
#include <typeinfo>
#include <exception>

#include "src/Data/ExcelLink/OperType.h"


namespace XLL {

	const long variant_start = 1;

	// String conversions
	std::string b2s(const std::wstring& str);
	BSTR s2b(const std::string& str);

	// ***********************************************************************************************//

	class VARIANTException : public std::exception 
	{
	private:
		std::string message;
	public:
		VARIANTException(const char *msg) : message(msg) {};
		virtual ~VARIANTException() throw();
		virtual const char *what() const throw() { return message.c_str(); }
	};

	// ***********************************************************************************************//

	class VClass {
	public:
		
		static void clear(VARIANT& variant);			//! Resets VARIANT and deletes arrays and strings
		static bool isError(const VARIANT& variant);	//! Checks whether this VARIANT is an error
		static bool isEmpty(const VARIANT& variant);	//! Checks whether this VARIANT is empty
		static bool isScalar(const VARIANT& variant);	//! Checks whether this VARIANT is a scalar
		static bool isVector(const VARIANT& variant);	//! Checks whether this VARIANT is a vector
		static bool isMatrix(const VARIANT& variant);	//! Checks whether this VARIANT is a matrix

		// Internals
		static VARIANT newVARIANT();
		static VARIANT newVARIANT(const size_t cols, const size_t rows);
		static size_t rows(const VARIANT& variant);
		static size_t cols(const VARIANT& variant);
		static VARIANT getElement(const VARIANT& variant, const size_t row, const size_t col);
		static void setElement(VARIANT& variant, const VARIANT& value, const size_t row, const size_t col);
		static void transpose(VARIANT& variant);	

	};

	// ***********************************************************************************************//

	template<typename T>
	class VValue {
	public:
		static bool isValue(const VARIANT& variant) { return false; }
		static T get(const VARIANT& variant) { return T(); }
		static VARIANT make(const T& value) { 
			return VClass::newVARIANT();
		}
	};

	template<typename T>
	class VVector {
	public:
		static std::vector<T> get(const VARIANT& variant);
		static VARIANT make(const std::vector<T>& value);
	};

	template<typename T>
	class VMatrix {
	public:
		static std::vector<std::vector<T> > get(const VARIANT& variant);
		static VARIANT make(const std::vector<std::vector<T> >& value);
	};

	// ***********************************************************************************************//

	// --- VValue<> specialisation on: double
	template<> class VValue<double> 
	{
	public:
		static bool isValue(const VARIANT& variant)
		{
			switch(variant.vt) {
				case VT_R8:
					return true;
				default:
					return false;
			}
		}

		static double get(const VARIANT& variant)
		{
			switch(variant.vt) {
				case VT_R8:
					return variant.dblVal;
				case VT_I2:
					return static_cast<double>(variant.iVal);
				case VT_I4:
					return static_cast<double>(variant.lVal);
				default:
					return 0;
			}
		}

		static VARIANT make(const double value)
		{
			VARIANT va = VClass::newVARIANT();
			va.vt = VT_R8;
			va.dblVal = value;
			return va;
		}
	};

	// --- VValue<> specialisation on: std::string
	template<> class VValue<std::string> 
	{
	public:
		static bool isValue(const VARIANT& variant)
		{
			switch(variant.vt) {
				case VT_BSTR:
					return true;
				default:
					return false;
			}
		}

		static std::string get(const VARIANT& variant)
		{
			switch(variant.vt) {
				case VT_BSTR:
					return b2s(variant.bstrVal);
				default:
					return "";
			}
		}

		static VARIANT make(const std::string& value)
		{
			VARIANT va = VClass::newVARIANT();
			va.vt = VT_BSTR;
			va.bstrVal = s2b(value);
			return va;
		}
	};

	// --- VValue<> specialisation on: int
	template<> class VValue<int> 
	{
	public:
		static bool isValue(const VARIANT& variant)
		{
			switch(variant.vt) {
				case VT_I2:
				case VT_I4:
					return true;
				default:
					return false;
			}
		}

		static int get(const VARIANT& variant)
		{
			switch(variant.vt) {
				case VT_R8:
					return static_cast<int>(variant.dblVal);
				case VT_I2:
					return variant.iVal;
				case VT_I4:
					return static_cast<int>(variant.lVal);
				default:
					return 0;
			}
		}

		static VARIANT make(const int value)
		{
			VARIANT va = VClass::newVARIANT();
			va.vt = VT_I4;
			va.lVal = value;
			return va;
		}
	};

	// --- VValue<> specialisation on: bool
	template<> class VValue<bool> 
	{
	public:
		static bool isValue(const VARIANT& variant)
		{
			switch(variant.vt) {
				case VT_BOOL:
					return true;
				default:
					return false;
			}
		}

		static bool get(const VARIANT& variant)
		{
			switch(variant.vt) {
				case VT_BOOL:
					return (variant.boolVal != 0);
				case VT_R8:
					return (variant.dblVal != 0);
				case VT_I2:
					return (variant.iVal != 0);
				case VT_I4:
					return (variant.lVal != 0);
				case VT_BSTR:
					return ((variant.bstrVal == L"TRUE") || (variant.bstrVal == L"True") || (variant.bstrVal == L"true"));
				default:
					return false;
			}
		}

		static VARIANT make(const bool value)
		{
			VARIANT va = VClass::newVARIANT();
			va.vt = VT_BOOL;
			va.boolVal = value;
			return va;
		}
	};

	// --- VVector<> implementation
	template<typename T> std::vector<T> VVector<T>::get(const VARIANT& variant)
	{
		std::vector<T> result;
		if (VClass::isVector(variant)){
		
			size_t rows = VClass::rows(variant);
			size_t cols = VClass::cols(variant);
			size_t size = (rows == 1 ? cols : rows);
			result.resize(size);
			if (rows > 1 && cols > 1) cols = 1;

			for(size_t i=0; i<rows; ++i){
				for(size_t j=0; j<cols; ++j){
					VARIANT element = VClass::getElement(variant, i, j);
					result[std::max<size_t>(i,j)] = VValue<T>::get(element);
				}
			}
		}else if (VClass::isScalar(variant) && !(VClass::isEmpty(variant) || VClass::isError(variant))){
			// it's not a vector, maybe it is a one-cell vector (a simple value then).
			result.push_back(VValue<T>::get(variant));
		}
		return result;
	}

	template<typename T> VARIANT VVector<T>::make(const std::vector<T>& value)
	{
		if (value.size() == 0){
			return VClass::newVARIANT();
		}else{
			VARIANT variant = VClass::newVARIANT(1, value.size());
			for(size_t i=0; i<value.size(); ++i){
				VARIANT element = VValue<T>::make(value[i]);
				VClass::setElement(variant, element, 0, i);
			}
			return variant;
		}
	}

	// --- VVectorVector<> implementation
	template<typename T> std::vector<std::vector<T> > VMatrix<T>::get(const VARIANT& variant)
	{
		std::vector<std::vector<T> > result;
		if (VClass::isVector(variant) || VClass::isMatrix(variant)){

			size_t rows = VClass::rows(variant);
			size_t cols = VClass::cols(variant);
			result = std::vector<std::vector<T> >(rows, std::vector<T>(cols, T()));

			for(size_t i=0; i<rows; ++i){
				for(size_t j=0; j<cols; ++j){
					VARIANT element = VClass::getElement(variant, i, j);
					result[i][j] = VValue<T>::get(element);
				}
			}
		}else if (VClass::isScalar(variant) && !(VClass::isEmpty(variant) || VClass::isError(variant))){
			// it's not a vector, maybe it is a one-cell vector (a simple value then).
			result.push_back(std::vector<T>());
			result[0].push_back(VValue<T>::get(variant));
		}
		return result;
	}

	template<typename T> VARIANT VMatrix<T>::make(const std::vector<std::vector<T> >& value)
	{
		if (value.size() == 0){
			return VClass::newVARIANT();
		}else{
			size_t rows = value.size();
			size_t cols = 0;
			for(size_t i=0; i<rows; ++i) if (value[i].size() > cols) cols = value[i].size();

			VARIANT variant = VClass::newVARIANT(rows, cols);
			for(size_t i=0; i<rows; ++i){
				for(size_t j=0; j<value[i].size(); ++j){
					VARIANT element = VValue<T>::make(value[i][j]);
					VClass::setElement(variant, element, i, j);
				}
			}
			return variant;
		}
	}

}

#endif // _WINDOWS
#endif // VARIANTUTILS_
