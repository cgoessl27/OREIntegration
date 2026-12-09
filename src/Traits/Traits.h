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


#ifndef TRAITS_TRAITS
#define TRAITS_TRAITS

#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>

#include "src/Utilities/Definitions.h"

// ***********************************************************************************************//

#define DECLARE_TRAIT_FUNCTIONS(__ENUM_NAME__, __KEY_GROUP__, __KEY_STRING__)  \
	extern __ENUM_NAME__ getValue_##__ENUM_NAME__(const std::string& key); \
	extern std::string getKey(__ENUM_NAME__ value); \
	static_assert( (sizeof(__KEY_STRING__) == sizeof(char *) * ( __ENUM_NAME__##Invalid +1 )), "Size mismatch for " #__ENUM_NAME__ ); \
	extern std::ostream& operator<<(std::ostream& out, __ENUM_NAME__ val); \
	static TraitDocumentation traitDocumentation_##__ENUM_NAME__(#__ENUM_NAME__, __KEY_GROUP__, __KEY_STRING__, __ENUM_NAME__##Invalid + 2 );


//!!!!! do not forget to add new TRAITS also in Traits.cpp with DEFINE_TRAIT_FUNCTIONS

// ***********************************************************************************************//

namespace DTA {

	namespace TRAITS {

		// Automated trait documentation
		class TraitDocumentation
		{
		private:
			const std::string m_handle;
			const std::string m_key_group;
			std::vector<std::string> m_keys;

		public:
			static std::vector< std::vector<std::string> > traitDocumentation;
			static std::vector< std::vector<std::string> > getTraitDocumentation();
			
			TraitDocumentation(const std::string& handle, const std::string& group, const char* keys[], size_t size );
		};


		// Data types
		enum DataType { DT_DOUBLE, DT_VECTOR, DT_MATRIX, DT_INTEGER, DT_INTEGERVECTOR, DT_INTEGERMATRIX, DT_BOOL, DT_BOOLVECTOR, DT_BOOLMATRIX, DT_STRING, DT_STRINGVECTOR, DT_STRINGMATRIX, DataTypeInvalid };
		static const char* DataTypeString[] = { "DOUBLE", "VECTOR", "MATRIX", "INTEGER", "INTEGERVECTOR", "INTEGERMATRIX", "BOOL", "BOOLVECTOR", "BOOLMATRIX", "STRING", "STRINGVECTOR", "STRINGMATRIX", "DataTypeInvalid" };
		static const std::string DataTypeGroup = "DATA";
		DECLARE_TRAIT_FUNCTIONS(DataType, DataTypeGroup, DataTypeString);

		// Days
		enum DayType { DAY_MONDAY, DAY_TUESDAY, DAY_WEDNESDAY, DAY_THURSDAY, DAY_FRIDAY, DAY_SATURDAY, DAY_SUNDAY, DayTypeInvalid };
		static const char* DayTypeString[] = { "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY", "SUNDAY", "DayTypeInvalid" };
		static const std::string DayTypeGroup = "DATE";
		DECLARE_TRAIT_FUNCTIONS(DayType, DayTypeGroup, DayTypeString);

		// Function types
		enum FunctionType { FT_HANDLE, FT_ANALYTICS, FT_TRAIT_DOCUMENTATION, FT_RESET, FT_NUMERICS, FT_CONFIGURATION, FT_SERIALISATION, FT_DOCUMENTATION, FT_MESSAGE_QUEUE, FT_SPECIFICATION, FT_INIT_ORE, FT_RUN_ORE, FT_RUN_PYTHON, FT_XML, FunctionTypeInvalid };
		static const char* FunctionTypeString[] = { "HANDLE", "ANALYTICS", "TRAIT_DOCUMENTATION", "RESET", "NUMERICS", "CONFIGURATION", "SERIALISATION", "DOCUMENTATION", "MESSAGE_QUEUE", "SPECIFICATION", "INIT_ORE", "RUN_ORE", "RUN_PYTHON", "XML", "FunctionTypeInvalid" };
		static const std::string FunctionTypeGroup = "OI_FUNCTION";
		DECLARE_TRAIT_FUNCTIONS(FunctionType, FunctionTypeGroup, FunctionTypeString);

		// Numerics type
		enum NumericsType { NMS_SVD, NMS_CHOLESKY_DECOMPOSITION, NMS_EIGEN_DECOMPOSITION, NMS_FFT, NMS_MARKOV_GENERATOR, NMS_DIFFUSION_BARRIERS, NumericsTypeInvalid };
		static const char* NumericsTypeString[] = { "SVD", "CHOLESKY_DECOMPOSITION", "EIGEN_DECOMPOSITION", "FFT", "MARKOV_GENERATOR", "DIFFUSION_BARRIERS", "NumericsTypeInvalid" };
		static const std::string NumericsTypeGroup = "NUMERICS";
		DECLARE_TRAIT_FUNCTIONS(NumericsType, NumericsTypeGroup, NumericsTypeString);

		// Query types
		enum QueryType { QRY_SCHEDULE, QRY_YIELD_CURVE, QRY_CREDIT_CURVE, QRY_INFLATION_CURVE, QRY_NUMERICS, QRY_CONFIGURATION, QRY_DATA, QRY_DATABASE, QRY_CALENDAR, QRY_ORE, QRY_PORTFOLIO, QueryTypeInvalid };
		static const char* QueryTypeString[] = { "SCHEDULE", "YIELD_CURVE", "CREDIT_CURVE", "INFLATION_CURVE", "NUMERICS", "CONFIGURATION", "DATA", "DATABASE", "CALENDAR", "ORE", "PORTFOLIO", "QueryTypeInvalid" };
		static const std::string QueryTypeGroup = "OI_QUERY";
		DECLARE_TRAIT_FUNCTIONS(QueryType, QueryTypeGroup, QueryTypeString);

		// Rating
		enum Rating { RTG_AAA, RTG_AA_P, RTG_AA, RTG_AA_M, RTG_A_P, RTG_A, RTG_A_M, RTG_BBB_P, RTG_BBB, RTG_BBB_M, RTG_BB_P, RTG_BB, RTG_BB_M, RTG_B_P, RTG_B, RTG_B_M, RTG_CCC_P, RTG_CCC, RTG_CCC_M, RTG_CC, RTG_C, RTG_D, RTG_NR, RTG_WD, RatingInvalid };
		static const char* RatingString[] = { "AAA", "AA+", "AA", "AA-", "A+", "A", "A-", "BBB+", "BBB", "BBB-", "BB+", "BB", "BB-", "B+", "B", "B-", "CCC+", "CCC", "CCC-", "CC", "C", "D", "NR", "WD", "RatingInvalid" };
		static const std::string RatingGroup = "MISCELLANEOUS";
		DECLARE_TRAIT_FUNCTIONS(Rating, RatingGroup, RatingString);

		// Security Type
		enum SecurityType { SEC_FUTURE, SEC_CASH_DEPOSIT, SEC_SWAP, SEC_CAPFLOOR, SEC_SWAPTION, SEC_IRREGULAR_SWAPTION, SEC_FXFWD, SEC_FXSWAP, SEC_CDS, SEC_CREDIT_INDEX, SEC_CDO, SEC_STRUCTURED_CREDIT, SEC_CREDIT_PORTFOLIO, SEC_BOND, SEC_BOND_INSURANCE, SEC_SECURITY_PORTFOLIO, SEC_GENERAL_SWAP, SEC_LEG, SecurityTypeInvalid };
		static const char* SecurityTypeString[] = { "FUTURE", "CASH_DEPOSIT", "SWAP", "CAPFLOOR", "SWAPTION", "IRREGULAR_SWAPTION", "FXFWD", "FXSWAP", "CDS", "CREDIT_INDEX", "CDO", "STRUCTURED_CREDIT", "CREDIT_PORTFOLIO", "BOND", "BOND_INSURANCE", "SECURITY_PORTFOLIO", "GENERAL_SWAP", "LEG", "SecurityTypeInvalid" };
		static const std::string SecurityTypeGroup = "SECURITY_TYPE";
		DECLARE_TRAIT_FUNCTIONS(SecurityType, SecurityTypeGroup, SecurityTypeString);

		// Specification slots
		enum SlotType { SLT_SLOT_ONE, SLT_SLOT_TWO, SLT_SLOT_THREE, SLT_SLOT_FOUR, SLT_SLOT_FIVE, SLT_SLOT_SIX, SLT_SLOT_SEVEN, SLT_SLOT_EIGHT, SlotTypeInvalid };
		static const char* SlotTypeString[] = { "SLOT_ONE", "SLOT_TWO", "SLOT_THREE", "SLOT_FOUR", "SLOT_FIVE", "SLOT_SIX", "SLOT_SEVEN", "SLOT_EIGHT", "SlotTypeInvalid" };
		static const std::string SlotTypeGroup = "OI_FUNCTION";
		DECLARE_TRAIT_FUNCTIONS(SlotType, SlotTypeGroup, SlotTypeString);


	}

}

#endif // TRAITS_TRAITS