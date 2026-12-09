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

#ifndef DATA_VARIANT_CONVERTER
#define DATA_VARIANT_CONVERTER

#include "src/Data/Variant.h"

#if defined(_WIN64) && defined(_XL)

#include "src/Data/ExcelLink/OperUtils.h"
#include "src/Data/ExcelLink/VariantUtils.h"


namespace DTA {

 class VariantTools {
 public:
     // Conversions

     static Variant getOPER(const XLL::OPER* xl);
     static void setOPER(XLL::OPER* xl, const Variant& va );
     static Variant getVARIANT(const VARIANT& va);
     static void setVARIANT(VARIANT& va, const Variant& va_in);

 };
}

#endif // defined(_WIN64) && defined(_XL)

#endif
