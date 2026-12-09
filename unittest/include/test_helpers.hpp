/**
 * @file test_helpers.hpp
 *
 * @brief Common test helper functions for tpglibs unit tests
 *
 * @copyright This is part of the DUNE DAQ Software Suite, copyright 2020.
 * Licensing/copyright details are in the COPYING file that you should have
 * received with this code.
 */

#ifndef TPGLIBS_UNITTEST_TEST_HELPERS_HPP_
#define TPGLIBS_UNITTEST_TEST_HELPERS_HPP_

#include "trgdataformats/TriggerPrimitive.hpp"
#include <fstream>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>
#include <cstdint>

namespace tpglibs {
namespace unittest {

template<class T>
void write_values(std::ostream& stream, std::span<const T> values) {
  static_assert(std::is_trivially_copyable_v<T>);
  stream.write(reinterpret_cast<const char*>(values.data()), static_cast<std::streamsize>(values.size_bytes())); // NOLINT(runtime/castint,cppcoreguidelines-pro-type-reinterpret-cast)
}

template<class T>
void write_value(std::ostream& stream, const T& value) {
  write_values(stream, std::span{ &value, 1 });
}

/**
 * @brief Write binary file header (magic, version, reserved)
 * @param file Output file stream
 */
inline void write_file_header(std::ofstream& file) {
  uint32_t magic = 0x54504754;  // "TPGT"  // NOLINT(build/unsigned)
  uint32_t version = 0x010004;  // 1.0.4  // NOLINT(build/unsigned)
  uint32_t reserved = 0x00000000;  // NOLINT(build/unsigned)
  write_value(file, magic);
  write_value(file, version);
  write_value(file, reserved);
}

/**
 * @brief Write frame (8-byte header + data) with uint8_t data
 * @param file Output file stream
 * @param timestamp Frame timestamp (8 bytes)
 * @param data Frame data as vector of uint8_t
 */
inline void write_frame(std::ofstream& file, 
                        uint64_t timestamp,  // NOLINT(build/unsigned)
                        const std::vector<uint8_t>& data) {  // NOLINT(build/unsigned)
  write_value(file, timestamp);
  write_values(file, std::span{ data });
}

/**
 * @brief Write frame (8-byte header + data) with int16_t data
 * @param file Output file stream
 * @param timestamp Frame timestamp (8 bytes)
 * @param data Frame data as vector of int16_t
 */
inline void write_frame(std::ofstream& file, 
                        uint64_t timestamp,  // NOLINT(build/unsigned)
                        const std::vector<int16_t>& data) {
  write_value(file, timestamp);
  write_values(file, std::span{ data });
}

/**
 * @brief Write TP record (frame_index, num_tps, TPs)
 * @param file Output file stream
 * @param frame_index Frame index this TP set belongs to
 * @param tps Vector of TriggerPrimitive objects
 */
inline void write_tp_record(std::ofstream& file, 
                            uint32_t frame_index,  // NOLINT(build/unsigned)
                            const std::vector<dunedaq::trgdataformats::TriggerPrimitive>& tps) {
  if (!std::in_range<uint32_t>(tps.size())) {  // NOLINT(build/unsigned)
    throw std::length_error("TP count exceeds the validation record field");
  }
  const auto num_tps = static_cast<uint32_t>(tps.size());  // NOLINT(build/unsigned)
  write_value(file, frame_index);
  write_value(file, num_tps);
  
  if (!tps.empty()) {
    write_values(file, std::span{ tps });
  }
}

/**
 * @brief Create a simple TriggerPrimitive for testing
 * @param time_start Timestamp when TP starts
 * @param channel Channel number
 * @param adc_peak Peak ADC value
 * @param samples_over_threshold Number of samples over threshold
 * @return TriggerPrimitive with specified values
 */
inline dunedaq::trgdataformats::TriggerPrimitive create_test_tp(int64_t time_start,
                                                                 uint32_t channel,  // NOLINT(build/unsigned)
                                                                 int16_t adc_peak,
                                                                 uint16_t samples_over_threshold) {  // NOLINT(build/unsigned)
  dunedaq::trgdataformats::TriggerPrimitive tp;
  tp.time_start = time_start;
  tp.channel = channel;
  tp.adc_peak = adc_peak;
  tp.samples_over_threshold = samples_over_threshold;
  // Initialize other fields to default values
  tp.adc_integral = 0;
  tp.samples_to_peak = 0;
  return tp;
}

} // namespace unittest
} // namespace tpglibs

#endif // TPGLIBS_UNITTEST_TEST_HELPERS_HPP_

