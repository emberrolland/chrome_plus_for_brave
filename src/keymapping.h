#ifndef CHROME_PLUS_SRC_KEYMAPPING_H_
#define CHROME_PLUS_SRC_KEYMAPPING_H_

#include <windows.h>

void KeyMapping();
[[nodiscard]] bool IsShortcutMapped(UINT key, UINT modifiers);

#endif  // CHROME_PLUS_SRC_KEYMAPPING_H_
