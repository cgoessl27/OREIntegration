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


#if defined(_WIN64) && defined(_XL)

#include <stdlib.h>
#include "src/Data/ExcelLink/VariantUtils.h"
#include "src/Data/ExcelLink/OperUtils.h"

namespace XLL{

	VARIANTException:: ~VARIANTException() throw() {};	// not sure why, but this is necessary for the Linux build
	
	void VClass::clear(VARIANT& variant)
	{
		if (variant.vt == (VT_ARRAY | VT_VARIANT))
		{
			SafeArrayDestroyData(variant.parray);
		}
		variant.vt		= VT_EMPTY;
		variant.boolVal	= false;
		variant.dblVal	= 0;
		variant.iVal		= 0;
		variant.lVal		= 0;
		variant.bstrVal	= SysAllocString(L"");
		variant.parray	= NULL;
	}

	bool VClass::isError(const VARIANT& variant)
	{
		return (variant.vt == VT_ERROR);
	}

	bool VClass::isEmpty(const VARIANT& variant)
	{
		return ((variant.vt == VT_NULL) || (variant.vt == VT_EMPTY) || (variant.vt == VT_UNKNOWN));
	}

	bool VClass::isScalar(const VARIANT& variant)
	{
		switch (variant.vt) {
			case VT_NULL:
			//case VT_EMPTY:
			case VT_R8:
			case VT_I2:
			case VT_I4:
			case VT_BSTR:
			case VT_BOOL:
				return true;
			default:
				return false;
		}
	}

	bool VClass::isVector(const VARIANT& variant)
	{
		return (variant.vt == (VT_ARRAY | VT_VARIANT) && (rows(variant)==1 || cols(variant)==1));
	}

	bool VClass::isMatrix(const VARIANT& variant)
	{
		return (variant.vt == (VT_ARRAY | VT_VARIANT) && (rows(variant)>=1 && cols(variant)>=1));
	}

	VARIANT VClass::newVARIANT()
	{
		VARIANT va;
		::VariantInit(&va);
		clear(va);
		return va;
	}

	VARIANT VClass::newVARIANT(const size_t rows, const size_t cols)
	{
		VARIANT va = newVARIANT();
		if (rows > 0 && cols > 0){
			va.vt = (VT_ARRAY | VT_VARIANT);
			SAFEARRAYBOUND sab[2];
			sab[0].lLbound = variant_start; sab[0].cElements = static_cast<ULONG>(rows);
			sab[1].lLbound = variant_start; sab[1].cElements = static_cast<ULONG>(cols);
			va.parray = SafeArrayCreate(VT_VARIANT, 2, sab);
			return va;
 		}
		throw VARIANTException("VARIANT index out of range!");
		return va;
	}

	size_t VClass::rows(const VARIANT& variant)
	{
		if (variant.vt == (VT_ARRAY | VT_VARIANT)){
			if (variant.parray->cDims > 2) throw VARIANTException("VARIANT dimension greater than two!");
			if (variant.parray->cDims == 1) return 1;
			// NOTE: rgsabound requires the dimensions to be in reversed order!!!
			return variant.parray->rgsabound[1].cElements;
		}
		return 0;
	}

	size_t VClass::cols(const VARIANT& variant)
	{
		if (variant.vt == (VT_ARRAY | VT_VARIANT)){
			if (variant.parray->cDims > 2) throw VARIANTException("VARIANT dimension greater than two!");
			if (variant.parray->cDims == 1) return variant.parray->rgsabound[0].cElements;
			// NOTE: rgsabound requires the dimensions to be in reversed order!!!
			return variant.parray->rgsabound[0].cElements;
		}return 0;
	}

	VARIANT VClass::getElement(const VARIANT& variant, const size_t row, const size_t col)
	{
		if (variant.vt == ( VT_ARRAY | VT_VARIANT )){

			if (variant.parray->cDims > 2) throw VARIANTException("VARIANT dimension greater than two!");
			if (row >= 0 && row < rows(variant) && 
				col >= 0 && col < cols(variant)) {
			
				if (variant.parray->cDims == 2){

					// NOTE: rgsabound requires the dimensions to be in reversed order!!!
					long index[2];
					index[0] = (long) (variant.parray->rgsabound[1].lLbound + row);
					index[1] = (long) (variant.parray->rgsabound[0].lLbound + col);
					SAFEARRAY* sa = V_ARRAY(&variant);
					VARIANT result;
					HRESULT hr = SafeArrayGetElement(sa, index, &result);
					return result;       

				}else if (variant.parray->cDims == 1){

					// NOTE: rgsabound requires the dimensions to be in reversed order!!!
					long index[1];
					index[0] = (long) (variant.parray->rgsabound[0].lLbound + col);
					SAFEARRAY* sa = V_ARRAY(&variant);
					VARIANT result;
					HRESULT hr = SafeArrayGetElement(sa, index, &result);
					return result;       

				}
			}throw VARIANTException("VARIANT index out of range!");

		}else if( row==0 && col==0 ){ 
			return variant;
		} 

		throw VARIANTException("VARIANT index out of range!");
		return newVARIANT();
	}

	void VClass::setElement(VARIANT& variant, const VARIANT& value, const size_t row, const size_t col)
	{
		if (variant.vt == ( VT_ARRAY | VT_VARIANT )){
			if (!variant.parray)
				throw VARIANTException("variant.parray is an empty pointer!");
			if (variant.parray->cDims > 2) 
				throw VARIANTException("VARIANT dimension greater than two!");
			if (row >= 0 && row < rows(variant) && 
				col >= 0 && col < cols(variant)) {
			
				if (variant.parray->cDims == 2){

					// NOTE: rgsabound requires the dimensions to be in reversed order!!!
					long index[2];
					index[0] = (long) (variant.parray->rgsabound[1].lLbound + row);
					index[1] = (long) (variant.parray->rgsabound[0].lLbound + col);
					VARIANT vcopy = value;
					if (value.vt == (VT_ARRAY | VT_VARIANT)) SafeArrayCopy(value.parray, &vcopy.parray);
					HRESULT hr = SafeArrayPutElement(variant.parray, index, &vcopy);
			
				}else if (variant.parray->cDims == 1){

					// NOTE: rgsabound requires the dimensions to be in reversed order!!!
					long index[1];
					index[0] = (long) (variant.parray->rgsabound[0].lLbound + col);
					VARIANT vcopy = value;
					if (value.vt == (VT_ARRAY | VT_VARIANT)) SafeArrayCopy(value.parray, &vcopy.parray);
					HRESULT hr = SafeArrayPutElement(variant.parray, index, &vcopy);
			
				}	
			}else throw VARIANTException("VARIANT index out of range!");

		}else if( row==0 && col==0 ){ 
			variant = value;

		}else throw VARIANTException("VARIANT index out of range!");
		
	}

	void VClass::transpose(VARIANT& variant)
	{
		if (variant.vt == (VT_ARRAY | VT_VARIANT)){
			VARIANT tva = newVARIANT(cols(variant), rows(variant));
			for (size_t row=0; row<rows(variant); ++row) {
				for (size_t col=0; col<cols(variant); ++col) {
				setElement(tva, getElement(variant, row, col), col, row);
			}}
			SafeArrayDestroy(variant.parray);
			SafeArrayCopy(tva.parray, &variant.parray);
			SafeArrayDestroy(tva.parray);
		}
	}

	// Convert a wide string variable to std::string
	std::string b2s(const std::wstring& str){

	  char * sz = new char[str.length()+1];
	  ::WideCharToMultiByte(CP_ACP, 0, str.c_str(), -1,
		sz, (int) str.length()+1, NULL, NULL);
	  std::string s = sz;
	  delete[] sz;
	  return s;
	}

	// Convert a std::string to a BSTR
	BSTR s2b(const std::string& str){

		int a = (int) str.size();
		BSTR unicodestr = SysAllocStringLen(NULL, a);
		::MultiByteToWideChar(CP_ACP, 0, str.c_str(), a, unicodestr, a);

		return unicodestr;
	}
	
}

#endif // _WINDOWS
