/**
 * @file binary_file_validator_test.cxx
 *
 * This is part of the DUNE DAQ Application Framework, copyright 2020.
 * Licensing/copyright details are in the COPYING file that you should have
 * received with this code.
 */

#define BOOST_TEST_MODULE binary_file_validator_test // NOLINT(build/define_used)

#include "tpglibs/testapp/common/BinaryFileValidator.hpp"

#include <array>
#include <boost/test/unit_test.hpp>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

using tpglibs::testapp::BinaryFileHeader;
using tpglibs::testapp::BinaryFileValidator;

namespace {

std::string
make_header_buffer(uint32_t magic = BinaryFileValidator::s_magic_number, // NOLINT(build/unsigned)
                   uint32_t version = BinaryFileValidator::s_version,    // NOLINT(build/unsigned)
                   uint32_t reserved = 0x00000000)                       // NOLINT(build/unsigned)
{
  BinaryFileHeader header{ magic, version, reserved };
  std::string buffer(BinaryFileValidator::s_header_size, '\0');
  std::memcpy(buffer.data(), &header, sizeof(BinaryFileHeader));
  return buffer;
}

} // namespace ""

BOOST_AUTO_TEST_SUITE(BinaryFileValidatorTest)

BOOST_AUTO_TEST_CASE(TestValidateStreamSuccess)
{
  auto buffer = make_header_buffer();
  std::istringstream stream(buffer);
  BinaryFileHeader header{};
  std::string error;
  bool ok = BinaryFileValidator::validate_stream(stream, header, error);

  BOOST_CHECK(ok);
  BOOST_CHECK(error.empty());
  BOOST_CHECK_EQUAL(header.magic_number, BinaryFileValidator::s_magic_number);
  BOOST_CHECK_EQUAL(header.version, BinaryFileValidator::s_version);
}

BOOST_AUTO_TEST_CASE(TestValidateStreamInvalidMagic)
{
  auto buffer = make_header_buffer(0xDDDDAAAA);
  std::istringstream stream(buffer);
  BinaryFileHeader header{};
  std::string error;
  bool ok = BinaryFileValidator::validate_stream(stream, header, error);

  BOOST_CHECK(!ok);
  BOOST_CHECK(!error.empty());
  BOOST_CHECK(error.find("magic") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(TestValidateStreamInvalidVersion)
{
  auto buffer = make_header_buffer(BinaryFileValidator::s_magic_number, 0x99999999);
  std::istringstream stream(buffer);
  BinaryFileHeader header{};
  std::string error;
  bool ok = BinaryFileValidator::validate_stream(stream, header, error);

  BOOST_CHECK(!ok);
  BOOST_CHECK(!error.empty());
  BOOST_CHECK(error.find("version") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(TestValidateStreamShortHeader)
{
  std::string buffer(BinaryFileValidator::s_header_size - 4, '\0');
  std::istringstream stream(buffer);
  BinaryFileHeader header{};
  std::string error;
  bool ok = BinaryFileValidator::validate_stream(stream, header, error);

  BOOST_CHECK(!ok);
  BOOST_CHECK(!error.empty());
  BOOST_CHECK(error.find("header") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(TestValidateBufferSuccess)
{
  const std::array<uint8_t, BinaryFileValidator::s_header_size> buffer{ // NOLINT(build/unsigned)
                                                                        0x54, 0x47, 0x50, 0x54, 0x04, 0x00,
                                                                        0x01, 0x00, 0,    0,    0,    0
  };
  BinaryFileHeader header{};
  std::string error;
  bool ok = BinaryFileValidator::validate_buffer(buffer.data(), buffer.size(), header, error);

  BOOST_CHECK(ok);
  BOOST_CHECK(error.empty());
  BOOST_CHECK_EQUAL(header.magic_number, BinaryFileValidator::s_magic_number);
  BOOST_CHECK_EQUAL(header.version, BinaryFileValidator::s_version);
}

BOOST_AUTO_TEST_CASE(TestValidateBufferInsufficientBytes)
{
  std::vector<uint8_t> buffer(BinaryFileValidator::s_header_size - 1, 0); // NOLINT(build/unsigned)
  BinaryFileHeader header{};
  std::string error;
  bool ok = BinaryFileValidator::validate_buffer(buffer.data(), buffer.size(), header, error);

  BOOST_CHECK(!ok);
  BOOST_CHECK(!error.empty());
  BOOST_CHECK(error.find("Insufficient") != std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()
