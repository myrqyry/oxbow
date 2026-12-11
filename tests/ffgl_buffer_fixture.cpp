// Minimal metadata-only FFGL guest. No GL context or network is required.
#include <ffgl/FFGL.h>

namespace {
FFMixed number(FFUInt32 value) {
  FFMixed result{};
  result.UIntValue = value;
  return result;
}
FFMixed pointer(void* value) {
  FFMixed result{};
  result.PointerValue = value;
  return result;
}
struct Buffer {
  FFUInt32 type;
  FFUInt32 usage;
  FFUInt32 count;
};
constexpr Buffer buffers[] = {
    {FF_TYPE_BUFFER, FF_USAGE_FFT, 512},
    {FF_TYPE_BUFFER, FF_USAGE_STANDARD, 16},
    {FF_TYPE_BUFFER, FF_FAIL, 512},
    {FF_TYPE_BUFFER, FF_USAGE_FFT, 4097},
    {FF_TYPE_BUFFER, FF_USAGE_FFT, 0},
    {FF_TYPE_BUFFER, FF_USAGE_FFT, FF_FAIL},
    {FF_TYPE_BUFFER, FF_USAGE_FFT, 4096},
    {FF_TYPE_STANDARD, FF_USAGE_FFT, 1},
    {FF_TYPE_BUFFER, 12345, 128},
    {FF_TYPE_BUFFER, FF_USAGE_FFT, 1},
};
PluginInfoStruct info{2, 3, {'T', 'E', 'S', 'T'}, "Buffer fixture", FF_EFFECT};
char name[] = "Parameter";
}

#if defined(FFGL_WINDOWS)
#define FIXTURE_CALL __stdcall
#else
#define FIXTURE_CALL
#endif

extern "C" void FIXTURE_CALL SetLogCallback(PFNLog) {}
extern "C" FFMixed FIXTURE_CALL plugMain(FFUInt32 code, FFMixed input,
                                        FFInstanceID instance) {
  const auto index = input.UIntValue;
  constexpr auto count = sizeof(buffers) / sizeof(buffers[0]);
  switch (code) {
    case FF_INITIALISE_V2:
    case FF_DEINITIALISE:
    case FF_DEINSTANTIATE_GL:
      return number(FF_SUCCESS);
    case FF_GET_INFO: return pointer(&info);
    case FF_GET_EXTENDED_INFO: return pointer(nullptr);
    case FF_GET_PLUGIN_CAPS: return number(0);
    case FF_GET_NUM_PARAMETERS: return number(count);
    case FF_GET_PARAMETER_NAME: return pointer(name);
    case FF_GET_PARAMETER_DEFAULT: return number(0);
    case FF_GET_PARAMETER_TYPE:
      return number(index < count ? buffers[index].type : FF_FAIL);
    case FF_GET_PARAMETER_USAGE:
      return number(index < count ? buffers[index].usage : FF_FAIL);
    case FF_GET_NUM_PARAMETER_ELEMENTS:
      return number(index < count ? buffers[index].count : FF_FAIL);
    case FF_INSTANTIATE_GL: return pointer(&info);
    case FF_SET_PARAMETER_ELEMENT_VALUE: {
      const auto* set = static_cast<const SetParameterElementValueStruct*>(input.PointerValue);
      // 0.5f as IEEE-754 bits, and a distinctive index and element.
      return number(instance == &info && set && set->ParameterNumber == 0 &&
                    set->ElementNumber == 17 && set->NewParameterValue.UIntValue == 0x3f000000u
                    ? FF_SUCCESS : FF_FAIL);
    }
    default: return number(FF_FAIL);
  }
}
