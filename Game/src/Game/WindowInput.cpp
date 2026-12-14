#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <imm.h>
#include <commctrl.h>

namespace {
LRESULT CALLBACK gameWindowProc(HWND window, UINT msg, WPARAM key, LPARAM data,
                                UINT_PTR id, DWORD_PTR) {
    // 保留按键消息给 raylib，丢弃普通空格产生的文本和长按重复事件。
    // Alt+空格使用 WM_SYSKEYDOWN，仍由 Windows 处理。
    if ((msg == WM_CHAR && key == L' ') ||
        (msg == WM_KEYDOWN && key == VK_SPACE && (data & (1L << 30))))
        return 0;
    if (msg == WM_NCDESTROY)
        RemoveWindowSubclass(window, gameWindowProc, id);
    return DefSubclassProc(window, msg, key, data);
}
} // namespace

// 游戏窗口不接收文本，避免中文输入法将移动键和空格当作组词、选词操作。
void configureGameInput(void *window) {
    if (!window)
        return;
    auto hwnd = static_cast<HWND>(window);
    ImmAssociateContext(hwnd, nullptr);
    SetWindowSubclass(hwnd, gameWindowProc, 1, 0);
}
#endif
