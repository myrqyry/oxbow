#include "ffgl/ffgl_host.h"
#include <ffgl/FFGL.h>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::string error;
  auto library = oxbow::FfglLibrary::open(argv[1], error);
  if (!library) {
    std::cerr << error << '\n';
    return 1;
  }
  const auto& params = library->info().params;
  struct Expected { uint32_t usage; uint32_t size; };
  constexpr Expected expected[] = {
      {FF_USAGE_FFT, 512}, {FF_USAGE_STANDARD, 16}, {0, 0},
      {0, 0}, {0, 0}, {0, 0}, {FF_USAGE_FFT, 4096}, {0, 0},
      {0, 0}, {FF_USAGE_FFT, 1},
  };
  if (params.size() != sizeof(expected) / sizeof(expected[0])) return 1;
  bool ok = true;
  for (size_t i = 0; i < params.size(); ++i) {
    const auto& p = params[i];
    if (p.index != i || p.bufferUsage != expected[i].usage ||
        p.bufferSize != expected[i].size || !p.elements.empty() ||
        !p.elementValues.empty()) {
      std::cerr << "parameter " << i << ": expected usage/size "
                << expected[i].usage << '/' << expected[i].size
                << ", got " << p.bufferUsage << '/' << p.bufferSize << '\n';
      ok = false;
    }
  }
  // The fixture implements instantiation without GL; test real ABI marshalling.
  auto instance = library->createInstance(16, 16, error);
  if (!instance || !instance->setParamElement(0, 17, 0.5f) ||
      instance->setParamElement(0, 18, 0.5f)) {
    std::cerr << "element write ABI/status mismatch: " << error << '\n';
    ok = false;
  }
  return ok ? 0 : 1;
}
