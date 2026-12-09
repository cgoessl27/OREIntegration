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


#ifndef _DATA_
#define _DATA_

#include <chrono>
#include <vector>
#include <string>
#include <memory>
#include <tuple>
#include <ostream>

#include "src/Data/DataObject.h"
#include "src/Data/ObjectContainer.h"
#include "src/Traits/Traits.h"

namespace MTH { class Numerics; }

namespace DTA {
	class Specification;

	class ObjKey {

	private:
		std::string m_hdl;
		std::string m_tag;
	public:
		ObjKey(const std::string& hdl, const std::string& tag = OI_DEFAULT_TAG);

		const std::string& handle() const;
		const std::string& tag() const;
		std::vector<std::string> keyVector() const;
		bool isValid() const;

		bool operator<(const ObjKey& oKey) const;
		friend std::ostream& operator<<(std::ostream& out, const ObjKey& objKey);
	};


	class IDWrapper {

	private:
		DTA::TRAITS::FunctionType m_fType;
 
	public:
		IDWrapper(const DTA::TRAITS::FunctionType& fType) : m_fType(fType) {}
		IDWrapper(const size_t& fType) : m_fType(static_cast<DTA::TRAITS::FunctionType>(fType)) {}

		bool operator<(const IDWrapper& id2) const
		{
			return m_fType<id2.m_fType;
		}

	};

	typedef DataContainer<IDWrapper, ObjKey> DataRepository;
	DataRepository& getRepository();


	std::string stripCounter(const std::string& keyCounter);


	// ***********************************************************************************************//

	class Data	{

	public:
		typedef QuantLib::ext::shared_ptr<MTH::Numerics> numerics_type;

	private:
		static DTA::DataObject<numerics_type> m_numerics;

	public:

		static std::string putNumerics(numerics_type& numerics, const std::string& nname);
		static numerics_type getNumerics(const std::string& nname);
		static std::vector<std::string> keysNumerics();

		static std::string clear();

		template<class Derived>
		static std::string put(const QuantLib::ext::shared_ptr<const Derived>& ptr, const std::string& hdl, const std::string& tag = OI_DEFAULT_TAG)
		{
			return keyStringCounter(ObjKey(hdl, tag), getRepository().put(ObjKey(hdl, tag), ptr));
		}

		template<class Derived>
		static QuantLib::ext::shared_ptr<const Derived> get(const std::string& hdl, const std::string& tag)
		{
			QuantLib::ext::shared_ptr<const Derived> ret;
			getRepository().get(ObjKey(stripCounter(hdl), tag), ret);
			return ret;
		}

		template<class Derived>
		static QuantLib::ext::shared_ptr<const Derived> get(const std::string& hdl)
		{
			return get<Derived>(stripCounter(hdl), OI_DEFAULT_TAG);
		}


		template<class Derived>
		static std::vector<std::vector<std::string>> keys()
		{
			return getRepository().keys<Derived>();
		}

		template<class Derived>
		static size_t getCounter(const std::string& hdl, const std::string& tag = OI_DEFAULT_TAG)
		{
			return getRepository().getCounter<Derived>(ObjKey(hdl, tag));
		}

		template<class Derived>
		static bool exists(const std::string& hdl, const std::string& tag = OI_DEFAULT_TAG)
		{
			return getRepository().getCounter<Derived>(ObjKey(hdl, tag)) > 0U;
		}

		template<class Derived>
		static bool erase(const std::string& hdl, const std::string& tag = OI_DEFAULT_TAG)
		{
			return getRepository().erase<Derived>(ObjKey(hdl, tag));
		}


		static std::vector<std::vector<std::string>> keys(DTA::TRAITS::FunctionType fType);
		static size_t getCounter(DTA::TRAITS::FunctionType fType, const std::string& hdl, const std::string& tag = OI_DEFAULT_TAG);
		static bool exists(DTA::TRAITS::FunctionType fType, const std::string& hdl, const std::string& tag = OI_DEFAULT_TAG);
		static bool erase(DTA::TRAITS::FunctionType fType, const std::string& hdl, const std::string& tag = OI_DEFAULT_TAG);


		/* !!! Do not forget to add any new DataObjects to the 'clear' routine !!! */
	};

}

#endif // _DATA_