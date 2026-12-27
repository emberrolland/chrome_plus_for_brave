#include "localepak.h"

#include <cstddef>
#include <cstring>

namespace {

#pragma pack(push, 1)
struct PakHeader {
  uint32_t version;
  uint8_t encoding;
  uint8_t padding[3];
  uint16_t resource_count;
  uint16_t alias_count;
};

struct PakEntry {
  uint16_t resource_id;
  uint32_t file_offset;
};
#pragma pack(pop)

constexpr uint32_t kPakVersion = 5;
constexpr uint8_t kUtf8 = 1;

// Brave ships the Chromium license too, but settings/help uses the MPL
// notice with four links. The links can change order in translation.
std::string_view LicensePrefix(std::string_view text,
                               std::string_view chrome_html,
                               std::string_view brave_html) {
  if (!text.contains(R"(href="$1")") || !text.contains(R"(href="$2")")) {
    return {};
  }
  if (text.contains("MPL") && text.contains(R"(href="$3")") &&
      text.contains(R"(href="$4")")) {
    return brave_html;
  }
  return text.contains("Chromium") ? chrome_html : std::string_view{};
}

}  // namespace

std::vector<uint8_t> AddToLicenseText(std::span<const uint8_t> pak,
                                      std::string_view chrome_html,
                                      std::string_view brave_html) {
  PakHeader header;
  if (pak.size() < sizeof(header)) {
    return {};
  }
  std::memcpy(&header, pak.data(), sizeof(header));
  // The entry after the last resource marks where that resource ends.
  const size_t entry_count = size_t{header.resource_count} + 1;
  if (header.version != kPakVersion || header.encoding != kUtf8 ||
      pak.size() < sizeof(header) + entry_count * sizeof(PakEntry)) {
    return {};
  }
  std::vector<PakEntry> entries(entry_count);
  std::memcpy(entries.data(), pak.data() + sizeof(header),
              entry_count * sizeof(PakEntry));

  for (size_t i = 0; i + 1 < entry_count; ++i) {
    const size_t begin = entries[i].file_offset;
    const size_t end = entries[i + 1].file_offset;
    if (begin > end || end > pak.size()) {
      return {};
    }
    const std::string_view html = LicensePrefix(
        {reinterpret_cast<const char*>(pak.data()) + begin, end - begin},
        chrome_html, brave_html);
    if (html.empty()) {
      continue;
    }
    for (size_t later = i + 1; later < entry_count; ++later) {
      entries[later].file_offset += static_cast<uint32_t>(html.size());
    }
    std::vector<uint8_t> result;
    result.reserve(pak.size() + html.size());
    result.assign(pak.begin(), pak.begin() + begin);
    result.insert(result.end(), html.begin(), html.end());
    result.insert(result.end(), pak.begin() + begin, pak.end());
    std::memcpy(result.data() + sizeof(header), entries.data(),
                entry_count * sizeof(PakEntry));
    return result;
  }
  return {};
}
