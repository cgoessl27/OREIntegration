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

#ifndef __SEXP_UTILS_ 
#define __SEXP_UTILS_ 

#include <string>
#include <vector>
#include <typeinfo>
#include <exception>


#include "R.h"
#include "Rinternals.h"
#undef Realloc
#undef Free


namespace DTA {
	class Variant;
	class Specification;
}

namespace SBR {

	// ***********************************************************************************************//

	class SEXPException : public std::exception 
	{
	private:
		std::string message;
	public:
		SEXPException(const char *msg) : message(msg) {};
		virtual ~SEXPException() throw();
		virtual const char *what() const throw() { return message.c_str(); }
	};

	// ***********************************************************************************************//

	class SClass {
	public:
		
		static void clear(SEXP& sexp);			//! Resets SEXP and deletes arrays and strings
		static bool isError(const SEXP& sexp);	//! Checks whether this SEXP is an error
		static bool isEmpty(const SEXP& sexp);	//! Checks whether this SEXP is empty
		static bool isScalar(const SEXP& sexp);	//! Checks whether this SEXP is a scalar
		static bool isGeneral(const SEXP& sexp);//! Checks whether this SEXP is a general vector or list
		static bool isVector(const SEXP& sexp);	//! Checks whether this SEXP is a vector
		static bool isMatrix(const SEXP& sexp);	//! Checks whether this SEXP is a matrix

		// Conversions
		static DTA::Variant getSEXP(const SEXP& sexp);
		static void setSEXP(SEXP& sexp, const DTA::Variant& va);
		static DTA::Specification Specification(const SEXP& sexp);

	};

	// ***********************************************************************************************//

	template<typename T>
	class SValue {
	public:
		static bool isValue(const SEXP& sexp) { return false; }
		static T get(const SEXP& sexp) { return T(); }
		static SEXP make(const T& value = T()) { return R_NilValue; }
	};

	template<typename T>
	class SVector {
	public:
		static std::vector<T> get(const SEXP& sexp);
		static SEXP make(const std::vector<T>& value);
		static SEXP make(size_t length, const T& value = T());
	private:
		static SEXP make_(size_t length);
		static T get_(const SEXP& sexp, size_t row);
		static void set_(SEXP& sexp, const T& value, size_t row);
	};

	template<typename T>
	class SMatrix {
	public:
		static std::vector<std::vector<T> > get(const SEXP& sexp);
		static SEXP make(const std::vector<std::vector<T> >& value);
		static SEXP make(size_t rows, size_t cols, const T& value = T());
	private:
		static SEXP make_(size_t rows, size_t cols);
		static T get_(const SEXP& sexp, size_t row, size_t col);
		static void set_(SEXP& sexp, const T& value, size_t row, size_t col);
	};

	// ***********************************************************************************************//

	// --- SValue<> specialisation on: bool
	template<> class SValue<bool>
	{
	public:
		static bool isValue(const SEXP& sexp)		{ return Rf_isLogical(sexp); }
		static bool get(const SEXP& sexp)			{ return Rf_asLogical(sexp); }
		static SEXP make(const bool value = false)	{ return Rf_ScalarLogical(value); }
	};

	// --- SValue<> specialisation on: int
	template<> class SValue<int>
	{
	public:
		static bool isValue(const SEXP& sexp)	{ return Rf_isInteger(sexp); }
		static int get(const SEXP& sexp)		{ return Rf_asInteger(sexp); }
		static SEXP make(const int value = 0)	{ return Rf_ScalarInteger(value); }
	};

	// --- SValue<> specialisation on: double
	template<> class SValue<double> 
	{
	public:
		static bool isValue(const SEXP& sexp)		{ return Rf_isReal(sexp);		}
		static double get(const SEXP& sexp)			{ return Rf_asReal(sexp);		}
		static SEXP make(const double value = 0)	{ return Rf_ScalarReal(value);  }
	};

	// --- SValue<> specialisation on: std::string
	template<> class SValue<std::string> 
	{
	public:
		static bool isValue(const SEXP& sexp)						{ return Rf_isString(sexp);				}
		static std::string get(const SEXP& sexp, size_t pos = 0)	{ return (TYPEOF(sexp) == CHARSXP ? CHAR(sexp) : CHAR(STRING_ELT(sexp, 0)));	}
		static SEXP make(const std::string& value = std::string()) { return Rf_mkString(value.c_str()); }
		static SEXP make__(const std::string& value = std::string()) { return Rf_mkChar(value.c_str()); }
	};

	// --- SVector<> implementation
	template<typename T> std::vector<T> SVector<T>::get(const SEXP& sexp)
	{
		std::vector<T> result;
		if (SClass::isVector(sexp)) {
			size_t length = static_cast<size_t>(Rf_length(sexp));
			result.reserve(length);
			for (size_t i = 0; i < length; ++i) {
				result.push_back(SVector<T>::get_(sexp, i));
			}
		}
		else if (SClass::isScalar(sexp) && !(SClass::isEmpty(sexp) || SClass::isError(sexp))) {
			// it's not a vector, maybe it is a one-cell vector (a simple value then).
			result.push_back(SValue<T>::get(sexp));
		}
		return result;
	}
	
	template<typename T> SEXP SVector<T>::make(const std::vector<T>& value)
	{
		if (value.size() == 0){
			return R_NilValue;
		}else if (value.size() == 1){
			return SValue<T>::make(value[0]);
		}else{
			SEXP sexp = PROTECT(SVector<T>::make_(value.size()));
			for(size_t i=0; i<value.size(); ++i){
				SVector<T>::set_(sexp, value[i], i);
			}
			UNPROTECT(1);
			return sexp;
		}
	}

	template<typename T> SEXP SVector<T>::make(size_t length, const T& value)
	{
		SEXP result = PROTECT(SVector<T>::make_(length));
		for (size_t i = 0; i<length; ++i) {
			SVector<T>::set_(result, value, i);
		}
		UNPROTECT(1);
		return result;
	}

	// --- SVector<T>::make_(size_t length) and specialisations
	template<typename T> SEXP SVector<T>::make_(size_t length) { 
		return Rf_allocVector(NILSXP, length); 
	}
	template<> inline SEXP SVector<bool>::make_(size_t length) { return Rf_allocVector(INTSXP, length); }
	template<> inline SEXP SVector<int>::make_(size_t length) { return Rf_allocVector(INTSXP, length); }
	template<> inline SEXP SVector<double>::make_(size_t length) { return Rf_allocVector(REALSXP, length); }
	template<> inline SEXP SVector<std::string>::make_(size_t length) { return Rf_allocVector(STRSXP, length); }

	// --- SVector<T>::get_(const SEXP& sexp, size_t row) and specialisations
	template<typename T> T SVector<T>::get_(const SEXP& sexp, size_t row) {
		throw SEXPException("Get not implemented for type!"); /* " + std::string(typeid(T()).name()) + "*/
		return T();
	}
	template<> inline bool SVector<bool>::get_(const SEXP& sexp, size_t row) { return LOGICAL(sexp)[row]; }
	template<> inline int SVector<int>::get_(const SEXP& sexp, size_t row) { return INTEGER(sexp)[row]; }
	template<> inline double SVector<double>::get_(const SEXP& sexp, size_t row) { return REAL(sexp)[row]; }
	template<> inline std::string SVector<std::string>::get_(const SEXP& sexp, size_t row) { return CHAR(STRING_ELT(sexp, row)); }

	// --- SVector<T>::set_(SEXP& sexp, const T& value, size_t row) and specialisations
	template<typename T> void SVector<T>::set_(SEXP& sexp, const T& value, size_t row) {
		throw SEXPException("Set not implemented for type!");
	}
	template<> inline void SVector<bool>::set_(SEXP& sexp, const bool& value, size_t row) { LOGICAL(sexp)[row] = value; }
	template<> inline void SVector<int>::set_(SEXP& sexp, const int& value, size_t row) { INTEGER(sexp)[row] = value; }
	template<> inline void SVector<double>::set_(SEXP& sexp, const double& value, size_t row) { REAL(sexp)[row] = value; }
	template<> inline void SVector<std::string>::set_(SEXP& sexp, const std::string& value, size_t row) { SET_STRING_ELT(sexp, row, SValue<std::string>::make__(value)); }

	// --- SVectorVector<> implementation
	template<typename T> std::vector<std::vector<T> > SMatrix<T>::get(const SEXP& sexp)
	{
		std::vector<std::vector<T> > result;
		if (SClass::isVector(sexp) || SClass::isMatrix(sexp)) {
			size_t rows = Rf_nrows(sexp);
			size_t cols = Rf_ncols(sexp);
			result = std::vector<std::vector<T> >(rows, std::vector<T>(cols, T()));
			for (size_t i = 0; i < rows; ++i) {
				std::vector<T>& r = result[i];
				for (size_t j = 0; j < cols; ++j) {
					r[j] = SMatrix<T>::get_(sexp, i, j);
				}
			}
		}
		else if (SClass::isScalar(sexp) && !(SClass::isEmpty(sexp) || SClass::isError(sexp))) {
			// it's not a vector, maybe it is a one-cell vector (a simple value then).
			result[0][0] = SValue<T>::get(sexp);
		}
		return result;
	}

	template<typename T> SEXP SMatrix<T>::make(const std::vector<std::vector<T> >& value)
	{
		if (value.size() == 0){
			return R_NilValue;
		}else{
			size_t rows = value.size();
			size_t cols = 0;
			for(size_t i=0; i<rows; ++i) if (value[i].size() > cols) cols = value[i].size();

			SEXP sexp = PROTECT(SMatrix<T>::make_(rows, cols));
			for(size_t i=0; i<rows; ++i){
				for(size_t j=0; j<value[i].size(); ++j){
					SMatrix<T>::set_(sexp, value[i][j], i, j);
				}
			}
			UNPROTECT(1);
			return sexp;
		}
	}

	template<typename T> SEXP SMatrix<T>::make(size_t rows, size_t cols, const T& value)
	{ 
		SEXP result = PROTECT(SMatrix<T>::make_(rows, cols));
		for (size_t i = 0; i<rows; ++i) {
			for (size_t j = 0; j < cols; ++j) {
				SMatrix<T>::set_(result, value, i, j);
			}
		}
		UNPROTECT(1);
		return result;
	}

	// --- SMatrix<T>::make_(size_t rows, size_t cols) and specialisations
	template<typename T> SEXP SMatrix<T>::make_(size_t rows, size_t cols) { 
		return Rf_allocMatrix(NILSXP, rows, cols); 
	}
	template<> inline SEXP SMatrix<bool>::make_(size_t rows, size_t cols) { return Rf_allocMatrix(INTSXP, rows, cols); }
	template<> inline SEXP SMatrix<int>::make_(size_t rows, size_t cols) { return Rf_allocMatrix(INTSXP, rows, cols); }
	template<> inline SEXP SMatrix<double>::make_(size_t rows, size_t cols) { return Rf_allocMatrix(REALSXP, rows, cols); }
	template<> inline SEXP SMatrix<std::string>::make_(size_t rows, size_t cols) { return Rf_allocMatrix(STRSXP, rows, cols); }

	// --- SMatrix<T>::get_(const SEXP& sexp, size_t row, size_t col) and specialisations
	template<typename T> T SMatrix<T>::get_(const SEXP& sexp, size_t row, size_t col) {
		throw SEXPException(std::string(std::string("Get not implemented for type ") + std::string(typeid(T()).name()) + std::string("!")).c_str());
		return T();
	}
	template<> inline bool SMatrix<bool>::get_(const SEXP& sexp, size_t row, size_t col) { return LOGICAL(sexp)[row + Rf_nrows(sexp)*col]; }
	template<> inline int SMatrix<int>::get_(const SEXP& sexp, size_t row, size_t col) { return INTEGER(sexp)[row + Rf_nrows(sexp)*col]; }
	template<> inline double SMatrix<double>::get_(const SEXP& sexp, size_t row, size_t col) { return REAL(sexp)[row + Rf_nrows(sexp)*col]; }
	template<> inline std::string SMatrix<std::string>::get_(const SEXP& sexp, size_t row, size_t col) { return CHAR(STRING_ELT(sexp, row + Rf_nrows(sexp)*col)); }

	// --- SMatrix<T>::set_(SEXP& sexp, const T& value, size_t row, size_t col) and specialisations
	template<typename T> void SMatrix<T>::set_(SEXP& sexp, const T& value, size_t row, size_t col) {
		throw SEXPException("Set not implemented for type!");
	}
	template<> inline void SMatrix<bool>::set_(SEXP& sexp, const bool& value, size_t row, size_t col) { LOGICAL(sexp)[row + Rf_nrows(sexp)*col] = value; }
	template<> inline void SMatrix<int>::set_(SEXP& sexp, const int& value, size_t row, size_t col) { INTEGER(sexp)[row + Rf_nrows(sexp)*col] = value; }
	template<> inline void SMatrix<double>::set_(SEXP& sexp, const double& value, size_t row, size_t col) { REAL(sexp)[row + Rf_nrows(sexp)*col] = value; }
	template<> inline void SMatrix<std::string>::set_(SEXP& sexp, const std::string& value, size_t row, size_t col) { SET_STRING_ELT(sexp, row + Rf_nrows(sexp)*col, SValue<std::string>::make__(value)); }

}

#endif // __SEXP_UTILS_
