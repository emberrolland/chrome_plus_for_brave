#ifndef CHROME_PLUS_SRC_LOCALEPAK_H_
#define CHROME_PLUS_SRC_LOCALEPAK_H_

#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

// Returns `pak`, with the browser-specific HTML in front of the
// license text of the about page, or nothing when it has no such text.
// Format:
// https://chromium.googlesource.com/chromium/src/+/main/ui/base/resource/data_pack.cc
std::vector<uint8_t> AddToLicenseText(std::span<const uint8_t> pak,
                                      std::string_view chrome_html,
                                      std::string_view brave_html = {});

#endif  // CHROME_PLUS_SRC_LOCALEPAK_H_
