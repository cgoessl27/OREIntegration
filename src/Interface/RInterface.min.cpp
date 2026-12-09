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

	#include "R.h"
	#include "Rinternals.h"
	#include <string>

	// [[Rcpp::export]]
	SEXP OI_Function_R(SEXP rFunction, SEXP rKeyValueGroupList) { return Rf_mkString((std::string("Call to OI_Function_R!")).c_str()); 	}
	// [[Rcpp::export]]
	SEXP OI_Query_R(SEXP rQuery, SEXP rItem, SEXP rKeyValueGroupList) { Rf_mkChar((std::string("Call to OI_Query_R!")).c_str()); }
	// [[Rcpp::export]]
	SEXP OI_Result_R(SEXP rHandle, SEXP rKey1, SEXP rKey2, SEXP rKey3, SEXP rKey4)  { return Rf_mkString((std::string("Call to OI_Result_R!")).c_str()); }
	// [[Rcpp::export]]
	SEXP OI_Generic_R(SEXP rFunction, SEXP rKeyValueGroupList) { return Rf_mkChar((std::string("Call to OI_Generic_R!")).c_str()); }




