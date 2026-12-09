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

#include "src/Data/VariantConverter.h"
#include "src/Data/Variant.h"

#include <math.h>

namespace DTA {

 // ***********************************************************************************************//
 // OPER interface

   Variant VariantTools::getOPER(const XLL::OPER* xl)
   {
       if (XLL::OPERValue<double>::isValue(xl))
           return Variant(XLL::OPERValue<double>::get(xl));
       if (XLL::OPERValue<int>::isValue(xl))
           return Variant(XLL::OPERValue<int>::get(xl));
       if (XLL::OPERValue<std::string>::isValue(xl))
           return Variant(XLL::OPERValue<std::string>::get(xl));
       if (XLL::OPERValue<bool>::isValue(xl))
           return Variant(XLL::OPERValue<bool>::get(xl));

       if (XLL::OPERGet::isVector(xl) || XLL::OPERGet::isMatrix(xl)) {
           size_t rows = XLL::OPERGet::rows(xl);
           size_t cols = XLL::OPERGet::cols(xl);
           if (rows == 1 && cols == 1) {
               XLL::OPER* tmp = XLL::OPERGet::matrixCell(xl, 0, 0);
               if (XLL::OPERValue<double>::isValue(tmp))
                   return Variant(XLL::OPERValue<double>::get(tmp));
               else if (XLL::OPERValue<int>::isValue(tmp))
                   return Variant(XLL::OPERValue<int>::get(tmp));
               else if (XLL::OPERValue<std::string>::isValue(tmp))
                   return Variant(XLL::OPERValue<std::string>::get(tmp));
               else if (XLL::OPERValue<bool>::isValue(tmp))
                   return Variant(XLL::OPERValue<bool>::get(tmp));
               return Variant();
           }
           Variant nv(static_cast<size_t>(rows), static_cast<size_t>(cols));

           for (size_t row = 0; row < rows; ++row) {
               for (size_t col = 0; col < cols; ++col) {
                   XLL::OPER* tmp = XLL::OPERGet::matrixCell(xl, row, col);
                   Variant nv_element;
                   if (XLL::OPERValue<double>::isValue(tmp))
                       nv_element = Variant(XLL::OPERValue<double>::get(tmp));
                   else if (XLL::OPERValue<int>::isValue(tmp))
                       nv_element = Variant(XLL::OPERValue<int>::get(tmp));
                   else if (XLL::OPERValue<std::string>::isValue(tmp))
                       nv_element = Variant(XLL::OPERValue<std::string>::get(tmp));
                   else if (XLL::OPERValue<bool>::isValue(tmp))
                       nv_element = Variant(XLL::OPERValue<bool>::get(tmp));
                   VClass::setElement(nv, nv_element, row, col);
               }
           }
           return nv;
       }
       throw VariantException("OPER Variant conversion failed!");
       return Variant();
   }

   void VariantTools::setOPER(XLL::OPER* xl, const Variant& va) {
     XLL::OPERValue<std::string>::make(xl, "");

     if (VValue<double>::isValue(va)) {
         double va_ = VValue<double>::get(va);
         if (std::isnan(va_))
             XLL::OPERValue<std::string>::make(xl, "#N/A");
         else
             XLL::OPERValue<double>::make(xl, va_);
     }
     if (VValue<int>::isValue(va))
         XLL::OPERValue<int>::make(xl, VValue<int>::get(va));
     if (VValue<bool>::isValue(va))
         XLL::OPERValue<bool>::make(xl, VValue<bool>::get(va));
     if (VValue<std::string>::isValue(va))
         XLL::OPERValue<std::string>::make(xl, VValue<std::string>::get(va));

     if (VClass::isVector(va) || VClass::isMatrix(va)) {
         size_t va_rows = VClass::rows(va), va_cols = VClass::cols(va);

         // First, determine the size of the new 'flattened' 2D OPER
         std::vector<size_t> oper_start_row(va_rows, 0), oper_row(va_rows, 0), oper_start_col(va_cols, 0),oper_col(va_cols, 0);
         for (size_t row = 0; row < va_rows; ++row) {
             for (size_t col = 0; col < va_cols; ++col) {
                 Variant nv = VClass::getElement(va, row, col);
                 if (VClass::isMatrix(nv) || VClass::isVector(nv)) {
                     XLL::OPER element;
                     setOPER(&element, nv);
                     oper_row[row] = std::max<size_t>(oper_row[row], std::max<size_t>(1,static_cast<size_t>(XLL::OPERGet::rows(&element))));
                     oper_col[col] = std::max<size_t>(oper_col[col], std::max<size_t>(1,static_cast<size_t>(XLL::OPERGet::cols(&element))));
                     XLL::OPERGet::clear(&element);
                 }
                 else {
                     oper_row[row] = std::max<size_t>(oper_row[row], 1), oper_col[col] = std::max<size_t>(oper_col[col], 1);
                 }
             }
         }
         size_t oper_rows = 0, oper_cols = 0;
         for (size_t row = 0; row < va_rows; ++row) {
             oper_start_row[row] = oper_rows;
             oper_rows += oper_row[row];
         }
         for (size_t col = 0; col < va_cols; ++col) {
             oper_start_col[col] = oper_cols;
             oper_cols += oper_col[col];
         }

         // Stop if the result's too big
         if (oper_rows * oper_cols > 25000000)
             throw VariantException("Variant too big for OPER conversion!");
         //if (oper_rows > 100000 || oper_cols > 250) throw VariantException("Variant too big for OPER conversion!");

         // Second, resize the OPER and fill ...
         XLL::OPERGet::resize(xl, oper_rows, oper_cols);
         for (size_t oper_row = 0; oper_row < oper_rows; ++oper_row) {
             for (size_t oper_col = 0; oper_col < oper_cols; ++oper_col) {
                 XLL::OPERValue<std::string>::make(XLL::OPERGet::matrixCell(xl, oper_row, oper_col), "");
             }
         }
         for (size_t row = 0; row < va_rows; ++row) {
             for (size_t col = 0; col < va_cols; ++col) {
                 Variant nv = VClass::getElement(va, row, col);
                 XLL::OPER element;
                 setOPER(&element, nv);

                 size_t rows = (XLL::OPERGet::isMatrix(&element) ? XLL::OPERGet::rows(&element) : 1);
                 size_t cols = (XLL::OPERGet::isMatrix(&element) ? XLL::OPERGet::cols(&element) : 1);
                 for (size_t oper_row = 0; oper_row < rows; ++oper_row) {
                     for (size_t oper_col = 0; oper_col < cols; ++oper_col) {
                          XLL::OPER* xl_element = XLL::OPERGet::matrixCell(xl, oper_start_row[row] + oper_row,oper_start_col[col] + oper_col);
                          if (XLL::OPERValue<double>::isValue(&element))
                              XLL::OPERValue<double>::make(xl_element, XLL::OPERValue<double>::get(&element));
                          if (XLL::OPERValue<int>::isValue(&element))
                              XLL::OPERValue<int>::make(xl_element, XLL::OPERValue<int>::get(&element));
                          if (XLL::OPERValue<bool>::isValue(&element))
                              XLL::OPERValue<bool>::make(xl_element, XLL::OPERValue<bool>::get(&element));
                          if (XLL::OPERValue<std::string>::isValue(&element))
                              XLL::OPERValue<std::string>::make(xl_element, XLL::OPERValue<std::string>::get(&element));
                          if (XLL::OPERGet::isVector(&element) || XLL::OPERGet::isMatrix(&element)) {
                              XLL::OPER* el_element = XLL::OPERGet::matrixCell(&element, oper_row, oper_col);
                              if (XLL::OPERValue<double>::isValue(el_element))
                                  XLL::OPERValue<double>::make(xl_element, XLL::OPERValue<double>::get(el_element));
                              if (XLL::OPERValue<int>::isValue(el_element))
                                  XLL::OPERValue<int>::make(xl_element, XLL::OPERValue<int>::get(el_element));
                              if (XLL::OPERValue<bool>::isValue(el_element))
                                  XLL::OPERValue<bool>::make(xl_element, XLL::OPERValue<bool>::get(el_element));
                              if (XLL::OPERValue<std::string>::isValue(el_element))
                                  XLL::OPERValue<std::string>::make(xl_element,XLL::OPERValue<std::string>::get(el_element));
                          }
                     }
                 }
                 XLL::OPERGet::clear(&element);
             }
         }
     }
 }

   // ***********************************************************************************************//
   // DTA::Variant interface

   Variant VariantTools::getVARIANT(const VARIANT& va)
   {
       Variant va_out;
       switch (va.vt) {
       case VT_NULL:
       case VT_EMPTY:
           va_out = Variant();
           break;
       case VT_DATE:
       case VT_R8:
           va_out = Variant(XLL::VValue<double>::get(va));
           break;
       case VT_I2:
           va_out = Variant(XLL::VValue<int>::get(va));
           break;
       case VT_I4:
           va_out = Variant(static_cast<long>(XLL::VValue<int>::get(va)));
           break;
       case VT_BSTR:
           va_out = Variant(XLL::VValue<std::string>::get(va));
           break;
       case VT_BOOL:
           va_out = Variant(XLL::VValue<bool>::get(va));
           break;
       case (VT_ARRAY | VT_VARIANT):
       {
           size_t rows = XLL::VClass::rows(va);
           size_t cols = XLL::VClass::cols(va);

           va_out = VClass::newVariant(rows, cols);
           for (size_t i = 0; i < rows; ++i) {
               for (size_t j = 0; j < cols; ++j) {
                   VClass::setElement(va_out, getVARIANT(XLL::VClass::getElement(va, i, j)), i, j);
               }
           }

           break;
       }
       default:
           break;
     }
     return va_out;
 }

 void VariantTools::setVARIANT(VARIANT& va, const Variant& va_in)
 {
     XLL::VClass::clear(va);
     switch (va_in.type()) {
     case VariantType::Empty:
     case VariantType::Unknown:
         va.vt = VT_EMPTY;
         break;
     case VariantType::Double:
         {
             double dVal = VValue<double>::get(va_in);
             if (std::isnan(dVal)) {
                 va.vt = VT_BSTR;
                 va.bstrVal = XLL::s2b("#N/A");
             }
             else {
                 va.vt = VT_R8;
                 va.dblVal = dVal;
             }
         }
         break;
     case VariantType::Integer:
         va.vt = VT_I2;
         va.iVal = VValue<int>::get(va_in);
         break;
     case VariantType::Long:
         va.vt = VT_I4;
         va.lVal = VValue<long>::get(va_in);
         break;
     case VariantType::String:
         va.vt = VT_BSTR;
         va.bstrVal = XLL::s2b(VValue<std::string>::get(va_in));
         break;
     case VariantType::Bool:
         va.vt = VT_BOOL;
         va.boolVal = VValue<bool>::get(va_in);
         break;
     case VariantType::Variant_:
     {
         va.vt = (VT_ARRAY | VT_VARIANT);
         size_t rows = VClass::rows(va_in);
         size_t cols = VClass::cols(va_in);

         va = XLL::VClass::newVARIANT(rows, cols);
         for (size_t i = 0; i < rows; ++i) {
             for (size_t j = 0; j < cols; ++j) {
                 VARIANT va_element;
                 setVARIANT(va_element, VClass::getElement(va_in, i, j));
                 XLL::VClass::setElement(va, va_element, i, j);
             }
         }
         break;
     }
     default:
         break;
     }
 }
}
