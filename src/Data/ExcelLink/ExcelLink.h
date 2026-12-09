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


#ifndef EXCELLINK_
#define EXCELLINK_

#include <stdio.h>

#if defined(_WIN64) && defined(_XL)

#include <comdef.h>
#include <direct.h>
#include <tchar.h>
#include <string>
#include <vector>

#include "src/Data/ExcelLink/VariantUtils.h"
#include "src/Data/ExcelLink/xlcall.h"


namespace XLL {

	void ExcelLinkTest(const std::string& directoryName, const std::string& fileName);

	HRESULT AutoWrap(int autoType, VARIANT *pvResult, IDispatch *pDisp, LPCOLESTR ptName, int cArgs...);

	class ExcelLink
	{
	public:

		enum Excel_CellRef_Type { Free, FixedRow, FixedCol, Fixed };

		class ExcelCell 
		{
		private:
			unsigned int m_row;
			unsigned int m_column;
			Excel_CellRef_Type m_refType;

		public:
			ExcelCell(void)	: m_row(0), m_column(0), m_refType(Free) {}
			explicit ExcelCell(const unsigned int refRow, const unsigned int refColumn)	: m_row(refRow), m_column(refColumn), m_refType(Free)	{}
			explicit ExcelCell(const unsigned int refRow, const unsigned int refColumn, const Excel_CellRef_Type& cellRefType) : m_row(refRow), m_column(refColumn), m_refType(cellRefType) {}

			bool operator==(const ExcelCell& cell) const;
			bool operator==(const ExcelCell& cell);
			bool operator!=(const ExcelCell& cell) const { return !(this->operator==(cell)); }
			bool operator!=(const ExcelCell& cell) { return !(this->operator==(cell)); }
			bool operator<(const ExcelCell& cell) const;

			std::ostream& operator<<(std::ostream& str) const;
			std::ostream& operator<<(std::ostream& str);

			size_t row() const { return m_row; }
			size_t column() const { return m_column; }

			static bool isScalar(const std::pair<ExcelCell, ExcelCell>& cellPair);
			static std::string createRange(const std::pair<ExcelCell, ExcelCell>& cellPair);

			static ExcelCell excelC2RC(const std::string& refC);
			static std::string excelRC2C(const ExcelCell& refRC);
			static ExcelCell excelRCoffset(const ExcelCell& refRC, const size_t rowOffset, const size_t columnOffset, const Excel_CellRef_Type& refType = Free);
			static ExcelCell excelRCoffset_(const ExcelCell& refRC, const int rowOffset, const int columnOffset, const Excel_CellRef_Type& refType = Free);
			static std::string excelCoffset(const std::string& refC, const size_t rowOffset, const size_t columnOffset, const Excel_CellRef_Type& refType = Free);
			static std::string excelCoffset_(const std::string& refC, const int rowOffset, const int columnOffset, const Excel_CellRef_Type& refType = Free);

			static void unitTestCRCconversion(void);
		};
	
	private:

		enum ExcelLink_type {xlDouble, xlInteger, xlString};

		IDispatch*	m_pXL;
		IDispatch*	m_pBooks;
		IDispatch*	m_pBook;
		IDispatch*	m_pSheets;
		IDispatch*	m_pSheet;

		bool m_create_new;
		bool m_isVisible;
		bool m_createdExcelServer;
		std::string m_sheetName;

	public:

		ExcelLink(const std::string& directoryName, const std::string& fileName, const std::string& workSheet, const bool newIfNecesssary = true, const bool isVisible = true);
		ExcelLink(const std::string& workBook, const std::string& workSheet, const bool newIfNecesssary = true, const bool isVisible = true);
		~ExcelLink();

		void setExcel();
		void setFile(const std::string& directoryName, const std::string& fileName);
		void setWorkBook(const std::string& workBook);
		void setWorkSheet(const std::string& workSheet);
		void saveAndClose() const;
		void quit(const std::string& filename = std::string()) const;

		void write(const VARIANT& data, const int& row, const int& col) const;
		void write(const VARIANT& data, const std::string& cell) const;
		template<typename T> void write(const T& data, const int& row, const int& col, bool transpose = false) const;
		template<typename T> void write(const T& data, const std::string& cell, bool transpose = false) const;
		template<typename T> void write(const std::vector<T>& data, const int& row, const int& col, bool transpose = false) const;
		template<typename T> void write(const std::vector<T>& data, const std::string& cell, bool transpose = false) const;
		template<typename T> void write(const std::vector<std::vector<T> >& data, const int& row, const int& col, bool transpose = false) const;
		template<typename T> void write(const std::vector<std::vector<T> >& data, const std::string& cell, bool transpose = false) const;
		VARIANT read(int startrow, int startcol, int rows, int cols) const;
		VARIANT read(const std::string& datarange) const;

		void recalculate() const;
		void setFonts(const std::string& rangeValue, int TextColor, bool BoldFont = false, bool italic = false) const;
		void setBackground(const std::string& rangeValue, int BackgroundColor) const;
		void setColumnWidth(const std::string& rangeValue, int ColumnWidth, bool Autoflag) const;
		void deleteRows(const std::string& rangeValue) const; 

		void runMethod(const std::string& rangeValue, LPOLESTR methodName) const; 
		void runMethod(const std::string& rangeValue, LPOLESTR methodName, const std::string& arg1, const bool isOptional = false) const; 

	};


	// Templated write functions 

	template<typename T> void ExcelLink::write(const T& data, const int& row, const int& col, const bool transpose) const{
		static_assert(std::is_scalar<T>::value || std::is_same<T, std::string>::value, "wrong data type!");
		write(std::vector<std::vector<T> >(1, std::vector<T>(1, data)), row, col, transpose);
	}

	template<typename T> void ExcelLink::write(const T& data, const std::string& cell, const bool transpose) const{
		static_assert(std::is_scalar<T>::value || std::is_same<T, std::string>::value, "wrong data type!");
		write(std::vector<std::vector<T> >(1, std::vector<T>(1, data)), cell, transpose);
	}

	template<typename T> void ExcelLink::write(const std::vector<T>& data, const int& row, const int& col, const bool transpose) const{
		static_assert(std::is_scalar<T>::value || std::is_same<T, std::string>::value, "wrong data type!");
		write(std::vector<std::vector<T> >(1, data), row, col, transpose);
	}

	template<typename T> void ExcelLink::write(const std::vector<T>& data, const std::string& cell, const bool transpose) const{
		static_assert(std::is_scalar<T>::value || std::is_same<T, std::string>::value, "wrong data type!");
		write(std::vector<std::vector<T> >(1, data), cell, transpose);
	}

	template<typename T> void ExcelLink::write(const std::vector<std::vector<T> >& data, const int& row, const int& col, const bool transpose) const{
		static_assert(std::is_scalar<T>::value || std::is_same<T, std::string>::value, "wrong data type!");
		if (data.empty())
			return;
		// Initialise VARIANT to write
		VARIANT result;
		if (!transpose) 
			result = XLL::VMatrix<T>::make(data);  
		else{
			size_t rows = data.size();
			size_t cols = data[0].size();
			std::vector<std::vector<T> > tdata = std::vector<std::vector<T> >(cols, std::vector<T>(rows, T()));
			for (unsigned int row=0; row<cols; ++row){
				for (unsigned int col=0; col<rows; ++col){
					tdata[row][col] = data[col][row];
				}
			}
			result = XLL::VMatrix<T>::make(tdata);
		}
		write(result, row, col);
	}

	template<typename T> void ExcelLink::write(const std::vector<std::vector<T> >& data, const std::string& cell, const bool transpose) const
	{
		int row = static_cast<int>(ExcelCell::excelC2RC(cell).row());
		int col = static_cast<int>(ExcelCell::excelC2RC(cell).column());
		write(data, row, col, transpose);
	}

}

#endif
#endif // EXCELLINK_

