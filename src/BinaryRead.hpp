/**
 * @file BinaryRead.hpp
 *
 * This is part of the DUNE DAQ Application Framework, copyright 2020.
 * Licensing/copyright details are in the COPYING file that you should have
 * received with this code.
 */

#ifndef TPGLIBS_SRC_BINARYREAD_HPP_
#define TPGLIBS_SRC_BINARYREAD_HPP_

#include <istream>
#include <span>
#include <type_traits>

namespace tpglibs::testapp {

template<class T>
void
read_binary(std::istream& stream, std::span<T> values)
{
  static_assert(std::is_trivially_copyable_v<T>);
  stream.read(reinterpret_cast<char*>(values.data()), static_cast<std::streamsize>(values.size_bytes())); // NOLINT(runtime/castint,cppcoreguidelines-pro-type-reinterpret-cast)
}

} // namespace tpglibs::testapp

#endif  // TPGLIBS_SRC_BINARYREAD_HPP_
