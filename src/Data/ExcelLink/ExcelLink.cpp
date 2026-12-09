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

#include "src/Data/ExcelLink/ExcelLink.h"
#include "src/Data/ExcelLink/OperUtils.h"

#include <sstream>

namespace XLL {

	ExcelLink::ExcelLink(const std::string& directoryName, const std::string& fileName, const std::string& workSheet, const bool newIfNecesssary, const bool isVisible)
		: m_pXL(NULL), m_pBooks(NULL), m_pBook(NULL), m_pSheets(NULL), m_pSheet(NULL), m_isVisible(isVisible), m_createdExcelServer(false), m_sheetName(workSheet)
	{
		setExcel();
		setFile(directoryName, fileName);
		setWorkBook(fileName);
		setWorkSheet(workSheet);
	}

	ExcelLink::ExcelLink(const std::string& workBook, const std::string& workSheet, const bool newIfNecesssary, const bool isVisible)
		: m_pXL(NULL), m_pBooks(NULL), m_pBook(NULL), m_pSheets(NULL), m_pSheet(NULL), m_isVisible(isVisible), m_createdExcelServer(false), m_sheetName(workSheet)
	{
		setExcel();
		setWorkBook(workBook);
		setWorkSheet(workSheet);
	}

	void ExcelLink::setExcel()
	{
		try {
			// Initializes the COM library on the current thread and identifies 
			// the concurrency model as single-thread apartment (STA). 
			// [-or-] CoInitialize(NULL);
			// [-or-] CoCreateInstance(NULL);
			CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

			// Create the Excel.Application COM object using C++ and the COM APIs. 
			// Get CLSID of the server
			CLSID clsid;
			HRESULT hr;
			LPCOLESTR progID = L"Excel.Application";
			hr = CLSIDFromProgID(progID, &clsid);
			if (FAILED(hr))
				throw std::runtime_error("Error calling Excel Application!");

			IDispatch *pUnk;
			hr = GetActiveObject(clsid, NULL, (IUnknown**)&pUnk);
			if (FAILED(hr)) {
				// Start the server and get the IDispatch interface
				hr = CoCreateInstance(clsid, NULL, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(&m_pXL));
				m_createdExcelServer = true;
				hr = GetActiveObject(clsid, NULL, (IUnknown**)&pUnk);
				if (FAILED(hr)) {
					auto facility = HRESULT_FACILITY(hr);
					auto code = HRESULT_CODE(hr);
					throw std::runtime_error("Error getting active object!");
				}
			}
			hr = pUnk->QueryInterface(IID_IDispatch, (void **)&m_pXL);
			if (FAILED(hr))
				throw std::runtime_error("Error getting active Excel Application!");

			// Make Excel visible. (i.e. Application.Visible = 0)
			if (m_isVisible)
			{
				VARIANT x;
				x.vt = VT_I4;
				x.lVal = 1;
				hr = AutoWrap(DISPATCH_PROPERTYPUT, NULL, m_pXL, L"Visible", 1, x);
				VariantClear(&x);
			}

			// Get the Workbooks collection
			{
				VARIANT result;
				VariantInit(&result);
				hr = AutoWrap(DISPATCH_PROPERTYGET, &result, m_pXL, L"Workbooks", 0);
				if (SUCCEEDED(hr))
					m_pBooks = result.pdispVal;
				else
					throw std::runtime_error("Could not get workbooks pointer!");
			}
		}
		catch (std::exception &e) {
			MessageBox(NULL, e.what(), "ERROR!", MB_OK);
		}
	}

	void ExcelLink::setFile(const std::string& directoryName, const std::string& fileName)
	{
		try {
			// Open file
			// Convert the NULL-terminated string to BSTR.
			HRESULT hr;
			VARIANT vtFileName;
			vtFileName.vt = VT_BSTR;
			vtFileName.bstrVal = bstr_t(std::string(directoryName + "\\" + fileName).c_str());

			VARIANT vtFormat;
			vtFormat.vt = VT_I4;
			vtFormat.lVal = 51;     // XlFileFormat::xlOpenXMLWorkbook

			VARIANT vtoptional;
			VariantInit(&vtoptional);
			vtoptional.vt = VT_ERROR;
			vtoptional.scode = DISP_E_PARAMNOTFOUND;

			VARIANT vtChange;
			vtChange.vt = VT_I4;
			vtChange.lVal = 2;

			// If there are more than 1 parameters passed, they MUST be pass in 
			// reversed order. Otherwise, you may get the error 0x80020009.
			AutoWrap(DISPATCH_METHOD, NULL, m_pBooks, L"Open", 1, vtFileName);
			VariantClear(&vtFileName);

			VARIANT item, book, name;
			VariantInit(&item); item.vt = VT_I2; item.iVal = 1;
			VariantInit(&book);
			VariantInit(&name);
			hr = AutoWrap(DISPATCH_PROPERTYGET, &book, m_pBooks, L"Item", 1, item);
			if (FAILED(hr))
				throw std::runtime_error("unable to open file");
			m_pBook = book.pdispVal;
		}
		catch (std::exception &e) {
			MessageBox(NULL, e.what(), "ERROR!", MB_OK);
		}
	}

	void ExcelLink::setWorkBook(const std::string& workBook)
	{
		try {
			// Get the named or a new workbook
			HRESULT hr;
			bool notFound = true;
			VARIANT count;
			VariantInit(&count);
			hr = AutoWrap(DISPATCH_PROPERTYGET, &count, m_pBooks, L"Count", 0);
			if (FAILED(hr))
				throw std::runtime_error("Could not establish count of workbooks!");
			for (int i = 0; i<count.iVal; ++i) {
				VARIANT item, book, name;
				VariantInit(&item); item.vt = VT_I2; item.iVal = i + 1;
				VariantInit(&book);
				VariantInit(&name);
				hr = AutoWrap(DISPATCH_PROPERTYGET, &book, m_pBooks, L"Item", 1, item);
				if (FAILED(hr))
					continue;
				hr = AutoWrap(DISPATCH_PROPERTYGET, &name, book.pdispVal, L"Name", 0);
				if (FAILED(hr))
					continue;
				_bstr_t bstr_t(name.bstrVal);
				std::string tempName(bstr_t);
				if (tempName == workBook) {
					m_pBook = book.pdispVal;
					notFound = false;
					break;
				}

				VariantClear(&item);
				VariantClear(&name);
			}
			if (notFound || !count.iVal) {
				VARIANT book;
				VariantInit(&book);
				hr = AutoWrap(DISPATCH_METHOD, &book, m_pBooks, L"Add", 0);
				if (SUCCEEDED(hr)) {
					m_pBook = book.pdispVal;
				}
			}
		}
		catch (std::exception &e) {
			MessageBox(NULL, e.what(), "ERROR!", MB_OK);
		}
	}

	void ExcelLink::setWorkSheet(const std::string& workSheet) 
	{
		try {
			// Get the named or a new Worksheet; get the active Worksheet if none has been specified.
			HRESULT hr;
			bool notFound = true;
			VARIANT count;
			VariantInit(&count);

			VARIANT result;
			VariantInit(&result);
			hr = AutoWrap(DISPATCH_PROPERTYGET, &result, m_pBook, L"Sheets", 0);
			if (SUCCEEDED(hr))
				m_pSheets = result.pdispVal;

			hr = AutoWrap(DISPATCH_PROPERTYGET, &count, m_pSheets, L"Count", 0);
			for (int i = 0; i<count.iVal; ++i) {
				VARIANT item, sheet, name;
				VariantInit(&item); item.vt = VT_I2; item.iVal = i + 1;
				VariantInit(&sheet);
				VariantInit(&name);
				AutoWrap(DISPATCH_PROPERTYGET, &sheet, m_pSheets, L"Item", 1, item);
				AutoWrap(DISPATCH_PROPERTYGET, &name, sheet.pdispVal, L"Name", 0);

				_bstr_t bstr_t(name.bstrVal);
				std::string tempName(bstr_t);
				if (tempName == workSheet) {
					m_pSheet = sheet.pdispVal;
					notFound = false;
					break;
				}
				VariantClear(&item);
				VariantClear(&sheet);
				VariantClear(&name);
			}
			if (notFound || !count.iVal) {
				VARIANT sheet;
				VariantInit(&sheet);
				hr = AutoWrap(DISPATCH_METHOD, &sheet, m_pSheets, L"Add", 0);
				if (SUCCEEDED(hr))
					m_pSheet = sheet.pdispVal;
				else
					throw std::runtime_error("could not create new sheet!");

				VARIANT vtSheetName;
				VariantInit(&vtSheetName);
				vtSheetName.vt = VT_BSTR;
				vtSheetName.bstrVal = bstr_t(workSheet.c_str());
				hr = AutoWrap(DISPATCH_PROPERTYPUT, NULL, m_pSheet, L"Name", 1, vtSheetName);
				if (FAILED(hr))
					throw std::runtime_error("could not set name!");
				VariantClear(&vtSheetName);
			}
		}
		catch (std::exception &e) {
			MessageBox(NULL, e.what(), "ERROR!", MB_OK);
		}
	}

	ExcelLink::~ExcelLink() {

		// Quit the Excel application. (i.e. Application.Quit())
		if (m_createdExcelServer)
			AutoWrap(DISPATCH_METHOD, NULL, m_pXL, L"Quit", 0);  

		// Release the COM objects.
		if (m_pSheet != NULL) 
			m_pSheet->Release();
		if (m_pSheets != NULL) 
			m_pSheets->Release();
		if (m_pBook != NULL) 
			m_pBook->Release();
		if (m_pBooks != NULL) 
			m_pBooks->Release();
		if (m_pXL != NULL) 
			m_pXL->Release();
		CoUninitialize();  
	}

	void ExcelLink::quit(const std::string& filename) const {

		if (!filename.empty()){
			char dir[255];
			if (!_getcwd(dir, sizeof(dir))) throw std::runtime_error("SaveAs failed!");

			// Concat ".xlsx" to the directory.
			size_t pos_sep = filename.find("\\", 0);
			size_t pos_dot = filename.find(".", 0);

			std::string fn;
			if (pos_sep == std::string::npos){
				fn = std::string(dir);
				fn += "\\";
			}
			fn += filename;
			if (pos_dot == std::string::npos) 
				fn += ".xlsx";

			// Convert the NULL-terminated string to BSTR.
			VARIANT vtFileName;
			vtFileName.vt = VT_BSTR;
			vtFileName.bstrVal = bstr_t(fn.c_str());

			VARIANT vtFormat;
			vtFormat.vt = VT_I4;
			vtFormat.lVal = 51;     // XlFileFormat::xlOpenXMLWorkbook

			VARIANT vtoptional;
			VariantInit(&vtoptional);
			vtoptional.vt = VT_ERROR;
			vtoptional.scode = DISP_E_PARAMNOTFOUND;

			VARIANT vtChange;
			vtChange.vt = VT_I4;
			vtChange.lVal = 2;     

			// If there are more than 1 parameters passed, they MUST be passed in 
			// reversed order. Otherwise, you may get the error 0x80020009.
			AutoWrap(DISPATCH_METHOD, NULL, m_pBook, L"SaveAs", 7, vtoptional, vtoptional, vtoptional, vtoptional, vtoptional, vtFormat, vtFileName);
			VariantClear(&vtFileName);
		}
		AutoWrap(DISPATCH_METHOD, NULL, m_pBook, L"Close", 0);
	}

	void ExcelLink::saveAndClose() const {
		// If there are more than 1 parameters passed, they MUST be passed in 
		// reversed order. Otherwise, you may get the error 0x80020009.
		AutoWrap(DISPATCH_METHOD, NULL, m_pBook, L"Save", 0);
		AutoWrap(DISPATCH_METHOD, NULL, m_pBook, L"Close", 0);
	}
	
	void ExcelLink::write(const VARIANT& data, const int& row, const int& col) const
	{
		if (VClass::isEmpty(data))
			return;

		// Fill Worksheet
		VARIANT offset_row = XLL::VValue<int>::make(row - 1);
		VARIANT offset_col = XLL::VValue<int>::make(col - 1);
		VARIANT resize_row = XLL::VValue<int>::make(static_cast<int>(VClass::rows(data)));
		VARIANT resize_col = XLL::VValue<int>::make(static_cast<int>(VClass::cols(data)));

		VARIANT dest, range;
		VariantInit(&range);
		VariantInit(&dest); dest.vt = VT_BSTR; dest.bstrVal = SysAllocString(L"A1");
		AutoWrap(DISPATCH_PROPERTYGET, &range, m_pSheet, L"Range", 1, dest);
		AutoWrap(DISPATCH_PROPERTYGET, &range, range.pdispVal, L"Offset", 2, offset_col, offset_row); // Attention: order of parameters reversed!!!
		AutoWrap(DISPATCH_PROPERTYGET, &range, range.pdispVal, L"Resize", 2, resize_col, resize_row); // Attention: order of parameters reversed!!!
		AutoWrap(DISPATCH_PROPERTYPUT, NULL, range.pdispVal, L"Value", 1, data);
		VariantClear(&dest);

	}

	void ExcelLink::write(const VARIANT& data, const std::string& cell) const
	{
		int row = static_cast<int>(ExcelCell::excelC2RC(cell).row());
		int col = static_cast<int>(ExcelCell::excelC2RC(cell).column());
		write(data, row, col);
	}

	VARIANT ExcelLink::read(int startrow, int startcol, int rows, int cols) const
	{
		// Get Worksheet Data
		VARIANT offset_row = XLL::VValue<int>::make(startrow-1); 
		VARIANT offset_col = XLL::VValue<int>::make(startcol-1);
		VARIANT resize_row = XLL::VValue<int>::make( rows );
		VARIANT resize_col = XLL::VValue<int>::make( cols );

		VARIANT data, dest, range;
		VariantInit(&data);
		VariantInit(&range);
		VariantInit(&dest); dest.vt = VT_BSTR; dest.bstrVal = SysAllocString(L"A1");
		AutoWrap(DISPATCH_PROPERTYGET, &range, m_pSheet, L"Range", 1, dest);
		AutoWrap(DISPATCH_PROPERTYGET, &range, range.pdispVal, L"Offset", 2, offset_col, offset_row); // Attention: order of parameters reversed!!!
		AutoWrap(DISPATCH_PROPERTYGET, &range, range.pdispVal, L"Resize", 2, resize_col, resize_row); // Attention: order of parameters reversed!!!
		AutoWrap(DISPATCH_PROPERTYGET, &data,  range.pdispVal, L"Value", 0);
		VariantClear(&dest);

		// Need to make a new physical copy of the data
		// NOTE: rgsabound requires the dimensions to be in reversed order!!!
		long row_start = data.parray->rgsabound[1].lLbound;
		long col_start = data.parray->rgsabound[0].lLbound;
		long rows_ = data.parray->rgsabound[1].cElements;
		long cols_ = data.parray->rgsabound[0].cElements;

		SAFEARRAY* sa = V_ARRAY(&data);
		VARIANT va = XLL::VClass::newVARIANT(rows_, cols_);

		// Add to VARIANT
		VARIANT local;
		unsigned int local_row = 0;
		unsigned int local_col = 0;
		long index[2];
		for (long i=row_start; i<row_start+rows_; i++){
			local_col = 0;
			for (long j=col_start; j<col_start+cols_; j++){
				index[0] = i;
				index[1] = j;
				HRESULT hr = SafeArrayGetElement(sa, index, &local);
				XLL::VClass::setElement(va, local, local_row, local_col);
				++local_col;
			}
			++local_row;
		}
		return va;
	}

	VARIANT ExcelLink::read(const std::string& datarange) const
	{
		// Get Worksheet Data
		VARIANT data, dest, range;
		VariantInit(&data);
		VariantInit(&range);
		VariantInit(&dest); dest.vt = VT_BSTR; dest.bstrVal = SysAllocString(bstr_t(datarange.c_str())); 
		HRESULT res = AutoWrap(DISPATCH_PROPERTYGET, &range, m_pSheet, L"Range", 1, dest);
		if (FAILED(res)){
			MessageBox (NULL, std::string(std::string(__FUNCTION__) + " can not establish range '" + datarange + "'!").c_str(), "ERROR!", MB_OK);
			throw std::exception();
		}
		res = AutoWrap(DISPATCH_PROPERTYGET, &data, range.pdispVal, L"Value", 0);
		if (FAILED(res)){
			MessageBox (NULL, std::string(std::string(__FUNCTION__) + " can not establish 'VALUE' on range!").c_str(), "ERROR!", MB_OK);
			throw std::exception();
		}
		res = VariantClear(&dest);
		if (FAILED(res)){
			MessageBox (NULL, std::string(std::string(__FUNCTION__) + " can not clear values!").c_str(), "ERROR!", MB_OK);
			throw std::exception();
		}

		// Need to make a new physical copy of the data
		// NOTE: rgsabound requires the dimensions to be in reversed order!!!
		long row_start = data.parray->rgsabound[1].lLbound;
		long col_start = data.parray->rgsabound[0].lLbound;
		long rows_ = data.parray->rgsabound[1].cElements;
		long cols_ = data.parray->rgsabound[0].cElements;

		SAFEARRAY* sa = V_ARRAY(&data);
		VARIANT va = XLL::VClass::newVARIANT(rows_, cols_);

		// Add to VARIANT
		VARIANT local;
		unsigned int local_row = 0;
		unsigned int local_col = 0;
		long index[2];
		for (long i=row_start; i<row_start+rows_; i++){
			local_col = 0;
			for (long j=col_start; j<col_start+cols_; j++){
				index[0] = i;
				index[1] = j;
				HRESULT hr = SafeArrayGetElement(sa, index, &local);
				XLL::VClass::setElement(va, local, local_row, local_col);
				++local_col;
			}
			++local_row;
		}
		return va;
	}

	void ExcelLink::recalculate() const
	{
		static DISPID dispid = 0;
		DISPPARAMS Params;
		char cErr[64];
		HRESULT hr;

		//DISPPARAMS has four members
		Params.rgdispidNamedArgs = NULL;
		Params.rgvarg = NULL;
		Params.cArgs = 0;
		Params.cNamedArgs = 0;

		if (dispid == 0) { //first call to this function
			wchar_t *ucName = SysAllocString(L"Calculate");
			hr = m_pSheet->GetIDsOfNames(IID_NULL, &ucName, 1, LOCALE_SYSTEM_DEFAULT, &dispid);
			if (FAILED(hr)) {
				sprintf_s(cErr, "Error, hr = 0x%081x", hr);
				MessageBox(NULL, cErr, "GetIDsOfNames", MB_OK | MB_SETFOREGROUND);
			}
		}
		hr = m_pSheet->Invoke(dispid, IID_NULL, LOCALE_SYSTEM_DEFAULT, DISPATCH_METHOD, &Params, NULL, NULL, NULL);
		if (FAILED(hr)) {
			sprintf_s(cErr, "Error, hr = 0x%081x", hr);
			MessageBox(NULL, cErr, "Calculate", MB_OK | MB_SETFOREGROUND);
		}
	}

	void ExcelLink::setFonts(const std::string& rangeValue, int TextColor, bool BoldFont, bool italicFont) const
	{
		VARIANT result1;
		VariantInit(&result1);
		VARIANT range;
		VariantInit(&range);
		range.vt = VT_BSTR;
		_bstr_t address = _bstr_t(rangeValue.c_str());
		range.bstrVal = address;
		AutoWrap(DISPATCH_PROPERTYGET, &result1, m_pSheet, L"Range", 1, range);
		if (result1.vt == VT_DISPATCH)
		{
			VARIANT result2;
			VariantInit(&result2);
			AutoWrap(DISPATCH_PROPERTYGET, &result2, result1.pdispVal, L"Font", 0);
			if (result2.vt == VT_DISPATCH)
			{
				//CHANGING BACKGROUND CAN BE INSERTED HERE
				if (TextColor > 0)
				{
					VARIANT result6;
					VariantInit(&result6);
					VARIANT color;
					VariantInit(&color);
					color.vt = VT_I4;
					color.intVal = TextColor;
					AutoWrap(DISPATCH_PROPERTYPUT, &result6, result2.pdispVal, L"Color", 1, color);
					int res6 = result6.vt;
				}
				//CHANGING FONTS CAN BE INSERTED HERE
				if (BoldFont)
				{
					VARIANT result6;
					VariantInit(&result6);
					VARIANT bold;
					VariantInit(&bold);
					bold.vt = VT_BOOL;
					bold.intVal = BoldFont;
					AutoWrap(DISPATCH_PROPERTYPUT, &result6, result2.pdispVal, L"Bold", 1, bold);
					int res6 = result6.vt;
				}
				if (italicFont) {
					VARIANT result6;
					VariantInit(&result6);
					VARIANT italic;
					VariantInit(&italic);
					italic.vt = VT_BOOL;
					italic.intVal = (italicFont ? 1 : 0);
					AutoWrap(DISPATCH_PROPERTYPUT, &result6, result2.pdispVal, L"Italic", 1, italic);
					int res6 = result6.vt;
				}
				result2.pdispVal->Release();
			}
			result1.pdispVal->Release();
		}
	}

	void ExcelLink::setBackground(const std::string& rangeValue, int BackgroundColor) const
	{
		VARIANT result1;
		VariantInit(&result1);
		VARIANT range;
		VariantInit(&range);
		range.vt = VT_BSTR;
		_bstr_t address = _bstr_t(rangeValue.c_str());
		range.bstrVal = address;
		AutoWrap(DISPATCH_PROPERTYGET, &result1, m_pSheet, L"Range", 1, range);
		if (result1.vt == VT_DISPATCH)
		{
			VARIANT result2;
			VariantInit(&result2);
			AutoWrap(DISPATCH_PROPERTYGET, &result2, result1.pdispVal, L"Interior", 0);
			if (result2.vt == VT_DISPATCH)
			{
				//CHANGING BACKGROUND CAN BE INSERTED HERE
				if (BackgroundColor > 0)
				{
					VARIANT result6;
					VariantInit(&result6);
					VARIANT color;
					VariantInit(&color);
					color.vt = VT_I4;
					color.intVal = BackgroundColor;
					AutoWrap(DISPATCH_PROPERTYPUT, &result6, result2.pdispVal, L"Color", 1, color);
					int res6 = result6.vt;
				}
				result2.pdispVal->Release();
			}
			result1.pdispVal->Release();
		}
	}

	void ExcelLink::setColumnWidth(const std::string& rangeValue, int ColumnWidthValue, bool Autoflag) const
	{
		VARIANT result1; 
		VariantInit ( & result1); 
		VARIANT range; 
		VariantInit ( & range); 
		range.vt = VT_BSTR; 
		_bstr_t address = _bstr_t (rangeValue.c_str ()); 
		range.bstrVal = address; 		
		AutoWrap(DISPATCH_PROPERTYGET, & result1, m_pSheet, L"Range", 1, range); 
		if (result1.vt == VT_DISPATCH) 
		{ 
			VARIANT result2; 
			VariantInit ( & result2); 				
			AutoWrap(DISPATCH_PROPERTYGET, & result2, result1.pdispVal, L"EntireColumn", 0); 
			if (result2.vt == VT_DISPATCH) {
				if (Autoflag){
					AutoWrap(DISPATCH_METHOD, NULL, result2.pdispVal, L"AutoFit",0); 									
				}
				else{
					VARIANT result3; 
					VariantInit ( & result3); 
					VARIANT columnWidth; 
					VariantInit ( & columnWidth); 
					columnWidth.vt = VT_I4; 
					columnWidth.intVal = ColumnWidthValue; 
					AutoWrap(DISPATCH_PROPERTYPUT, & result3, result2.pdispVal, L"ColumnWidth", 1, columnWidth);
				}
			}
			result2.pdispVal -> Release ();
		}
	}

	void ExcelLink::deleteRows(const std::string& rangeValue) const
	{
		VARIANT result1; 
		VariantInit ( & result1); 
		VARIANT range; 
		VariantInit ( & range); 
		range.vt = VT_BSTR; 
		_bstr_t address = _bstr_t (rangeValue.c_str ()); 
		range.bstrVal = address; 		
		AutoWrap(DISPATCH_PROPERTYGET, & result1, m_pSheet, L"Range", 1, range); 
		if (result1.vt == VT_DISPATCH) 
		{ 
			VARIANT result2; 
			VariantInit ( &result2); 				
			AutoWrap(DISPATCH_PROPERTYGET, &result2, result1.pdispVal, L"EntireRow", 0); 
			if (result2.vt == VT_DISPATCH) {
				AutoWrap(DISPATCH_METHOD, NULL, result2.pdispVal, L"Delete",0); 
			}
			result2.pdispVal -> Release ();
		}
		result1.pdispVal -> Release ();
	}

	void ExcelLink::runMethod(const std::string& rangeValue, LPOLESTR methodName) const
	{
		VARIANT result1; 
		VariantInit ( & result1); 
		VARIANT range; 
		VariantInit ( & range); 
		range.vt = VT_BSTR; 
		_bstr_t address = _bstr_t (rangeValue.c_str ()); 
		range.bstrVal = address; 		
		AutoWrap(DISPATCH_PROPERTYGET, & result1, m_pSheet, L"Range", 1, range); 
		if (result1.vt == VT_DISPATCH) 
		{ 
			VARIANT result2; 
			VariantInit ( &result2); 				
			AutoWrap(DISPATCH_METHOD, NULL, result1.pdispVal, methodName, 0); 
		}
		result1.pdispVal -> Release ();
	}

	void ExcelLink::runMethod(const std::string& rangeValue, LPOLESTR methodName, const std::string& arg1, const bool isOptional) const
	{
		VARIANT result1; 
		VariantInit ( & result1); 
		VARIANT range; 
		VariantInit ( & range); 
		range.vt = VT_BSTR; 
		_bstr_t address = _bstr_t (rangeValue.c_str ()); 
		range.bstrVal = address; 		
		AutoWrap(DISPATCH_PROPERTYGET, & result1, m_pSheet, L"Range", 1, range); 
		if (result1.vt == VT_DISPATCH) 
		{ 
			VARIANT result2; 
			VariantInit ( &result2); 	
			VARIANT varg1;
			VariantInit(&varg1);
			if (isOptional){
				varg1.vt = VT_ERROR;
				varg1.scode = DISP_E_PARAMNOTFOUND;
			}
			else
				varg1.vt = VT_BSTR;
			varg1.bstrVal = _bstr_t (arg1.c_str ()); 
			AutoWrap(DISPATCH_METHOD, NULL, result1.pdispVal, methodName, 1, varg1); 
		}
		result1.pdispVal -> Release ();
	}

	
	bool ExcelLink::ExcelCell::operator==(const ExcelCell& cell) const
	{
		return m_row == cell.row() && m_column == cell.column();
	}

	bool ExcelLink::ExcelCell::operator==(const ExcelCell& cell)
	{
		return m_row == cell.row() && m_column == cell.column();
	}

	bool ExcelLink::ExcelCell::operator<(const ExcelCell& cell) const
	{
		if (this->m_column == cell.column())
			return this->m_row < cell.row();
		else
			return this->m_column < cell.column();
	}

	std::ostream& ExcelLink::ExcelCell::operator<<(std::ostream& str) const
	{
		str << "(R" << this->m_row << "C" << this->m_column << ", " << excelRC2C(*this) << ")";
		return str;
	}

	std::ostream& ExcelLink::ExcelCell::operator<<(std::ostream& str)
	{
		str << "(R" << this->m_row << "C" << this->m_column << ", " << excelRC2C(*this) << ")";
		return str;
	}

	bool ExcelLink::ExcelCell::isScalar(const std::pair<ExcelCell, ExcelCell>& cellPair)
	{
		return cellPair.first == cellPair.second;
	}

	std::string ExcelLink::ExcelCell::createRange(const std::pair<ExcelCell, ExcelCell>& cellPair)
	{
		if (cellPair.first == cellPair.second)
			return excelRC2C(cellPair.first);
		else
			return excelRC2C(cellPair.first) + ":" + excelRC2C(cellPair.second);
	}

	ExcelLink::ExcelCell ExcelLink::ExcelCell::excelC2RC(const std::string& refC)
	{
		if (refC.size() < 2)
			throw std::runtime_error(std::string("Error: '").append(refC).append("' is not a valid cell reference!").c_str());
		//remove $
		std::string refCellCopy(refC);
		bool fixedCol = refCellCopy[0] == '$';
		if (refCellCopy[0] == '$')
			refCellCopy.erase(0, 1);
		size_t pos = refCellCopy.find('$', 1);
		bool fixedRow = pos != std::string::npos;
		if (pos != std::string::npos)
			refCellCopy.erase(pos, 1);

		Excel_CellRef_Type cellRefType = Free;
		if (fixedCol || fixedRow) {
			if (fixedCol && !fixedRow)
				cellRefType = FixedCol;
			else if (!fixedCol && fixedRow)
				cellRefType = FixedRow;
			else
				cellRefType = Fixed;
		}

		const size_t numberIndex = refCellCopy.find_first_of("0123456789", 0);
		if (numberIndex == std::string::npos)
			throw std::runtime_error(std::string("Error: '").append(refC).append("' is not a valid cell reference!").c_str());
		const unsigned int row = atoi(refCellCopy.substr(numberIndex).c_str());
		unsigned int column = (unsigned int)(refCellCopy[0] - 'A') + 1;
		for (unsigned int i = 1; i<numberIndex; ++i) {
			column *= 26;
			column += (unsigned int)(refCellCopy[i] - 'A') + 1;
		}
		if (column > 16384)
			throw std::runtime_error(std::string("Error: '").append(refC).append("' is not a valid cell reference!").c_str());
		return ExcelCell(row, column, cellRefType);
	}

	std::string ExcelLink::ExcelCell::excelRC2C(const ExcelCell& refRC)
	{
		std::string tmp;
		unsigned int div = static_cast<int>(refRC.column());
		unsigned int remainder;
		unsigned int i = 0;
		char buffer[50];
		const unsigned int rad = 26;
		//first letter
		remainder = div % 26;
		if (remainder == 0)
			remainder = 26;

		if (refRC.m_refType == Fixed || refRC.m_refType == FixedCol)
			buffer[i++] = '$';

		buffer[i++] = 'A' + remainder - 1;
		if (refRC.m_column > 26) {
			//second letter
			div = (refRC.m_column - 1) / 26;
			remainder = div%rad;
			if (remainder == 0)
				remainder = rad;
			buffer[i++] = 'A' + remainder - 1;
			//third letter
			if (refRC.m_column > 702) {
				buffer[i++] = 'A' + ((refRC.m_column - 27) / 26 / 26) - 1;
			}
		}
		buffer[i] = '\0';
		_strrev(buffer);

		char ret[50];
		if (refRC.m_refType == Fixed || refRC.m_refType == FixedRow)
			sprintf_s(ret, "%s$%d", buffer, refRC.m_row);
		else
			sprintf_s(ret, "%s%d", buffer, refRC.m_row);
		return std::string(ret);
	}

	ExcelLink::ExcelCell ExcelLink::ExcelCell::excelRCoffset(const ExcelCell& refRC, const size_t rowOffset, const size_t columnOffset, const Excel_CellRef_Type& refType)
	{
		return excelRCoffset_(refRC, static_cast<int>(rowOffset), static_cast<int>(columnOffset), refType);
	}

	ExcelLink::ExcelCell ExcelLink::ExcelCell::excelRCoffset_(const ExcelCell& refRC, const int rowOffset, const int columnOffset, const Excel_CellRef_Type& refType)
	{
		if (rowOffset < 0 && refRC.m_row + rowOffset < 1)
			throw std::runtime_error("Error: invalid row after offset!");
		if (columnOffset < 0 && refRC.m_column + columnOffset < 1)
			throw std::runtime_error("Error: invalid column after offset!");
		return ExcelCell(static_cast<unsigned int>(refRC.m_row + rowOffset), static_cast<unsigned int>(refRC.m_column + columnOffset), refType);
	}

	std::string ExcelLink::ExcelCell::excelCoffset(const std::string& refC, const size_t rowOffset, const size_t columnOffset, const Excel_CellRef_Type& refType)
	{
		return excelCoffset_(refC, static_cast<int>(rowOffset), static_cast<int>(columnOffset), refType);
	}

	std::string ExcelLink::ExcelCell::excelCoffset_(const std::string& refC, const int rowOffset, const int columnOffset, const Excel_CellRef_Type& refType)
	{
		ExcelCell refCellRC = excelC2RC(refC);
		return excelRC2C(excelRCoffset(refCellRC, rowOffset, columnOffset, refType));
	}

	void ExcelLink::ExcelCell::unitTestCRCconversion(void)
	{
		std::vector<std::string> check;
		//check
		const unsigned int cols[] = { 1,25,26,27,675,676,677,700,701,702,703,1378,1379,1380,1404,1405,1406,1430,1431,16384 };
		const unsigned int n = sizeof(cols) / sizeof(*cols);
		for (size_t i = 0; i<n; ++i) {
			ExcelCell cellR1C1(1, cols[i]);
			std::string cellA1 = excelRC2C(cellR1C1);
			ExcelCell cellR1C1_Test = excelC2RC(cellA1);
			std::string cellA1_Test = excelRC2C(cellR1C1_Test);
			if (cellA1_Test != cellA1) {
				std::stringstream stream;
				stream << "failed test on cols[" << i << "]=" << cols[i] << "with " << cellA1 << "!=" << cellA1_Test << "!";
				throw std::runtime_error(stream.str().c_str());
			}
			// std::cout << cellR1C1 << "\t" << cellA1 << "\t" << cellR1C1_Test << "\t" << cellA1_Test << std::endl;
		}
		//check
		const std::string cells[] = { "A2454", "B2464", "AY6", "AZ1", "BA2", "ZZ1", "ZY1", "AAA1" };
		const unsigned int n2 = sizeof(cells) / sizeof(*cells);
		for (size_t i = 0; i<n2; ++i) {
			ExcelCell cellR1C1_Test = excelC2RC(cells[i]);
			std::string cellA1_Test = excelRC2C(cellR1C1_Test);
			if (cellA1_Test != cells[i]) {
				std::stringstream stream;
				stream << "Error: failed test on cols[" << i << "]=" << cells[i] << "!=" << cellA1_Test << "!";
				throw std::runtime_error(stream.str().c_str());
			}
			// std::cout << cells[i] << "\t" << cellR1C1_Test << "\t" << cellA1_Test << std::endl;
		}
	}


	//
	//   Open an Excel file, write to it and format the result range
	//

	void ExcelLinkTest(const std::string& directoryName, const std::string& fileName)
	{
		// XLL::ExcelLink el("ORE.xlsm", "Test", true, true);
		
		XLL::ExcelLink el(directoryName, fileName, "Test", true, true);
		el.write(std::vector<std::string>(2, "hmm"), 3, 2, false);
		el.write(std::vector<std::string>(2, "huu"), 4, 2, false);
		el.write(std::vector<std::string>(6, "key"), "B5", true);
		el.write(std::vector<double>(6, 755309), "C5", true);

		el.setBackground("B3:C4", RGB(36, 64, 98));
		el.setFonts("B3:C4", RGB(255, 255, 255), true);
		el.setBackground("B5:C10", RGB(220, 230, 241));

		// el.saveAndClose();


	}

	//
	//   FUNCTION: AutoWrap(int, VARIANT*, IDispatch*, LPOLESTR, int,...)
	//
	//   PURPOSE: Automation helper function. It simplifies most of the low-level 
	//      details involved with using IDispatch directly. Feel free to use it 
	//      in your own implementations. One caveat is that if you pass multiple 
	//      parameters, they need to be passed in reverse-order.
	//
	//   PARAMETERS:
	//      * autoType - Could be one of these values: DISPATCH_PROPERTYGET, 
	//      DISPATCH_PROPERTYPUT, DISPATCH_PROPERTYPUTREF, DISPATCH_METHOD.
	//      * pvResult - Holds the return value in a VARIANT.
	//      * pDisp - The IDispatch interface.
	//      * ptName - The property/method name exposed by the interface.
	//      * cArgs - The count of the arguments.
	//
	//   RETURN VALUE: An HRESULT value indicating whether the function succeeds 
	//      or not. 
	//
	//   EXAMPLE: 
	//      AutoWrap(DISPATCH_METHOD, NULL, pDisp, L"call", 2, parm[1], parm[0]);
	//

	HRESULT AutoWrap(int autoType, VARIANT *pvResult, IDispatch *pDisp,
		LPCOLESTR ptName, int cArgs...)
	{
		// Begin variable-argument list
		va_list marker;
		va_start(marker, cArgs);

		if (!pDisp)
		{
			MessageBox(NULL, "NULL IDispatch passed to AutoWrap()!", "ERROR!", MB_OK);
			throw std::exception();
			return E_INVALIDARG;
		}

		// Variables used
		DISPPARAMS dp = { NULL, NULL, 0, 0 };
		DISPID dispidNamed = DISPID_PROPERTYPUT;
		DISPID dispID;
		HRESULT hr;

		// Get DISPID for name passed
		LPOLESTR ptName_[1];
		ptName_[0] = const_cast<LPOLESTR>(ptName);
		hr = pDisp->GetIDsOfNames(IID_NULL, ptName_, 1, LOCALE_USER_DEFAULT, &dispID);
		if (FAILED(hr))
		{
			MessageBox(NULL, "IDispatch::GetIDsOfNames failed!", "ERROR!", MB_OK);
			throw std::exception();
			return hr;
		}

		// Allocate memory for arguments
		VARIANT *pArgs = new VARIANT[cArgs + 1];
		// Extract arguments...
		for (int i = 0; i < cArgs; i++)
		{
			pArgs[i] = va_arg(marker, VARIANT);
		}

		// Build DISPPARAMS
		dp.cArgs = cArgs;
		dp.rgvarg = pArgs;

		// Handle special-case for property-puts
		if (autoType & DISPATCH_PROPERTYPUT)
		{
			dp.cNamedArgs = 1;
			dp.rgdispidNamedArgs = &dispidNamed;
		}

		// Make the call
		EXCEPINFO pExcepInfo = { 0, 0, NULL, NULL, NULL, 0, NULL, NULL, 0 };
		UINT puArgErr = 0;
		hr = pDisp->Invoke(dispID, IID_NULL, LOCALE_SYSTEM_DEFAULT,
			autoType, &dp, pvResult, &pExcepInfo, &puArgErr);
		if (FAILED(hr))
		{
			char str1[] = "IDispatch::Invoke failed";
			char result[1024];
			strcpy_s(result, str1);
			if (pExcepInfo.bstrDescription) {
				_bstr_t str2 = pExcepInfo.bstrDescription;
				strcat_s(result, " with description ");
				strcat_s(result, (char*)str2);
			}
			else {
				strcat_s(result, "!");
			}
			MessageBox(NULL, result, "ERROR!", MB_OK);
			delete[] pArgs;
			throw std::exception();
			return hr;
		}

		// End variable-argument section
		va_end(marker);
		delete[] pArgs;
		return hr;

	}

}

#endif