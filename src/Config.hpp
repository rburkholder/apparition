/************************************************************************
 * Copyright(c) 2024, One Unified. All rights reserved.                 *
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
 * File:    Config.hpp
 * Author:  raymond@burkholder.net
 * Project: Apparition
 * Created: February 3, 2024 14:42:24
 */

// change this to reflect file locations only.
// keep the defaults local, and the custom one elsewhere
// multiple directories, then can search through the list, keep or delete the defaults
// will config append to vectors?
// use yaml or lua config files?
//   use yaml, easier to load

#pragma once

#include <string>
#include <cstdint>

#include <ou/mqtt/config.hpp>

namespace config {

struct Telegram {
  std::string sToken;
  uint64_t idChat;
};

struct Values {

  std::string sDirConfig;
  std::string sDirEtc;
  std::string sDirLib; // used in lua apps, eg "lib/lua/extract.lua", how to use?
  std::string sDirLog; // unused for now
  std::string sDirScript;
  std::string sDirWeb;

  bool bEmitPrometheus;

  uint16_t    nAnomalonPort;
  std::string sAnomalonAddress;

  Telegram telegram;
  ou::mqtt::Config mqtt;

};

bool Load( const std::string& sFileName, Values&, int argc, char* argv[] );

} // namespace config