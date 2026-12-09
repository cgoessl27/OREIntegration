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

#ifndef _OREP_
#define _OREP_

#include "src/Data/Specification.h"
#include "src/Data/Variant.h"
#include "src/Interface/PyInterface.h"

#include <algorithm>

#if defined(_GCC)
#define BOOST_PYTHON_STATIC_LIB
#endif
#include <boost/python.hpp>
namespace py = boost::python;


/*  +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++  */
/*  Python list helpers +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++  */

template<class T> T fromPy(const py::object& o)
{
	// py::extract<boost::python::object> objectExtractor(l[i]);
	// py::object o = objectExtractor();
	py::extract<T> e(o);
	if (e.check())
		return e();
	else
		return T();
}

template<class T> std::vector<T> pyList2Vec(const py::list& l)
{
	std::vector<T> v;
	for (int i = 0; i < py::len(l); ++i)
	{
		v.push_back(fromPy<T>(py::object(l[i])));
	}
	return v;
}

template<class T> std::vector<std::vector<T>> pyList2Mat(const py::list& l)
{
	std::vector<std::vector<T>> m;
	for (int i = 0; i < py::len(l); ++i)
	{
		std::vector<T> v;
		if (len(l[i]) == 1)
			v.push_back(fromPy<T>(py::object(l[i])));
		else
			v = pyList2Vec<T>(py::object(l[i]));
		m.push_back(v);
	}
	return m;
}

template<class T> py::list toPyList(const std::vector<T>& v)
{
	py::list l;
	for (auto it : v)
		l.append(it);
	return l;
}

template<class T> py::list toPyList(const std::vector<std::vector<T>>& m)
{
	py::list l;
	for (auto it : m)
		l.append(toPyList(it));
	return l;
}

/*  +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++  */


namespace PYT {

	std::string Greet();
	std::string WhatAmI(py::object o);

	size_t cols(const DTA::Variant& variant);
	size_t rows(const DTA::Variant& variant);
	unsigned int vtype(const DTA::Variant& variant);

	void setElement(DTA::Variant& variant, const DTA::Variant& value, const size_t row, const size_t col);
	DTA::Variant getElement(DTA::Variant& variant, const size_t row, const size_t col);

	int getInt(const DTA::Variant& variant);
	long getLong(const DTA::Variant& variant);
	double getDouble(const DTA::Variant& variant);
	std::string getString(const DTA::Variant& variant);
	bool getBool(const DTA::Variant& variant);

	DTA::Variant newVariant(const py::object& o);
	py::object newPy(DTA::Variant& variant);

	void specPut(DTA::Specification& spec, const DTA::Variant& v, const std::string& key);
	DTA::Variant specGet(DTA::Specification& spec, const std::string& key);
	void specPutGroup(DTA::Specification& spec, const DTA::Variant& v, const std::string& key, const std::string& group);
	DTA::Variant specGetGroup(DTA::Specification& spec, const std::string& key, const std::string& group);

}


/*  +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++  */
/*  Python function interface++++++++++++++++++++++++++++++++++++++++++++++++++++++++++  */

BOOST_PYTHON_MODULE(OREPython)
{
	py::def("Greet", PYT::Greet);
	py::def("WhatAmI", PYT::WhatAmI);

	py::def("cols", PYT::cols);
	py::def("rows", PYT::rows);
	py::def("vtype", PYT::vtype);

	py::def("setElement", PYT::setElement);
	py::def("getElement", PYT::getElement);
	py::def("newVariant", PYT::newVariant);
	py::def("newPy", PYT::newPy);

	py::def("getInt", PYT::getInt);
	py::def("getLong", PYT::getLong);
	py::def("getDouble", PYT::getDouble);
	py::def("getString", PYT::getString);
	py::def("getBool", PYT::getBool);

	py::def("newPy", PYT::newPy);
	py::def("newPy", PYT::newPy);

	py::def("OI_Function_PY", PYT::OI_Function_PY);
	py::def("OI_Query_PY", PYT::OI_Query_PY);
	py::def("OI_Result_PY", PYT::OI_Result_PY);
	py::def("OI_AdHoc_PY", PYT::OI_Generic_PY);

	py::def("specPut", PYT::specPut);
	py::def("specGet", PYT::specGet);
	py::def("specPutGroup", PYT::specPutGroup);
	py::def("specGetGroup", PYT::specGetGroup);

	py::class_<DTA::Variant>("Variant")
		.def(py::init<bool>())
		.def(py::init<int>())
		.def(py::init<long>())
		.def(py::init<std::string>())
		.def(py::init<double>())
		.def(py::init<size_t, size_t>())

		.def("typeString", &DTA::Variant::typeString)
		;

	py::class_<DTA::Specification>("Specification")
		.def(py::init<DTA::Variant>())
		;


}


#endif // _OREP_