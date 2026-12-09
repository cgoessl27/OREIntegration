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

#include "src/Data/R/SEXPUtils.h"
#include "src/Data/Specification.h"
#include "src/Data/Variant.h"
#include "src/Utilities/Utilities.h"


namespace SBR {

	SEXPException:: ~SEXPException() throw() {};	// not sure why, but this is necessary for the Linux build

	void SClass::clear(SEXP& sexp)
	{
		sexp = SValue<SEXP>::make();
	}

	bool SClass::isError(const SEXP& sexp)
	{
		return (TYPEOF(sexp) == NILSXP);
	}

	bool SClass::isEmpty(const SEXP& sexp)
	{
		return (TYPEOF(sexp) == NILSXP);
	}

	bool SClass::isScalar(const SEXP& sexp)
	{
		switch (TYPEOF(sexp)) {
		case LGLSXP:
		case INTSXP:
		case REALSXP:
		case CHARSXP:
		case STRSXP:
			return true;
		default:
			return false;
		}
	}

	bool SClass::isGeneral(const SEXP& sexp)
	{
		return TYPEOF(sexp) == VECSXP;
	}

	bool SClass::isVector(const SEXP& sexp)
	{
		return Rf_isVector(sexp);
	}

	bool SClass::isMatrix(const SEXP& sexp)
	{
		return Rf_isMatrix(sexp);
	}

	// ***********************************************************************************************//
	// DTA::Variant interface

	DTA::Variant SClass::getSEXP(const SEXP& sexp)
	{
		DTA::Variant va;
		switch (TYPEOF(sexp)) {
		case NILSXP:
			return DTA::Variant();
			break;
		case LGLSXP:
			if (isMatrix(sexp))
				return DTA::VMatrix<bool>::make(SMatrix<bool>::get(sexp));
			else if (isVector(sexp))	
				return DTA::VVector<bool>::make(SVector<bool>::get(sexp));
			else 
				return DTA::VValue<bool>::make(SValue<bool>::get(sexp));

		case INTSXP:
			if (isMatrix(sexp))
				return DTA::VMatrix<int>::make(SMatrix<int>::get(sexp));
			else if (isVector(sexp))
				return DTA::VVector<int>::make(SVector<int>::get(sexp));
			else
				return DTA::VValue<int>::make(SValue<int>::get(sexp));

		case REALSXP:
			if (isMatrix(sexp))
				return DTA::VMatrix<double>::make(SMatrix<double>::get(sexp));
			else if (isVector(sexp))
				return DTA::VVector<double>::make(SVector<double>::get(sexp));
			else
				return DTA::VValue<double>::make(SValue<double>::get(sexp));

		case CHARSXP:
		case STRSXP:
			if (isMatrix(sexp))
				return DTA::VMatrix<std::string>::make(SMatrix<std::string>::get(sexp));
			else if (isVector(sexp))
				return DTA::VVector<std::string>::make(SVector<std::string>::get(sexp));
			else
				return DTA::VValue<std::string>::make(SValue<std::string>::get(sexp));

		case (VECSXP):
		{
			// Decode generic vector
			// see whether it's a named list or decode into general Variant vector
			SEXP keys;
			bool keysexist = false;
			if (TYPEOF(ATTRIB(sexp)) != NILSXP) {
				keysexist = true;
				keys = Rf_getAttrib(sexp, R_NamesSymbol);
			}
			va = DTA::VClass::newVariant(Rf_length(sexp), (keysexist ? 2 : 1));

			if (keysexist && Rf_length(keys) != Rf_length(sexp))
				throw SEXPException("Unknown SEXP type is not convertible to type variant, huhu, yet!");

			for (size_t i = 0; i<Rf_length(sexp); ++i) {
				if (keysexist)
					DTA::VClass::setElement(va, SClass::getSEXP(STRING_ELT(keys, i)), i, 0);
				DTA::VClass::setElement(va, SClass::getSEXP(VECTOR_ELT(sexp, i)), i, (keysexist ? 1 : 0));
			}

			break;
		}
		default:
			throw SEXPException("SEXP is not convertible to vanilla type variant!");
		}
		return va;
	}

	void SClass::setSEXP(SEXP& sexp, const DTA::Variant& va)
	{
		switch (va.type()) {
		case DTA::VariantType::Empty:
		case DTA::VariantType::Unknown:
			sexp = R_NilValue;
			break;
		case DTA::VariantType::Bool:
			sexp = SValue<bool>::make(DTA::VValue<bool>::get(va));
			break;
		case DTA::VariantType::Integer:
			sexp = SValue<int>::make(DTA::VValue<int>::get(va));
			break;
		case DTA::VariantType::Long:
			sexp = SValue<int>::make(DTA::VValue<long>::get(va));
			break;
		case DTA::VariantType::Double:
			sexp = SValue<double>::make(DTA::VValue<double>::get(va));
			break;
		case DTA::VariantType::String:
			sexp = SValue<std::string>::make(DTA::VValue<std::string>::get(va));
			break;
		case DTA::VariantType::Variant_:
		{
			size_t rows = DTA::VClass::rows(va);
			size_t cols = DTA::VClass::cols(va);

			// check if all elements are of the same type
			bool stype = true;
			auto t = DTA::VClass::getElement(va, 0, 0).type();
			for (size_t i = 0; i < rows; ++i) {
				for (size_t j = 0; j < cols; ++j) {
					if (t != DTA::VClass::getElement(va, i, j).type())
						stype = false;
				}
			}

			if (t != DTA::VariantType::Variant_ && stype) {
				if (DTA::VClass::isVector(va)) {
					switch (t) {
					case DTA::VariantType::Bool:
						sexp = SVector<bool>::make(DTA::VVector<bool>::get(va));
						break;
					case DTA::VariantType::Integer:
						sexp = SVector<int>::make(DTA::VVector<int>::get(va));
						break;
					case DTA::VariantType::Long:
						sexp = SVector<int>::make(DTA::VVector<int>::get(va));
						break;
					case DTA::VariantType::Double:
						sexp = SVector<double>::make(DTA::VVector<double>::get(va));
						break;
					case DTA::VariantType::String:
						sexp = SVector<std::string>::make(DTA::VVector<std::string>::get(va));
						break;
					default:
						throw SEXPException("Can't convert Variant to SEXP!");
					}
				}
				else {
					switch (t) {
					case DTA::VariantType::Bool:
						sexp = SMatrix<bool>::make(DTA::VMatrix<bool>::get(va));
						break;
					case DTA::VariantType::Integer:
						sexp = SMatrix<int>::make(DTA::VMatrix<int>::get(va));
						break;
					case DTA::VariantType::Long:
						sexp = SMatrix<int>::make(DTA::VMatrix<int>::get(va));
						break;
					case DTA::VariantType::Double:
						sexp = SMatrix<double>::make(DTA::VMatrix<double>::get(va));
						break;
					case DTA::VariantType::String:
						sexp = SMatrix<std::string>::make(DTA::VMatrix<std::string>::get(va));
						break;
					default:
						throw SEXPException("Can't convert Variant to SEXP!");
					}
				}

			}
			else {	// see whether we have an R list style Variant
				if (cols == 1) {
					sexp = PROTECT(Rf_allocVector(VECSXP, rows));
					SEXP sexpl;
					for (size_t i = 0; i < rows; ++i) {
						// just values.
						SClass::setSEXP(sexpl, DTA::VClass::getElement(va, i, 0));
						SET_VECTOR_ELT(sexp , i, PROTECT(sexpl));
						UNPROTECT(1);
					}
					UNPROTECT(1);
				}
				else if (cols == 2) {
					sexp = PROTECT(Rf_allocVector(VECSXP, rows));
					SEXP sexp_ = PROTECT(Rf_allocVector(STRSXP, rows));
					SEXP sexpl;
					for (size_t i = 0; i < rows; ++i) {
						// Keys and ...
						auto va_ = DTA::VClass::getElement(va, i, 0);
						if (va_.type() != DTA::VariantType::String)
							throw SEXPException("Can't convert complex Variant to SEXP!");
						SET_STRING_ELT(sexp_, i, SValue<std::string>::make__(DTA::VValue<std::string>::get(va_)));
						// ... values.
						SClass::setSEXP(sexpl, DTA::VClass::getElement(va, i, 1));
						SET_VECTOR_ELT(sexp, i, PROTECT(sexpl));
						UNPROTECT(1);
					}
					Rf_setAttrib(sexp, R_NamesSymbol, sexp_);
					UNPROTECT(2);
				} 
				else {
					sexp = PROTECT(Rf_allocVector(VECSXP, rows));
					for (size_t i = 0; i < rows; ++i) {
						SEXP sexp_ = PROTECT(Rf_allocVector(VECSXP, cols));
						for (size_t j = 0; j < cols; ++j) {
							SEXP sexp__;
							auto va_ = DTA::VClass::getElement(va, i, j);
							SClass::setSEXP(sexp__, va_);
							SET_VECTOR_ELT(sexp_, j, sexp__);
						}
						SET_VECTOR_ELT(sexp, i, sexp_);
						UNPROTECT(1);
					}
					UNPROTECT(1);
					// throw SEXPException("Can't convert complex Variant to SEXP!");	 
				}
			}
			break;
		}
		default:
			throw SEXPException("Can't convert complex Variant to SEXP!");
		}
	}

	// ***********************************************************************************************//
	// DTA::Specification interface helper

	DTA::Specification SClass::Specification(const SEXP& sexp)
	{
		if ((TYPEOF(sexp) != VECSXP) || (TYPEOF(ATTRIB(sexp)) == NILSXP))
			throw SEXPException("SEXP is not of type 'R list'");

		auto keys = SVector<std::string>::get(Rf_getAttrib(sexp, R_NamesSymbol));
		if (keys.size() != Rf_length(sexp))
			throw SEXPException("SEXP is not of type 'R list'");

		DTA::Specification spec;

		for (size_t i = 0; i<Rf_length(sexp); ++i) {
			auto sexp_ = VECTOR_ELT(sexp, i);
			if ((TYPEOF(sexp_) == VECSXP) && (TYPEOF(ATTRIB(sexp_)) != NILSXP)) {
				auto keys_ = SVector<std::string>::get(Rf_getAttrib(sexp_, R_NamesSymbol));
				if (keys_.size() != 2 || keys_[0] != "VALUE" || keys_[1] != "GROUP") 
					throw SEXPException("SEXP for VALUE and GROUP is not of type 'R list'");				
				spec.put(SClass::getSEXP(VECTOR_ELT(sexp_, 0)), keys[i], SValue<std::string>::get(VECTOR_ELT(sexp_, 1)));
			}
			else {
				spec.put(SClass::getSEXP(sexp_), keys[i]);
			}
		}

		return spec;
	}


}

