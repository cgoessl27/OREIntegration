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


#ifndef _RESULTDATA_
#define _RESULTDATA_

#include <map>
#include <vector>
#include <string>
#include <sstream>
#include <memory>

#include "src/Data/KeyID.h"
#include "src/Traits/Traits.h"


namespace DTA {

	class Variant;

	class ResultData
	{

	private:

		typedef KeyID<std::string> key_type;

		template<class T> class ResultHandler
		{
		private:

			struct objectMap { 
				typedef QuantLib::ext::shared_ptr<T> value_type;
				typedef std::map<key_type, QuantLib::ext::shared_ptr<T> > map_type;
				map_type map; 
			};

			std::map<std::string, objectMap> m_resultobjects;
			void put(const std::string& handle, const key_type& resultname, const T& resultobject);
			void put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<T>& resultobject);
			typename objectMap::map_type get(const std::string& handle) const;
			QuantLib::ext::shared_ptr<T> get(const std::string& handle, const key_type& resultname) const;
			friend class ResultData;
		};

		static std::map<std::string, std::map<key_type, unsigned int> > m_resultindices;
		static std::map<std::string, std::map<key_type, DTA::TRAITS::DataType> > m_resulttypes;

		static ResultHandler<double> m_doubleResults;
		static ResultHandler< std::vector<double> > m_vectorResults;
		static ResultHandler< std::vector< std::vector<double> > > m_matrixResults;
		static ResultHandler<std::string> m_stringResults;
		static ResultHandler< std::vector<std::string> > m_stringVectorResults;
		static ResultHandler< std::vector< std::vector<std::string> > > m_stringMatrixResults;

		static std::string update(const std::string& handle, const key_type& resultname, const DTA::TRAITS::DataType dtype);

	public:
		ResultData(){};
		ResultData(const ResultData&){};

		static int clear(const std::string& handle = std::string());
		static DTA::TRAITS::DataType getType(const std::string& handle, const key_type& resultname);

		static std::string put(const std::string& handle, const key_type& resultname, const double result);
		static double getDouble(const std::string& handle, const key_type& resultname);
		
		static std::string put(const std::string& handle, const key_type& resultname, const std::vector<double>& result);
		static std::string put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::vector<double> >& result);
		static QuantLib::ext::shared_ptr<std::vector<double> > getVector(const std::string& handle, const key_type& resultname);
		
		static std::string put(const std::string& handle, const key_type& resultname, const std::vector< std::vector<double> >& result);
		static std::string put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::vector< std::vector<double> > >& result);
		static QuantLib::ext::shared_ptr<std::vector< std::vector<double> > > getMatrix(const std::string& handle, const key_type& resultname);
		
		static std::string put(const std::string& handle, const key_type& resultname, const std::string& result);
		static std::string put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::string>& result);
		static QuantLib::ext::shared_ptr<std::string> getString(const std::string& handle, const key_type& resultname);
		
		static std::string put(const std::string& handle, const key_type& resultname, const std::vector<std::string>& result);
		static std::string put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::vector<std::string> >& result);
		static QuantLib::ext::shared_ptr<std::vector<std::string> > getStringVector(const std::string& handle, const key_type& resultname);

		static std::string put(const std::string& handle, const key_type& resultname, const std::vector< std::vector<std::string> >& result);
		static std::string put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<std::vector< std::vector<std::string> > >& result);
		static QuantLib::ext::shared_ptr<std::vector< std::vector<std::string> > > getStringMatrix(const std::string& handle, const key_type& resultname);

		static void get(const std::string& handle, const key_type& resultname, DTA::Variant& resultVariant);

	};


	template<class T> void ResultData::ResultHandler<T>::put(const std::string& handle, const key_type& resultname, const T& resultobject)
	{
		put(handle, resultname, QuantLib::ext::shared_ptr<T>(new T(resultobject)));
	}

	template<class T> void ResultData::ResultHandler<T>::put(const std::string& handle, const key_type& resultname, const QuantLib::ext::shared_ptr<T>& resultobject)
	{
		typename std::map<std::string, objectMap>::iterator ito = m_resultobjects.find(handle);

		if (ito == m_resultobjects.end()){
			objectMap resultMap;
			resultMap.map.insert(std::pair<key_type, typename objectMap::value_type>(resultname, resultobject));
			m_resultobjects.insert(std::pair<std::string, objectMap>(handle, resultMap));
		}else{
			ito->second.map.erase(resultname);
			ito->second.map.insert(std::pair<key_type, typename objectMap::value_type>(resultname, resultobject));
		}
	}

	template<class T> typename ResultData::ResultHandler<T>::objectMap::map_type ResultData::ResultHandler<T>::get(const std::string& handle) const
	{
		typename std::map<std::string, objectMap>::const_iterator ito = m_resultobjects.find(handle);
		if (ito == m_resultobjects.end()){
			return typename objectMap::map_type();
		}else{
			return ito->second.map;
		}
	}

	template<class T> QuantLib::ext::shared_ptr<T> ResultData::ResultHandler<T>::get(const std::string& handle, const key_type& resultname) const 
	{
		typename std::map<std::string, objectMap>::const_iterator ito = m_resultobjects.find(handle);
		
		if (ito == m_resultobjects.end()){
			return QuantLib::ext::shared_ptr<T>();
		}else{

			typename objectMap::map_type::const_iterator itr = ito->second.map.find(resultname);
			
			if (itr == ito->second.map.end()){
				return typename objectMap::value_type();
			}else{
				return itr->second;
			}
		}
		return typename objectMap::value_type();
	}

}

#endif // _RESULTDATA_
