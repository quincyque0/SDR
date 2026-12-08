#include "config.hpp"
#include "sdr_device.hpp"
#include "sdr_stream.hpp"

#include <cstdio>
#include <cstdlib>
#include <string_view>

int main(int argc, char **argv) {
  if (argc < 2) {
    std::fprintf(stderr, "Usage: %s <0=TX|1=RX> [bpsk|qpsk]\n", argv[0]);
    return EXIT_FAILURE;
  }

  AppConfig config;
  init_config(config, std::atoi(argv[1]));
  if (argc >= 3) {
    const std::string_view modulation = argv[2];
    if (modulation == "bpsk" || modulation == "BPSK") {
      config.modulation = Modulation::BPSK;
    } else if (modulation != "qpsk" && modulation != "QPSK") {
      std::fprintf(stderr, "Unknown modulation: %s. Use bpsk or qpsk.\n", argv[2]);
      return EXIT_FAILURE;
    }
  }

  SoapySDRDevice *sdr = create_device(config.uri);
  if (!sdr) {
    std::printf("SoapySDRDevice_make fail: %s\n", SoapySDRDevice_lastError());
    return EXIT_FAILURE;
  }

  configure_rf(sdr, config);

  int status = run_sdr_streams(sdr, config);

  destroy_device(sdr);

  if (status == EXIT_SUCCESS) {
    std::printf("test complete!\n");
  }

  return status;
}
