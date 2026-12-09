/*----------------------------------------------------------------------------
	EasyXLL - An easy MsExcel/C++ interfacing library
	Copyright (C) 2002-2004 Eric NICOLAS, http://www.erik-n.net/
	----------------------------------------------------------------------------
	EasyXLL is free software; you can redistribute it and/or modify
	it under the terms of the GNU Lesser General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.

	EasyXLL is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU Lesser General Public License for more details.

	You should have received a copy of the GNU Lesser General Public License
	along with EasyXLL; if not, write to the Free Software
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
	----------------------------------------------------------------------------

   Modifications Copyright (c) 2026 Christoff Gössl

   As permitted by the "or (at your option) any later version" clause above, this
   modified version is distributed under version 3 of the GNU Lesser General Public
   License or (at your option) any later version, see LICENSE.md and COPYING.LESSER.

	----------------------------------------------------------------------------*/

#ifndef _OPERUTILS_
#define _OPERUTILS_

#include <assert.h>
#include <vector>
#include <string>

#pragma warning(disable:4786)
#include "src/Data/ExcelLink/OperType.h"


namespace XLL {

	// ***********************************************************************************************//

	class OPERException : public std::exception {
	public:
		OPERException(const char *msg) : message(msg) {}
		virtual const char *what() const noexcept override { return message.c_str(); }
	private:
		std::string message;
	};

	class OPERGet 
	{
	private:
		enum Error { Err, ErrNull, ErrDiv0, ErrValue, ErrRef, ErrName, ErrNum, ErrNA };
	public:
		
		static bool isError(const OPER* oper);		//! Checks whether this OPER is an error
		static bool isEmpty(const OPER* oper);		//! Checks whether this OPER is empty
		static void makeEmpty(OPER* oper);			//! Fills an OPER with an empty result
		static OPER makeCopy(OPER* oper);			//! Returns a deep copy of an OPER

		static bool isScalar(const OPER* oper);		//! Checks whether this OPER is a scalar
		static bool isVector(const OPER* oper);		//! Checks whether this OPER is a vector
		static bool isMatrix(const OPER* oper);		//! Checks whether this OPER is a matrix
	
		static void makeError(OPER* oper, const Error error);	//! Fills an oper with an error condition
		static Error getError(const OPER* oper);				//! Decode an error condition from an OPER

		static void makeString(OPER* oper, const std::string& value);

		// Internals
		static size_t rows(const OPER* oper);
		static size_t cols(const OPER* oper);
		static OPER* vectorCell(OPER* oper, const size_t i);
		static OPER* vectorCell(const OPER* oper, const size_t i);
		static OPER* matrixCell(OPER* oper, const size_t i, const size_t j);
		static OPER* matrixCell(const OPER* oper, const size_t i, const size_t j);
		static void matrixRow(OPER* oper, OPER* row, const size_t i);
		static void matrixRow(const OPER* oper, OPER* row, const size_t i);
		static void matrixCol(OPER* oper, OPER* col, const size_t j);
		static void matrixCol(const OPER* oper, OPER* col, const size_t j);
		static void resize(OPER* oper, const size_t cols, const size_t rows);
		static void clear(OPER* oper);			

	};

	// ***********************************************************************************************//

	template<typename T> class OPERValue 
	{
	public:
		static bool isValue(const OPER* oper) { return false; }
		static T get(const OPER* oper) { return T(); }
		static void make(const OPER* oper, const T& value) {}
	};

	template<typename T> class OPERVector 
	{
	public:
		static std::vector<T> get(const OPER *oper);
		static void make(OPER* oper, const std::vector<T>& value);
	};

	template<typename T> class OPERMatrix 
	{
	public:
		static std::vector<std::vector<T> > get(const OPER *oper);
		static void make(OPER* oper, const std::vector<std::vector<T> >& value);
	};

	// ***********************************************************************************************//

	void OPERFree(XLOPER* oper);

	inline bool OPERGet::isError(const OPER *oper)
	{
		return oper ? (oper->type == xltypeErr) : true;
	}

	inline bool OPERGet::isEmpty(const OPER* oper)
	{
		return oper ? ((oper->type == xltypeNil) || (oper->type == xltypeMissing)) : false;
	}

	inline void OPERGet::makeEmpty(OPER* oper)
	{
		if (oper) {
			oper->type = xltypeMissing;
			oper->val.num = 0;
			oper->val.boolean = 0;
			oper->val.err = 0;
			oper->val.str = NULL;
			oper->val.array.lparray = NULL;
		}
	}

	inline bool OPERGet::isScalar(const OPER* oper)
	{
		if (!oper) 
			return false;
		return ((oper->type == xltypeNum) || (oper->type == xltypeStr) || (oper->type == (xltypeStr | xlbitDLLFree)) || (oper->type == xltypeBool) || (oper->type == xltypeInt));
	}

	inline bool OPERGet::isVector(const OPER* oper)
	{
		if (!oper) 
			return false;
		return ((oper->type == xltypeMulti || oper->type == (xltypeMulti | xlbitDLLFree)) && (oper->val.array.columns==1 || oper->val.array.rows==1));
	}

	inline bool OPERGet::isMatrix(const OPER* oper)
	{
		if (!oper) 
			return false;
		return (oper->type == xltypeMulti || oper->type == (xltypeMulti | xlbitDLLFree));
	}

	inline size_t OPERGet::rows(const OPER* oper)
	{
		if (isMatrix(oper) || isVector(oper)) return oper->val.array.rows;
		return 0;
	}

	inline size_t OPERGet::cols(const OPER* oper)
	{
		if (isMatrix(oper) || isVector(oper)) return oper->val.array.columns;
		return 0;
	}

	inline OPER* OPERGet::vectorCell(OPER* oper, const size_t i)
	{
		size_t size  = rows(oper);
		size_t size2 = cols(oper);
		if (i<size*size2)
			return oper->val.array.lparray+i;
		return NULL;
	}

	inline OPER* OPERGet::vectorCell(const OPER* oper, const size_t i)
	{
		size_t size  = rows(oper);
		size_t size2 = cols(oper);
		if (i<size*size2)
			return oper->val.array.lparray+i;
		return NULL;
	}

	inline OPER* OPERGet::matrixCell(OPER* oper, const size_t i, const size_t j)
	{
		size_t size  = rows(oper);
		size_t size2 = cols(oper);
		if (i<size && j<size2)
			return oper->val.array.lparray+i*size2+j;
		return NULL;
	}

	inline OPER* OPERGet::matrixCell(const OPER* oper, const size_t i, const size_t j)
	{
		size_t size  = rows(oper);
		size_t size2 = cols(oper);
		if (i<size && j<size2)
			return oper->val.array.lparray+i*size2+j;
		return NULL;
	}

	inline void OPERGet::matrixRow(OPER* oper, OPER* row, const size_t i)
	{
		size_t size  = rows(oper);
		size_t size2 = cols(oper);
		if (i<size && size2){
			resize(row, 1, size2); 
			for (unsigned int j=0; j<size2; ++j)
				row->val.array.lparray[j] = oper->val.array.lparray[i*size2+j];
		}else makeEmpty(row);
	}

	inline void OPERGet::matrixRow(const OPER* oper, OPER* row, const size_t i)
	{
		size_t size  = rows(oper);
		size_t size2 = cols(oper);
		if (i<size && size2){
			resize(row, 1, size2);
			for (unsigned int j=0; j<size2; ++j)
				row->val.array.lparray[j] = oper->val.array.lparray[i*size2+j];
		}
		else 
			makeEmpty(row);
	}

	inline void OPERGet::matrixCol(OPER* oper, OPER* col, const size_t j)
	{
		size_t size  = rows(oper);
		size_t size2 = cols(oper);
		if (size && j<size2){
			resize(col, size, 1); 
			for (unsigned int i=0; i<size; ++i)
				col->val.array.lparray[i] = oper->val.array.lparray[i*size2+j];
		}
		else
			makeEmpty(col);
	}

	inline void OPERGet::matrixCol(const OPER* oper, OPER* col, const size_t j)
	{
		size_t size  = rows(oper);
		size_t size2 = cols(oper);
		if (size && j<size2){
			resize(col, size, 1); 
			for (unsigned int i=0; i<size; ++i)
				col->val.array.lparray[i] = oper->val.array.lparray[i*size2+j];
		}
		else
			makeEmpty(col);
	}

	inline void OPERGet::resize(OPER* oper, const size_t rows, const size_t cols)
	{
		if (!oper){
			return;
		}
		clear(oper);
		oper->type              = xltypeMulti | xlbitDLLFree;
		oper->val.array.rows    = (unsigned short)rows;
		oper->val.array.columns = (unsigned short)cols;
		oper->val.array.lparray = (OPER*)malloc(cols*rows*sizeof(OPER));
		for (unsigned int i=0; i<cols*rows; ++i)
			makeEmpty(&oper->val.array.lparray[i]);
	}

	inline void OPERGet::clear(OPER* oper)
	{
		if (!oper) return;
		switch(oper->type) 
		{
			case xltypeStr | xlbitDLLFree:   
				if (oper->val.str != NULL) 
					::free(oper->val.str); 
				break;
			case xltypeMulti | xlbitDLLFree: 
				{
				size_t rows = oper->val.array.rows;
				size_t cols = oper->val.array.columns;
				for(size_t i=0; i<rows*cols; ++i)
					clear(oper->val.array.lparray+i);
				if (oper->val.array.lparray != NULL) 
					::free(oper->val.array.lparray);
				}
				break;
			default:
				break;
		}
		makeEmpty(oper);
		return;
	}

	// ***********************************************************************************************//

	// --- OPERValue<> specialisation on: double
	template<> class OPERValue<double> 
	{
		public:
		static bool isValue(const OPER* oper)
		{
			if (!oper){
				return false;
			}
			switch(oper->type) {
				case xltypeNum:
					return true;
				default:
					return false;
			}
		}

		static double get(const OPER* oper)
		{
			if (!oper){
				return 0.;
			}
			switch(oper->type) {
				case xltypeNum:
				case xltypeInt:
					return oper->val.num;
				case xltypeNil:
				case xltypeMissing:
					return 0;
				default:
					throw OPERException("OPER content incompatible with double");
			}
		}

		static void make(OPER* oper, const double& value)
		{
			if (!oper){
				return;
			}
			OPERGet::clear(oper);
			oper->type    = xltypeNum;
			oper->val.num = value;
		}
	};

	// --- OPERValue<> specialisation on: std::string
	template<> class OPERValue<std::string> 
	{
	public:
		static bool isValue(const OPER* oper)
		{
			if (!oper){
				return false;
			}
			switch(oper->type) {
				case xltypeStr:
				case xltypeStr | xlbitDLLFree:
					return true;
				default:
					return false;
			}
		}

		static std::string get(const OPER *oper)
		{
			if (!oper){
				return std::string();
			}
			switch(oper->type) {
				case xltypeStr:
				case xltypeStr | xlbitDLLFree:
					return std::string(oper->val.str+1, (size_t)(unsigned char)oper->val.str[0]);
				case xltypeNil:
				case xltypeMissing:
					return "";
				default:
					throw OPERException("OPER content incompatible with 'std::string'");
			}
		}

		static void make(OPER* oper, const std::string& value)
		{
			if (!oper){
				return;
			}
			return OPERGet::makeString(oper, value);
		}
	};

	// --- OPERValue<> specialisation on: int
	template<> class OPERValue<int> {
	public:
		static bool isValue(const OPER* oper)
		{
			if (!oper){
				return false;
			}
			switch(oper->type) {
				case xltypeInt:
					return true;
				default:
					return false;
			}
		}

		static int get(const OPER* oper)
		{
			double result = OPERValue<double>::get(oper);
			return static_cast<int>(result);
		}

		static void make(OPER* oper, const int& value)
		{
			OPERValue<double>::make(oper, (double)value);
		}
	};

	// --- OPERValue<> specialisation on: bool
	template<> class OPERValue<bool> 
	{
	public:
		static bool isValue(const OPER* oper)
		{
			if (!oper){
				return false;
			}
			switch(oper->type) {
			case xltypeBool:
					return true;
				default:
					return false;
			}
		}

		static bool get(const OPER* oper)
		{
			if (!oper){
				return false;
			}
			std::string value ;
			switch(oper->type) {
				case xltypeBool:
					return (oper->val.boolean != 0);
				case xltypeStr:
					value = std::string(oper->val.str+1, (size_t)(unsigned char)oper->val.str[0]);
					return ( value.c_str() == "TRUE" || value.c_str() == "True" || value.c_str() == "true" );
				case xltypeNum:
					return (oper->val.num != 0);
				case xltypeNil:
				case xltypeMissing:
					return false;
				default:
					throw OPERException("OPER content incompatible with 'bool'");
			}
		}

		static void make(OPER* oper, const bool& value)
		{
			if (!oper){
				return;
			}
			OPERGet::clear(oper);
			oper->type = xltypeBool;
			oper->val.boolean = value;
		}
	};

	// --- OPERVector<> implementation
	template<typename T> std::vector<T> OPERVector<T>::get(const OPER* oper)
	{
		std::vector<T> result;
		if (OPERGet::isVector(oper))
		{
			size_t rows = OPERGet::rows(oper);
			size_t cols = OPERGet::cols(oper);
			size_t size;
			if (rows == 1)
				size = cols;
			else if (cols == 1)
				size = rows;
			else
				throw OPERException("Cannot convert a matrix OPER to a vector");
	
			result.resize(size);
			for(size_t i=0; i<size; ++i){
				OPER* cell = OPERGet::vectorCell(oper, i);
				result[i]=OPERValue<T>::get(cell);
			}
		}
		else if (OPERValue<T>::isValue(oper)){
			// it's not a "multi", maybe it is a one-cell vector (a simple value then).
			result.push_back(OPERValue<T>::get(oper));
		}
		else
			throw OPERException("Cannot convert a non-vector OPER to a vector");
		return result;
	}

	template<typename T> void OPERVector<T>::make(OPER* oper, const std::vector<T>& value)
	{
		if (value.size() == 0){
			OPERGet::makeEmpty(oper);
		} else {
			if (value.size() == 1)
				OPERValue<T>::make(oper, value[0]);
			else {
				OPERGet::resize(oper, value.size(), 1);
				for(size_t i=0; i<value.size(); ++i){		
					OPER* cell=OPERGet::vectorCell(oper, i);
					OPERValue<T>::make(cell, value[i]);
				}
			}
		}
	}

	// --- OPERVectorVector<> implementation
	template<typename T> std::vector<std::vector<T> > OPERMatrix<T>::get(const OPER *oper)
	{
		std::vector<std::vector<T> > result;
		if (!OPERGet::isMatrix(oper)){
			size_t size  = OPERGet::rows(oper);
			size_t size2 = OPERGet::cols(oper);
			result.resize(size);
			for(size_t i=0; i<size; ++i){
				result[i].resize(size2);
				for(size_t j=0; j<size2; ++j){
					OPER* cell = OPERGet::vectorCell(oper, i*size2+j);
					result[i][j]=OPERValue<T>::get(cell);
				}
			}
		}
		else if (OPERValue<T>::isValue(oper)){
			// it's not a "multi", maybe it is a one-cell matrix (a simple value then).
			result.push_back(std::vector<T>());
			result[0].push_back(OPERValue<T>::get(oper));
		}
		else
			throw OPERException("Cannot convert a non-matrix OPER to a matrix");
		return result;
	}

	template<typename T> void OPERMatrix<T>::make(OPER* oper, const std::vector<std::vector<T> >& value)
	{
		if (value.size() == 0){
			OPERGet::makeEmpty(oper);
		}else{
			size_t size  = value.size();
			size_t size2 = 0;
			for(size_t i=0; i<size; ++i){
				if (value[i].size() > size2) size2 = value[i].size();
			}
			OPERGet::resize(oper, size, size2);
			for(size_t i=0; i<value.size(); ++i){
				for(size_t j=0; j<value[i].size(); ++j){
					OPER* cell=OPERGet::vectorCell(oper, i*size2+j);
					OPERValue<T>::make(cell, value[i][j]);
				}
			}
		}
	}

} // namespace XLL

#endif // _OPERUTILS_
