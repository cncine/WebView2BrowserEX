#pragma once
 
class ClipboardHelper {
public:
    static bool CopyText(const std::wstring& text) {
        if (!OpenClipboard(nullptr)) return false;
        
        EmptyClipboard();
        bool success = false;
        
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(wchar_t));
        if (hMem) {
            wchar_t* pMem = static_cast<wchar_t*>(GlobalLock(hMem));
            if (pMem) {
                wcscpy_s(pMem, text.size() + 1, text.c_str());
                GlobalUnlock(hMem);
                SetClipboardData(CF_UNICODETEXT, hMem);
                success = true;
            } else {
                GlobalFree(hMem);
            }
        }
        
        CloseClipboard();
        return success;
    }
    
    static std::wstring PasteText() {
        if (!IsClipboardFormatAvailable(CF_UNICODETEXT) || !OpenClipboard(nullptr)) {
            return L"";
        }
        
        std::wstring result;
        HANDLE hData = GetClipboardData(CF_UNICODETEXT);
        
        if (hData) {
            wchar_t* pText = static_cast<wchar_t*>(GlobalLock(hData));
            if (pText) {
                result = pText;
                GlobalUnlock(hData);
            }
        }
        
        CloseClipboard();
        return result;
    }
    
    static void Clear() {
        if (OpenClipboard(nullptr)) {
            EmptyClipboard();
            CloseClipboard();
        }
    }
};