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

#ifndef OBJECT_CONTAINER
#define OBJECT_CONTAINER

#include <chrono>
#include <map>
#include <memory>
#include <string>
#include <sstream>
#include <tuple>
#include <type_traits>

#include "src/Utilities/Definitions.h"

namespace DTA {

	template <class Key>
	std::string keyString(const Key& key)
	{
		std::stringstream sstr;
		sstr << key;
		return sstr.str();
	}

	template <class Key>
	std::string keyStringCounter(const Key& key, const size_t counter)
	{
		std::stringstream sstr;
		sstr << key << OI_COUNT << counter;
		return sstr.str();
	}

	std::string keyStringCounter(const std::pair<std::string, std::string>& key, const size_t counter);

	//base class for storage in container
	class AbstractDataContainerObject {
	public:
		virtual ~AbstractDataContainerObject() {};
	protected:
	private:
	};

	//class for wrapping actual library objects into container objects
	template <class T>
	class ConcreteDataContainerObject : public AbstractDataContainerObject 
	{
	public:
		ConcreteDataContainerObject(const QuantLib::ext::shared_ptr<T>& obj) : m_obj(obj) {}
		QuantLib::ext::shared_ptr<T> obj() const { return m_obj; }
	protected:
	private:
		QuantLib::ext::shared_ptr<T> m_obj;
	};

	//container class
	//ID defines a type which is in 1-1 correspondence of library base classes for which
	//objects should be stored (e.g. DTA::TRAITS::FunctionType)
	//Key defines identifiers under which objects are stored
	//combinations of (id, key) are unique
	template <class ID, class Key>
	class DataContainer {
	public:
		static size_t initialCounter;

		void clear() 
		{
			m_container.clear();
		}

		template <class Derived>
		size_t put(const Key& key,const QuantLib::ext::shared_ptr<const Derived>& obj)
		{
			static_assert(std::is_convertible<decltype(Derived::storage_id), ID>::value, "storage_id has wrong type!");
			return put(static_cast<ID>(Derived::storage_id), key, obj);
		}

		template <class Derived>
		size_t put(const ID& id, const Key& key,const QuantLib::ext::shared_ptr<const Derived>& obj)
		{
			if (!key.isValid()){
				std::stringstream sstr;
				sstr << "'" << key << "' is not a valid key!";
				throw std::runtime_error(sstr.str());
			}
			static_assert(std::is_base_of<typename Derived::storage_type, Derived>::value, "inheritance error!");
			QuantLib::ext::shared_ptr<const AbstractDataContainerObject> wrappedObject(new ConcreteDataContainerObject<const typename Derived::storage_type>(obj));
			auto it1 = m_container.find(id);
			if (it1 == m_container.end()){
				std::map<Key, counter_timepoint_ptr_tuple> iMap;
				iMap[key] = counter_timepoint_ptr_tuple(initialCounter, std::chrono::high_resolution_clock::now(), wrappedObject);
				m_container[id] = iMap;
				return initialCounter;
			}
			auto it2 = it1->second.find(key);
			if (it2 == it1->second.end()){
				it1->second.insert(std::make_pair(key, counter_timepoint_ptr_tuple(initialCounter, std::chrono::high_resolution_clock::now(), wrappedObject)));
				return initialCounter;
			}
			std::get<2>(it2->second) = wrappedObject;
			std::get<1>(it2->second) = std::chrono::high_resolution_clock::now();
			return ++(std::get<0>(it2->second));
		}

		template <class Derived>
		size_t get(const Key& key, QuantLib::ext::shared_ptr<const Derived>& obj) const
		{
			static_assert(std::is_convertible<decltype(Derived::storage_id), ID>::value, "storage_id has wrong type!");
			return get(static_cast<ID>(Derived::storage_id), key, obj);
		}

		template <class Derived>
		size_t get(const ID& id, const Key& key, QuantLib::ext::shared_ptr<const Derived>& obj) const
		{
			static_assert(std::is_base_of<typename Derived::storage_type, Derived>::value, "inheritance error!");
			auto it1 = m_container.find(id);
			if (it1 == m_container.end()){
				return 0U;
			}
			auto it2 = it1->second.find(key);
			if (it2 == it1->second.end()){
				return 0U;
			}
			auto tmp = QuantLib::ext::dynamic_pointer_cast<const ConcreteDataContainerObject<const typename Derived::storage_type>>(std::get<2>(it2->second));
			if (!tmp)
			{
				return 0U;
			}
			obj = QuantLib::ext::dynamic_pointer_cast<const Derived>(tmp->obj());

			return std::get<0>(it2->second);
		}


		template <class Derived>
		size_t getCounter(const Key& key) const
		{
			static_assert(std::is_convertible<decltype(Derived::storage_id), ID>::value, "storage_id has wrong type!");
			return getCounter(static_cast<ID>(Derived::storage_id), key);
		}

		size_t getCounter(const ID& id, const Key& key) const
		{
			auto it1 = m_container.find(id);
			if (it1 == m_container.end()){
				return 0U;
			}
			auto it2 = it1->second.find(key);
			if (it2 == it1->second.end()){
				return 0U;
			}

			return std::get<0>(it2->second);
		}

		template <class Derived>
		std::vector<Key> keys() const
		{
			static_assert(std::is_convertible<decltype(Derived::storage_id), ID>::value, "storage_id has wrong type!");
			return keys(static_cast<ID>(Derived::storage_id));
		}

		std::vector<Key> keys(const ID& id) const
		{
			std::vector<Key> k;
			auto it1 = m_container.find(id);
			if (it1 != m_container.end()){
				for(auto it2=it1->second.begin(); it2!=it1->second.end(); ++it2){
					k.push_back(it2->first);
				}
			}
			return k;
		}

		template <class Derived>
		bool erase(const Key& key)
		{
			static_assert(std::is_convertible<decltype(Derived::storage_id), ID>::value, "storage_id has wrong type!");
			return erase(static_cast<ID>(Derived::storage_id), key);
		}

		bool erase(const ID& id, const Key& key)
		{
			auto it1 = m_container.find(id);
			if (it1 == m_container.end()){
				return false;
			}
			return it1->second.erase(key) == 1U;
		}
	protected:
	private:
		typedef std::tuple<size_t, std::chrono::high_resolution_clock::time_point, QuantLib::ext::shared_ptr<const AbstractDataContainerObject>> counter_timepoint_ptr_tuple;
		std::map<ID, std::map<Key, counter_timepoint_ptr_tuple>> m_container;
	};

	template <class ID, class Key> size_t DataContainer<ID, Key>::initialCounter = 1U;

}

#endif