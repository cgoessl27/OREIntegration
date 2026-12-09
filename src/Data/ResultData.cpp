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


#include "src/Data/ResultData.h"

#include "src/Data/Variant.h"
#include "src/Traits/Traits.h"
#include "src/Utilities/Exception.h"

namespace DTA {

	std::map<std::string, std::map<ResultData::key_type, unsigned int> > ResultData::m_resultindices = std::map<std::string, std::map<ResultData::key_type, unsigned int> >();
	std::map<std::string, std::map<ResultData::key_type, DTA::TRAITS::DataType> > ResultData::m_resulttypes = std::map<std::string, std::map<ResultData::key_type, DTA::TRAITS::DataType> >();

	ResultData::ResultHandler<double> ResultData::m_doubleResults = ResultData::ResultHandler<double>();
	ResultData::ResultHandler< std::vector<double> > ResultData::m_vectorResults = ResultData::ResultHandler< std::vector<double> >();
	ResultData::ResultHandler< std::vector< std::vector<double> > > ResultData::m_matrixResults = ResultData::ResultHandler< std::vector< std::vector<double> > >();
	ResultData::ResultHandler<std::string> ResultData::m_stringResults = ResultData::ResultHandler<std::string>();
	ResultData::ResultHandler< std::vector<std::string> > ResultData::m_stringVectorResults = ResultData::ResultHandler< std::vector<std::string> >();
	ResultData::ResultHandler< std::vector< std::vector<std::string> > > ResultData::m_stringMatrixResults = ResultData::ResultHandler< std::vector< std::vector<std::string> > >();

	// **********************************************************************************************************

	std::string ResultData::update(const std::string& handle, const key_type& resultname, const DTA::TRAITS::DataType dtype)
	{

		std::map<std::string, std::map<key_type, unsigned int> >::iterator iti_ = m_resultindices.find(handle);
		std::map<std::string, std::map<key_type, DTA::TRAITS::DataType> >::iterator itt_ = m_resulttypes.find(handle);
		unsigned int index = 0;

		if (iti_ == m_resultindices.end() || itt_ == m_resulttypes.end()){

			std::map<key_type, unsigned int > resultIndices;
			resultIndices.insert(std::pair<key_type, unsigned int>(resultname, index));
			m_resultindices.insert(std::pair<std::string, std::map<key_type, unsigned int> >(handle, resultIndices)); 

			std::map<key_type, DTA::TRAITS::DataType > resultTypes;
			resultTypes.insert(std::pair<key_type, DTA::TRAITS::DataType>(resultname, dtype));
			m_resulttypes.insert(std::pair<std::string, std::map<key_type,DTA::TRAITS::DataType> >(handle, resultTypes)); 

		}else{

			std::map<key_type, unsigned int >::iterator iti = iti_->second.find(resultname);
			std::map<key_type, DTA::TRAITS::DataType >::iterator itt = itt_->second.find(resultname);

			if (iti == iti_->second.end() || itt == itt_->second.end()){
				iti_->second.insert(std::pair<key_type, unsigned int>(resultname, index));
				itt_->second.insert(std::pair<key_type, DTA::TRAITS::DataType>(resultname, dtype));
			}else{
				index = (1 + iti->second);
				iti->second = index;
				itt->second = dtype;
			}
		}

		std::ostringstream oo;
		oo << index;
		return resultname.handle() + OI_COUNT + oo.str();

	}

	int ResultData::clear(const std::string& handle){		

		if (!handle.empty()){
			m_resultindices.erase(handle);
			m_resulttypes.erase(handle);
			m_doubleResults.m_resultobjects.erase(handle);
			m_vectorResults.m_resultobjects.erase(handle);
			m_matrixResults.m_resultobjects.erase(handle);
			m_stringResults.m_resultobjects.erase(handle);
			m_stringVectorResults.m_resultobjects.erase(handle);
			m_stringMatrixResults.m_resultobjects.erase(handle);
		}else{
			m_resultindices.clear();
			m_resulttypes.clear();
			m_doubleResults.m_resultobjects.clear();
			m_vectorResults.m_resultobjects.clear();
			m_matrixResults.m_resultobjects.clear();
			m_stringResults.m_resultobjects.clear();
			m_stringVectorResults.m_resultobjects.clear();
			m_stringMatrixResults.m_resultobjects.clear();
		}

		return 0;
	}

	DTA::TRAITS::DataType ResultData::getType(const std::string& handle, const key_type& resultname){		

		std::map<std::string, std::map<key_type, DTA::TRAITS::DataType> >::iterator it = m_resulttypes.find(handle);

		if (it != m_resulttypes.end()){
			std::map<key_type, DTA::TRAITS::DataType >::iterator itt = it->second.find(resultname);
			if (itt != it->second.end()){
				return itt->second;
			}
		}
		return DTA::TRAITS::DataTypeInvalid;
	}

	// **********************************************************************************************************

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const double result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_DOUBLE);
		m_doubleResults.put(handle, resultname, result);

		return internalname;
	}

	double ResultData::getDouble(const std::string& handle, const key_type& resultname){
		return *m_doubleResults.get(handle, resultname);
	}

	// **********************************************************************************************************

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const std::vector<double>& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_VECTOR);
		m_vectorResults.put(handle, resultname, result);

		return internalname;
	}

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::vector<double> >& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_VECTOR);
		m_vectorResults.put(handle, resultname, result);

		return internalname;
	}

	QuantLib::ext::shared_ptr<std::vector<double> > ResultData::getVector(const std::string& handle, const key_type& resultname){
		return m_vectorResults.get(handle, resultname);
	}

	// **********************************************************************************************************

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const std::vector< std::vector<double> >& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_MATRIX);
		m_matrixResults.put(handle, resultname, result);

		return internalname;
	}

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::vector< std::vector<double> > >& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_MATRIX);
		m_matrixResults.put(handle, resultname, result);

		return internalname;
	}

	QuantLib::ext::shared_ptr<std::vector< std::vector<double> > > ResultData::getMatrix(const std::string& handle, const key_type& resultname){
		return m_matrixResults.get(handle, resultname);
	}

	// **********************************************************************************************************

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const std::string& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_STRING);
		m_stringResults.put(handle, resultname, result);

		return internalname;
	}

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::string>& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_STRING);
		m_stringResults.put(handle, resultname, result);

		return internalname;
	}

	QuantLib::ext::shared_ptr<std::string> ResultData::getString(const std::string& handle, const key_type& resultname){
		return m_stringResults.get(handle, resultname);
	}

	// **********************************************************************************************************

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const std::vector<std::string>& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_STRINGVECTOR);
		m_stringVectorResults.put(handle, resultname, result);

		return internalname;
	}

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::vector<std::string> >& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_STRINGVECTOR);
		m_stringVectorResults.put(handle, resultname, result);

		return internalname;
	}

	QuantLib::ext::shared_ptr<std::vector<std::string> > ResultData::getStringVector(const std::string& handle, const key_type& resultname){
		return m_stringVectorResults.get(handle, resultname);
	}

	// **********************************************************************************************************

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const std::vector< std::vector<std::string> >& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_STRINGMATRIX);
		m_stringMatrixResults.put(handle, resultname, result);

		return internalname;
	}

	std::string ResultData::put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::vector< std::vector<std::string> > >& result){

		std::string internalname = update(handle, resultname, DTA::TRAITS::DT_STRINGMATRIX);
		m_stringMatrixResults.put(handle, resultname, result);

		return internalname;
	}

	QuantLib::ext::shared_ptr<std::vector< std::vector<std::string> > > ResultData::getStringMatrix(const std::string& handle, const key_type& resultname){
		return m_stringMatrixResults.get(handle, resultname);
	}

	// **********************************************************************************************************

	void ResultData::get(const std::string& handle, const key_type& resultname, DTA::Variant& resultVariant)
	{
		typedef std::pair<int, key_type::return_string_type> local_key_type;
		std::vector<std::pair<local_key_type, DTA::Variant>> variantContainer;

		{
			ResultHandler<double>::objectMap::map_type doubleResults = m_doubleResults.get(handle);
			ResultHandler<double>::objectMap::map_type::const_iterator it = doubleResults.begin(), ed = doubleResults.end();
			for ( ; it != ed; ++it) 
				if (it->first.select(resultname)) {
					variantContainer.push_back(std::make_pair(local_key_type(1, it->first.KeyID_to_String()), DTA::VValue<double>::make(*(it->second))));
				}
		}
		{
			ResultHandler< std::vector<double> >::objectMap::map_type vectorResults = m_vectorResults.get(handle);
			ResultHandler< std::vector<double> >::objectMap::map_type::const_iterator it = vectorResults.begin(), ed = vectorResults.end();
			for ( ; it != ed; ++it) 
				if (it->first.select(resultname)){
					variantContainer.push_back(std::make_pair(local_key_type(2, it->first.KeyID_to_String()), DTA::VVector<double>::make(*(it->second))));
				}
		}
		{
			ResultHandler< std::vector< std::vector<double> > >::objectMap::map_type matrixResults = m_matrixResults.get(handle);
			ResultHandler< std::vector< std::vector<double> > >::objectMap::map_type::const_iterator it = matrixResults.begin(), ed = matrixResults.end();
			for ( ; it != ed; ++it) 
				if (it->first.select(resultname)) 
					variantContainer.push_back(std::make_pair(local_key_type(3, it->first.KeyID_to_String()), DTA::VMatrix<double>::make(*(it->second))));
		}
		{
			ResultHandler<std::string>::objectMap::map_type stringResults = m_stringResults.get(handle);
			ResultHandler<std::string>::objectMap::map_type::const_iterator it = stringResults.begin(), ed = stringResults.end();
			for ( ; it != ed; ++it) 
				if (it->first.select(resultname))
					variantContainer.push_back(std::make_pair(local_key_type(1, it->first.KeyID_to_String()), DTA::VValue<std::string>::make(*(it->second))));
		}
		{
			ResultHandler< std::vector<std::string> >::objectMap::map_type stringVectorResults = m_stringVectorResults.get(handle);
			ResultHandler< std::vector<std::string> >::objectMap::map_type::const_iterator it = stringVectorResults.begin(), ed = stringVectorResults.end();
			for ( ; it != ed; ++it) 
				if (it->first.select(resultname)) 
					variantContainer.push_back(std::make_pair(local_key_type(2, it->first.KeyID_to_String()), DTA::VVector<std::string>::make(*(it->second))));
		}
		{
			ResultHandler< std::vector< std::vector<std::string> > >::objectMap::map_type stringMatrixResults = m_stringMatrixResults.get(handle);
			ResultHandler< std::vector< std::vector<std::string> > >::objectMap::map_type::const_iterator it = stringMatrixResults.begin(), ed = stringMatrixResults.end();
			for ( ; it != ed; ++it) 
				if (it->first.select(resultname)) 
					variantContainer.push_back(std::make_pair(local_key_type(3, it->first.KeyID_to_String()), DTA::VMatrix<std::string>::make(*(it->second))));
		}

		resultVariant = DTA::VClass::newVariant(static_cast<unsigned int>(variantContainer.size()), 2);
		auto it = variantContainer.begin(), ed = variantContainer.end();
		for (unsigned int i=0; it != ed; ++it, ++i){
			DTA::Variant tvar = DTA::VVector<std::string>::make(it->first.second);
			DTA::VClass::setElement(resultVariant, tvar, i, 0);
			DTA::VClass::setElement(resultVariant, it->second, i, 1);
		}



	}	


}