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

#include "src/OREPython.h"

#include <typeinfo>


namespace PYT {

	std::string Greet()
	{
		return "Hi, this is OREPython!";
	}

	std::string WhatAmI(py::object o)
	{
		std::string object_classname = py::extract<std::string>(o.attr("__class__").attr("__name__"));
		return object_classname + " , that\'s what I am!";
	}

	size_t cols(const DTA::Variant& variant)
	{
		return DTA::VClass::cols(variant);
	}

	size_t rows(const DTA::Variant& variant)
	{
		return DTA::VClass::rows(variant);
	}

	unsigned int vtype(const DTA::Variant& variant)
	{
		return static_cast<unsigned int>(variant.type());
	}

	void setElement(DTA::Variant& variant, const DTA::Variant& value, const size_t row, const size_t col)
	{
		DTA::VClass::setElement(variant, value, row, col);
	}

	DTA::Variant getElement(DTA::Variant& variant, const size_t row, const size_t col)
	{
		return DTA::VClass::getElement(variant, row, col);
	}

	int getInt(const DTA::Variant& variant)
	{
		return DTA::VValue<int>::get(variant);
	}

	long getLong(const DTA::Variant& variant)
	{
		return DTA::VValue<long>::get(variant);
	}

	double getDouble(const DTA::Variant& variant)
	{
		return DTA::VValue<double>::get(variant);
	}

	std::string getString(const DTA::Variant& variant)
	{
		return DTA::VValue<std::string>::get(variant);
	}

	bool getBool(const DTA::Variant& variant)
	{
		return DTA::VValue<bool>::get(variant);
	}

	DTA::Variant newVariant(const py::object& o)
	{
		py::extract<double> d(o);
		if (d.check()) return DTA::VValue<double>::make(d());

		py::extract<std::string> s(o);
		if (s.check()) return  DTA::VValue<std::string>::make(s());

		py::extract<int> i(o);
		if (i.check()) return  DTA::VValue<int>::make(i());

		py::extract<bool> b(o);
		if (b.check()) return  DTA::VValue<bool>::make(b());

		py::extract<long> l(o);
		if (l.check()) return  DTA::VValue<long>::make(l());

		py::extract<py::list> ls(o);
		if (ls.check())
		{
			size_t cols_ = 1;
			for (int i = 0; i < py::len(ls()); ++i) {
				py::extract<std::string> s_(ls()[i]);
				py::extract<py::list> ls_(ls()[i]);
				if (!s_.check() && ls_.check()) {
					cols_ = std::max<size_t>(cols_, py::len(ls()[i]));
				}
			}

			auto v_ = DTA::VClass::newVariant(static_cast<size_t>(py::len(ls())), cols_);
			for (int i = 0; i < py::len(ls()); ++i) {
				py::extract<std::string> s_(ls()[i]);
				py::extract<py::list> ls_(ls()[i]);
				if (!s_.check()) {
					if (ls_.check()) {
						for (int j = 0; j < py::len(ls()[i]); ++j)
							DTA::VClass::setElement(v_, newVariant(ls()[i][j]), i, j);
					}
					else {
						DTA::VClass::setElement(v_, newVariant(ls()[i]), i, 0);
					}
				}
				else {
					DTA::VClass::setElement(v_, DTA::VValue<std::string>::make(s_()), i, 0);
				}

			}
			return v_;

		}
		DTA::VariantException("Error: python object conversion to variant failed!");
		return DTA::Variant();
	}

	py::object newPy(DTA::Variant& v)
	{
		switch (v.type()) {
		case DTA::VariantType::Empty:
			return py::object("EMPTY");
		case DTA::VariantType::Integer:
			return py::object(DTA::VValue<int>::get(v));
		case DTA::VariantType::Long:
			return py::object(DTA::VValue<long>::get(v));
		case DTA::VariantType::Double:
			return py::object(DTA::VValue<double>::get(v));
		case DTA::VariantType::String:
			return py::object(DTA::VValue<std::string>::get(v));
		case DTA::VariantType::Bool:
			return py::object(DTA::VValue<bool>::get(v));
		case DTA::VariantType::Variant_:
		{
			if (auto* arr = std::get_if<DTA::VariantArray>(&v.value)) {
				return toPyList(**arr);
			}
			throw DTA::VariantException("Error: variant array not set!");
		}
		default:
			throw DTA::VariantException("Error: variant conversion to python object failed!");
		};
		return py::object();
	}

	void specPut(DTA::Specification& spec, const DTA::Variant& v, const std::string& key)
	{
		spec.put(v, key);
	}

	DTA::Variant specGet(DTA::Specification& spec, const std::string& key)
	{
		return spec.get(key);
	}

	void specPutGroup(DTA::Specification& spec, const DTA::Variant& v, const std::string& key, const std::string& group)
	{
		spec.put(v, key, group);
	}

	DTA::Variant specGetGroup(DTA::Specification& spec, const std::string& key, const std::string& group)
	{
		return spec.get(key,group);
	}

}