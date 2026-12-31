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
 * File:    HMI.cpp
 * Author:  raymond@burkholder.net
 * Project: apparition
 * Created: December 30, 2026 17:31:52
 */

#include "HMI.hpp"

namespace asio = boost::asio; // from <boost/asio/context.hpp>

HMI::HMI( asio::io_context& ioc )
: m_ioc( ioc )
{}

HMI::~HMI() {}
