#include "signal_gen.hpp"

#include <cmath>


std::vector<uint8_t> generate_bits(size_t bit_count, std::mt19937 &rng) {
    std::vector<uint8_t> bits(bit_count);
    std::uniform_int_distribution<int> bit_dist(0, 1); 
    for (size_t i = 0; i < bit_count; i++) {
        bits[i] = (uint8_t)bit_dist(rng);
    }
    return bits;
}

std::vector<ComplexSample> modulate(const std::vector<uint8_t> &bits,
                                   Modulation modulation) {
    std::vector<ComplexSample> symbols;

    if (modulation == Modulation::BPSK) {
        for (size_t i = 0; i < bits.size(); i++) {
            if (bits[i] == 0) {
                symbols.push_back(ComplexSample(1.0f, 0.0f));
            } else {
                symbols.push_back(ComplexSample(-1.0f, 0.0f));
            }
        }
        return symbols;
    }

  
    if (bits.size() % 2 != 0) {
        return {};
    }

    float k = 1.0f / std::sqrt(2.0f);
    for (size_t i = 0; i < bits.size(); i += 2) {
        float re = (bits[i] == 0) ? k : -k;
        float im = (bits[i + 1] == 0) ? k : -k;
        symbols.push_back(ComplexSample(re, im));
    }
    return symbols;
}

std::vector<ComplexSample> upsample(const std::vector<ComplexSample> &symbols,
                                   size_t samples_per_symbol) {
    if (samples_per_symbol == 0) {
        return {};
    }


    std::vector<ComplexSample> samples(symbols.size() * samples_per_symbol, ComplexSample(0.0f, 0.0f));
    for (size_t i = 0; i < symbols.size(); i++) {
        samples[i * samples_per_symbol] = symbols[i];
    }
    return samples;
}

std::vector<ComplexSample> convolve(const std::vector<ComplexSample> &samples,
                                    const std::vector<float> &pulse) {
    if (samples.empty() || pulse.empty()) {
        return {};
    }

    std::vector<ComplexSample> result(samples.size() + pulse.size() - 1);
    for (size_t i = 0; i < samples.size(); i++) {
        for (size_t j = 0; j < pulse.size(); j++) {
            result[i + j] += samples[i] * pulse[j];
        }
    }
    return result;
}

std::vector<ComplexSample> generate_tx_samples(Modulation modulation,
                                               std::mt19937 &rng) {
    const auto bits = generate_bits(8192, rng);
    const auto symbols = modulate(bits, modulation);
    const auto samples = upsample(symbols, TX_SAMPLES_PER_SYMBOL);
    const std::vector<float> pulse(TX_SAMPLES_PER_SYMBOL, 1.0f);
    auto iq_samples = convolve(samples, pulse);
    iq_samples.resize(samples.size());
    return iq_samples;
}

void fill_tx_buffer(int16_t *tx_buffer, size_t tx_mtu,
                    size_t global_sample_index, bool is_burst,
                    const std::vector<ComplexSample> &iq_samples) {
    if (!is_burst || iq_samples.empty()) {
        for (size_t n = 0; n < 2 * tx_mtu; n++) {
            tx_buffer[n] = 0;
        }
        return;
    }

    size_t pos = global_sample_index % iq_samples.size();
    for (size_t n = 0; n < tx_mtu; n++) {
        float i_val = iq_samples[pos].real() * AMPLITUDE;
        float q_val = iq_samples[pos].imag() * AMPLITUDE;

        tx_buffer[2 * n] = (int16_t)std::lround(i_val);
        tx_buffer[2 * n + 1] = (int16_t)std::lround(q_val);

        pos++;
        if (pos >= iq_samples.size()) {
            pos = 0;
        }
    }
}
