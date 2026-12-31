/************************************************************************
 * Copyright(c) 2023, One Unified. All rights reserved.                 *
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
 * File:    main.cpp
 * Author:  raymond@burkholder.net
 * Project: Apparition
 * Created: 2023/06/18 20:13:01
 */

#include <bits/local_lim.h>

#include <cassert>
#include <fstream>
#include <iostream>

#include <boost/log/trivial.hpp>

#include <boost/archive/text_oarchive.hpp>
#include <boost/archive/text_iarchive.hpp>

#include <boost/asio/ssl.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/signal_set.hpp>
#include <boost/asio/execution/context.hpp>
#include <boost/asio/executor_work_guard.hpp>

#include <ou/anomalon/listen.hpp>
#include <ou/anomalon/task_group.hpp>
//#include <ou/anomalon/handle_methods_lua.hpp>
#include <ou/anomalon/handle_signals.hpp>

#include "HMI.hpp"
#include "Config.hpp"
#include "AppApparition.hpp"

namespace asio = boost::asio; // from <boost/asio/context.hpp>
namespace ssl  = asio::ssl;   // from <boost/asio/ssl.hpp>

int main( int argc, char* argv[] ) {

  static const std::string c_AppName( "apparition" );
  static const std::string c_sConfigFileName( c_AppName + ".cfg" );
  static const std::string c_sStateFileName( c_AppName + ".state" );

  std::cout << "(C)2023-2027 One Unified Net Limited" << std::endl;

  config::Values settings;

  if ( Load( c_sConfigFileName, settings, argc, argv ) ) {
  }
  else {
    return EXIT_SUCCESS;
  }

  AppApparition app( settings );

  // The SSL context is required, and holds certificates
  // 1. Initialize with the generic 'tls' method (enables all TLS versions supported by OpenSSL)
  ssl::context ssl_ctx{ ssl::context::tls };

  // 2. Clear options to make sure no defaults are conflicting
  ssl_ctx.clear_options( 0 );

  // 3. Explicitly disable older protocols, leaving only TLSv1.2 and TLSv1.3 active
  ssl_ctx.set_options(
      ssl::context::default_workarounds
    | ssl::context::no_sslv2
    | ssl::context::no_sslv3
    | ssl::context::no_tlsv1
    | ssl::context::no_tlsv1_1
  );

  asio::io_context m_ioc;
  std::unique_ptr<asio::executor_work_guard<asio::io_context::executor_type> > pWork
    = std::make_unique<asio::executor_work_guard<asio::io_context::executor_type>>( asio::make_work_guard( m_ioc) );

  HMI hmi( m_ioc );

  try {
    BOOST_LOG_TRIVIAL(info) << "loading config ...";
    std::ifstream ifs( c_sStateFileName );
    boost::archive::text_iarchive ia(ifs);
    ia & hmi;
    BOOST_LOG_TRIVIAL(info) << "loading done";
  }
  catch( const std::runtime_error& e ) {
    BOOST_LOG_TRIVIAL(error) << "load exception " << e.what();
  }
  catch(...) {
    BOOST_LOG_TRIVIAL(error) << "load exception (generic)";
  }


  // https://www.boost.org/doc/libs/1_79_0/doc/html/boost_asio/reference/signal_set.html
  asio::signal_set signals( m_ioc );
  signals.add( SIGINT ); // SIGINT is called '^C'
  signals.add( SIGTERM );
  signals.add( SIGQUIT );
  signals.add( SIGABRT );
  signals.add( SIGHUP ); // use this as a config change?
  //signals.add( SIGKILL ); // not allowed here
  //signals.add( SIGINFO ); // control T - doesn't exist on linux

  using fSignals_t = std::function<void(const boost::system::error_code&, int)>;
  fSignals_t fSignals =
    [&pWork,&signals,&fSignals](const boost::system::error_code& error_code, int signal_number){
      std::cout
        << "signal"
        << "(" << error_code.category().name()
        << "," << error_code.value()
        << "," << signal_number
        << "): "
        << error_code.message()
        << std::endl;

      bool bContinue( true );

      switch ( signal_number ) {
        case SIGHUP:
          std::cout << "sig hup noop" << std::endl;
          break;
        case SIGTERM:
          std::cout << "sig term" << std::endl;
          bContinue = false;
          break;
        case SIGQUIT:
          std::cout << "sig quit" << std::endl;
          bContinue = false;
          break;
        case SIGABRT:
          std::cout << "sig abort" << std::endl;
          bContinue = false;
          break;
        case SIGINT:
          std::cout << "sig int" << std::endl;
          bContinue = false;
          break;
        default:
          break;
      }

      if ( bContinue ) {
        signals.async_wait( fSignals );
      }
      else {
        pWork->reset();
        bContinue = false;
      }
    };

  signals.async_wait( fSignals );

  // Start Web Server
  task_group task_group{ m_ioc.get_executor() };

  auto const anomalon_address  = asio::ip::make_address( settings.sAnomalonAddress );
  auto const anomalon_endpoint = asio::ip::tcp::endpoint{ anomalon_address, settings.nAnomalonPort };

  // Create and launch a listening coroutine
  asio::co_spawn(
    asio::make_strand( m_ioc ),  // the strand can be removed to allow access to all threads
    listen( task_group, ssl_ctx, anomalon_endpoint, settings.sDirWeb ),
    task_group.adapt(
      []( std::exception_ptr e ) {
        if( e ) {
          try {
            std::rethrow_exception(e);
          }
          catch ( std::exception& e ) {
            BOOST_LOG_TRIVIAL(error) << "Error in listener: " << e.what();
          }
        }
      })
    );

  // Create and launch a signal handler coroutine
  asio::co_spawn(
    asio::make_strand( m_ioc ),
    handle_signals( task_group ),
    asio::detached
  );

  std::cout << "ctrl-c to end" << std::endl;

  m_ioc.run();

  BOOST_LOG_TRIVIAL(info) << "saving Config ...";
  std::ofstream ofs( c_sStateFileName );
  boost::archive::text_oarchive oa(ofs);
  oa & hmi;
  BOOST_LOG_TRIVIAL(info) << "saving done";

  return EXIT_SUCCESS;

}