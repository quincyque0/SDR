#pragma once

#include "config.hpp"
#include <complex>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

using ComplexSample = std::complex<float>;

std::vector<uint8_t> generate_bits(size_t bit_count, std::mt19937 &rng);
std::vector<ComplexSample> modulate(const std::vector<uint8_t> &bits,
                                   Modulation modulation);
std::vector<ComplexSample> upsample(const std::vector<ComplexSample> &symbols,
                                   size_t samples_per_symbol);

void fill_tx_buffer(int16_t *tx_buffer, size_t tx_mtu,
                    size_t global_sample_index, bool is_burst,
                    const std::vector<ComplexSample> &waveform);
