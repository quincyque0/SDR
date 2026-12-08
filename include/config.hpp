#pragma once

#include <cstddef>
#include <string>

constexpr int AMPLITUDE = 2000;
constexpr double SAMPLE_RATE_HZ = 1e6;
constexpr double TX_FREQUENCY_HZ = 800e6;
constexpr int BURST_LENGTH_BUFFERS = 10;
constexpr int GAP_LENGTH_BUFFERS = 10;
constexpr int TOTAL_CYCLE_BUFFERS = BURST_LENGTH_BUFFERS + GAP_LENGTH_BUFFERS;
constexpr size_t WARMUP_BUFFERS = 16;
constexpr size_t ITERATION_COUNT = 500;
constexpr int TIMEOUT_US = 400000;
constexpr long long TX_TIME_OFFSET_NS = 4000000LL;

enum class Modulation { BPSK, QPSK };

struct AppConfig {
  int mode = 0;
  std::string uri;
  double tx_freq = 0.0;
  double rx_freq = 0.0;
  double rate = 0.0;
  double tx_gain = 0.0;
  double rx_gain = 0.0;
  Modulation modulation = Modulation::QPSK;
};

void init_config(AppConfig &config, int mode);
