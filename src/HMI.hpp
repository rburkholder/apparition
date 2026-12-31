/************************************************************************
 * Copyright(c) 2026, One Unified. All rights reserved.                 *
 * email: info@oneunified.net                                           *
 *                                                                      *
 * This file is provided as is WITHOUT ANY WARRANTY                     *
 *  without even the implied warranty of                                *
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                *
 *                                                                      *
 * This software may not be used nor distributed without proper license *
 * agreement.                                                           *
 *                                                                      *
 * See the file LICENSE.txt for redistribution information.             *
 ************************************************************************/

/*
 * File:    HMI.hpp
 * Author:  raymond@burkholder.net
 * Project: apparition
 * Created: December 30, 2026 17:31:52
 */

// HMI: Human Machine Interface
//   building dashboards and interfaces to the event / monitoring / management engine
//   lua renders web pages based upon device/sensor information
//   todo: provides control interface as well

#pragma once

#include <boost/asio/io_context.hpp>

#include <boost/serialization/version.hpp>
#include <boost/serialization/split_member.hpp>

namespace asio = boost::asio; // from <boost/asio/context.hpp>

class HMI {
  friend class boost::serialization::access;
public:
  HMI( asio::io_context& );
  ~HMI();
protected:
private:

  asio::io_context& m_ioc;

  template<typename Archive>
  void save( Archive& ar, const unsigned int version ) const {
    //ar & m_iam.sTokenType;
  }

  template<typename Archive>
  void load( Archive& ar, const unsigned int version ) {
    //ar & m_iam.sTokenType;
  }

  BOOST_SERIALIZATION_SPLIT_MEMBER()
};

BOOST_CLASS_VERSION(HMI, 1)