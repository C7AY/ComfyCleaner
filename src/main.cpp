#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <objidl.h>
#include <algorithm>
namespace Gdiplus {
    using std::min;
    using std::max;
}
#include <gdiplus.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <uxtheme.h>
#include <winhttp.h>
#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

namespace fs = std::filesystem;

constexpr int IDI_APP_ICON = 101;

enum class ThemePref {
    Auto = 0,
    Dark = 1,
    Light = 2
};

enum class LangPref {
    Auto = 0,
    Ru = 1,
    En = 2
};

struct ThemePalette {
    bool is_dark = true;
    COLORREF BgMain{};
    COLORREF BgSurface{};
    COLORREF BgElevated{};
    COLORREF BgInput{};
    COLORREF BgHover{};
    COLORREF BgRowAlt{};
    COLORREF BgGroupRow{};
    COLORREF BgRowSel{};
    COLORREF TabActiveBg{};
    COLORREF TabActiveHover{};
    COLORREF GroupRowHover{};
    COLORREF RowSeparator{};
    COLORREF GroupBorder{};
    COLORREF BorderSubtle{};
    COLORREF BorderHover{};
    COLORREF BorderFocus{};
    COLORREF TextPrimary{};
    COLORREF TextSecondary{};
    COLORREF TextMuted{};
    COLORREF Accent{};
    COLORREF AccentHover{};
    COLORREF AccentSoft{};
    COLORREF BtnDisabledBg{};
    COLORREF DangerSurface{};
    COLORREF DangerBorder{};
    COLORREF DangerHover{};
    COLORREF DangerText{};
};

static ThemePalette make_dark_palette() {
    ThemePalette p;
    p.is_dark        = true;
    p.BgMain         = RGB(17, 18, 23);    // #111217
    p.BgSurface      = RGB(24, 26, 33);    // #181a21
    p.BgElevated     = RGB(32, 35, 45);    // #20232d
    p.BgInput        = RGB(20, 22, 28);    // #14161c
    p.BgHover        = RGB(42, 46, 59);    // #2a2e3b
    p.BgRowAlt       = RGB(22, 24, 30);    // #16181e
    p.BgGroupRow     = RGB(31, 35, 50);    // #1f2332
    p.BgRowSel       = RGB(40, 46, 82);    // #282e52
    p.TabActiveBg    = RGB(36, 44, 82);    // #242c52
    p.TabActiveHover = RGB(44, 53, 98);    // #2c3562
    p.GroupRowHover  = RGB(38, 43, 62);    // #262b3e
    p.RowSeparator   = RGB(31, 34, 43);    // #1f222b
    p.GroupBorder    = RGB(52, 58, 84);    // #343a54
    p.BorderSubtle   = RGB(46, 50, 64);    // #2e3240
    p.BorderHover    = RGB(74, 84, 128);   // #4a5480
    p.BorderFocus    = RGB(91, 110, 245);  // #5b6ef5
    p.TextPrimary    = RGB(241, 243, 249); // #f1f3f9
    p.TextSecondary  = RGB(156, 163, 184); // #9ca3b8
    p.TextMuted      = RGB(107, 114, 134); // #6b7286
    p.Accent         = RGB(91, 110, 245);  // #5b6ef5
    p.AccentHover    = RGB(112, 130, 250); // #7082fa
    p.AccentSoft     = RGB(138, 152, 252); // #8a98fc
    p.BtnDisabledBg  = RGB(28, 30, 38);    // #1c1e26
    p.DangerSurface  = RGB(42, 24, 29);    // #2a181d
    p.DangerBorder   = RGB(168, 56, 66);   // #a83842
    p.DangerHover    = RGB(185, 42, 54);   // #b92a36
    p.DangerText     = RGB(252, 165, 165); // #fca5a5
    return p;
}

static ThemePalette make_light_palette() {
    ThemePalette p;
    p.is_dark        = false;
    p.BgMain         = RGB(242, 244, 248); // #f2f4f8
    p.BgSurface      = RGB(255, 255, 255); // #ffffff
    p.BgElevated     = RGB(235, 238, 246); // #ebeef6
    p.BgInput        = RGB(255, 255, 255); // #ffffff
    p.BgHover        = RGB(228, 233, 245); // #e4e9f5
    p.BgRowAlt       = RGB(248, 249, 252); // #f8f9fc
    p.BgGroupRow     = RGB(236, 240, 252); // #ecf0fc
    p.BgRowSel       = RGB(223, 229, 253); // #dfe5fd
    p.TabActiveBg    = RGB(228, 233, 253); // #e4e9fd
    p.TabActiveHover = RGB(214, 221, 252); // #d6ddfc
    p.GroupRowHover  = RGB(226, 232, 250); // #e2e8fa
    p.RowSeparator   = RGB(226, 230, 240); // #e2e6f0
    p.GroupBorder    = RGB(203, 212, 235); // #cbd4eb
    p.BorderSubtle   = RGB(212, 218, 230); // #d4dae6
    p.BorderHover    = RGB(154, 168, 212); // #9aa8d4
    p.BorderFocus    = RGB(91, 110, 245);  // #5b6ef5
    p.TextPrimary    = RGB(20, 23, 34);    // #141722
    p.TextSecondary  = RGB(75, 83, 104);   // #4b5368
    p.TextMuted      = RGB(118, 126, 148); // #767e94
    p.Accent         = RGB(91, 110, 245);  // #5b6ef5
    p.AccentHover    = RGB(74, 93, 228);   // #4a5de4
    p.AccentSoft     = RGB(66, 84, 216);   // #4254d8
    p.BtnDisabledBg  = RGB(230, 233, 240); // #e6e9f0
    p.DangerSurface  = RGB(254, 236, 236); // #feecec
    p.DangerBorder   = RGB(239, 120, 128); // #ef7880
    p.DangerHover    = RGB(220, 38, 38);   // #dc2626
    p.DangerText     = RGB(185, 28, 28);   // #b91c1c
    return p;
}

static ThemePalette g_theme = make_dark_palette();

static Gdiplus::Color gp_col(COLORREF c, BYTE alpha = 255) {
    return Gdiplus::Color(alpha, GetRValue(c), GetGValue(c), GetBValue(c));
}

enum class ActiveTab {
    Unused = 0,
    Used = 1
};

enum class SortField {
    Folder = 0,
    Model = 1,
    Info = 2,
    Details = 3,
    Size = 4
};

enum class RowKind {
    Spacer = 0,
    FolderHeader = 1,
    ModelItem = 2
};

struct SafeTensorsMeta {
    std::wstring title;
    std::wstring architecture;
    std::wstring base_model;
    std::wstring description;
    size_t tensor_count = 0;
    bool valid = false;
};

struct ModelEntry {
    fs::path full_path;
    std::wstring name_w;
    std::wstring rel_path_w;
    std::wstring sub_path_w;
    std::wstring category_w;
    std::wstring ext_w;
    std::wstring role_w;
    std::wstring arch_hint_w;
    std::wstring precision_hint_w;
    std::string filename_lower;
    std::string rel_lower;
    uintmax_t size_bytes = 0;
    bool used = false;
    bool is_cache_or_meta = false;
    bool selected_for_delete = true;
    std::vector<std::wstring> used_in_workflows;
    SafeTensorsMeta safetensors;
};

struct DisplayRow {
    RowKind kind = RowKind::ModelItem;
    size_t model_index = 0;
    std::wstring folder_name;
    size_t folder_item_count = 0;
    uintmax_t folder_total_bytes = 0;
    bool folder_collapsed = false;
    bool folder_all_selected = false;
    bool folder_some_selected = false;
};

struct HfRepoInfo {
    std::wstring id;
    std::wstring url;
    std::wstring mirror_url;
    std::wstring pipeline_tag;
    long long downloads = 0;
    long long likes = 0;
};

struct HfLookupResult {
    std::wstring query_used;
    std::vector<HfRepoInfo> repos;
    std::wstring hf_search_url;
    std::wstring mirror_search_url;
    std::wstring civit_search_url;
    bool network_ok = false;
};

enum ControlIds : int {
    IDC_EDIT_PATH        = 1001,
    IDC_BTN_BROWSE       = 1002,
    IDC_BTN_SCAN         = 1003,
    IDC_BTN_SETTINGS     = 1004,
    IDC_TAB_UNUSED       = 1005,
    IDC_TAB_USED         = 1006,
    IDC_EDIT_SEARCH      = 1007,
    IDC_BTN_GROUP        = 1008,
    IDC_BTN_HIDE_CACHE   = 1009,
    IDC_LIST_MODELS      = 1010,
    IDC_BTN_SELECT_ALL   = 1011,
    IDC_BTN_UNSELECT_ALL = 1012,
    IDC_LBL_SUMMARY      = 1013,
    IDC_BTN_DELETE_TRASH = 1014,
    IDC_BTN_DELETE_PERM  = 1015,
    IDC_BTN_OPEN_WF      = 1016,
    IDC_BTN_OPEN_MODELS  = 1017,

    // Details window controls
    IDC_DET_BTN_HF       = 2001,
    IDC_DET_BTN_MIRROR   = 2002,
    IDC_DET_BTN_CIVIT    = 2003,
    IDC_DET_BTN_REVEAL   = 2004,
    IDC_DET_BTN_CLOSE    = 2005,
    IDC_DET_TEXT_BODY    = 2006,

    // Settings window controls
    IDC_SET_THEME_BTN    = 3001,
    IDC_SET_LANG_BTN     = 3002,
    IDC_SET_DONE         = 3003
};

constexpr UINT WM_APP_HF_LOADED = WM_APP + 101;
constexpr UINT WM_APP_AUTO_SCAN = WM_APP + 102;

struct AppState {
    HWND hwnd = nullptr;
    HWND settings_hwnd = nullptr;
    HWND tooltip_hwnd = nullptr;
    HICON app_icon = nullptr;
    HWND edit_path = nullptr;
    HWND btn_open_wf = nullptr;
    HWND btn_open_models = nullptr;
    HWND btn_browse = nullptr;
    HWND btn_scan = nullptr;
    HWND btn_settings = nullptr;
    HWND tab_unused = nullptr;
    HWND tab_used = nullptr;
    HWND edit_search = nullptr;
    HWND btn_group = nullptr;
    HWND btn_hide_cache = nullptr;
    HWND list_models = nullptr;
    HWND btn_select_all = nullptr;
    HWND btn_unselect_all = nullptr;
    HWND lbl_summary = nullptr;
    HWND btn_delete_trash = nullptr;
    HWND btn_delete_perm = nullptr;

    RECT rc_path_box{};
    RECT rc_search_box{};
    RECT rc_summary_strip{};

    HFONT font_ui = nullptr;
    HFONT font_bold = nullptr;
    HFONT font_small_bold = nullptr;
    HFONT font_title = nullptr;
    HFONT font_heading = nullptr;
    HFONT font_mono = nullptr;

    HBRUSH brush_bg_main = nullptr;
    HBRUSH brush_bg_surface = nullptr;
    HBRUSH brush_bg_input = nullptr;
    HBRUSH brush_bg_elevated = nullptr;

    HWND hover_hwnd = nullptr;
    int hover_row = -1;
    int hover_col = -1;
    bool path_focused = false;
    bool search_focused = false;
    bool has_scanned = false;

    // Preferences & persistence
    ThemePref theme_pref = ThemePref::Auto;
    LangPref lang_pref = LangPref::Auto;
    bool is_ru = true;
    std::wstring saved_path_w;

    // Scan summary metrics
    size_t workflow_count = 0;
    size_t total_models_count = 0;
    size_t used_models_count = 0;
    size_t unused_models_count = 0;
    uintmax_t total_bytes = 0;
    uintmax_t used_bytes = 0;
    uintmax_t unused_bytes = 0;

    // View & filter state (cache hidden by default)
    ActiveTab active_tab = ActiveTab::Unused;
    bool group_by_folder = true;
    bool hide_cache = true;
    SortField sort_field = SortField::Size;
    bool sort_asc = false;
    std::wstring search_query_w;
    std::unordered_set<std::wstring> collapsed_folders;

    std::vector<ModelEntry> all_models;
    std::vector<DisplayRow> display_rows;
};

static AppState g_app;

static const wchar_t* tr(const wchar_t* ru, const wchar_t* en) {
    return g_app.is_ru ? ru : en;
}

// -----------------------------------------------------------------------------
// Subclass Helpers for Button Hover, List Hover & Dark ListView Header
// -----------------------------------------------------------------------------

static LRESULT CALLBACK HoverButtonSubclassProc(
    HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam,
    UINT_PTR uIdSubclass, DWORD_PTR dwRefData)
{
    HWND* hover_target = reinterpret_cast<HWND*>(dwRefData);
    switch (msg) {
    case WM_MOUSEMOVE: {
        if (hover_target && *hover_target != hwnd) {
            *hover_target = hwnd;
            TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&tme);
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        break;
    }
    case WM_MOUSELEAVE: {
        if (hover_target && *hover_target == hwnd) {
            *hover_target = nullptr;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        break;
    }
    case WM_SETCURSOR: {
        if (IsWindowEnabled(hwnd)) {
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        }
        break;
    }
    case WM_NCDESTROY: {
        RemoveWindowSubclass(hwnd, HoverButtonSubclassProc, uIdSubclass);
        break;
    }
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

static void attach_hover_subclass(HWND btn, HWND* hover_slot) {
    SetWindowSubclass(btn, HoverButtonSubclassProc, 1, reinterpret_cast<DWORD_PTR>(hover_slot));
}

static LRESULT draw_header_custom(const NMCUSTOMDRAW* nmcd);
static void update_column_widths();

static LRESULT CALLBACK DarkHeaderSubclassProc(
    HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam,
    UINT_PTR uIdSubclass, DWORD_PTR)
{
    switch (msg) {
    case WM_ERASEBKGND: {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        RECT rc{};
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, g_app.brush_bg_elevated);
        return 1;
    }
    case WM_NCDESTROY: {
        RemoveWindowSubclass(hwnd, DarkHeaderSubclassProc, uIdSubclass);
        break;
    }
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

static LRESULT CALLBACK ListHoverSubclassProc(
    HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam,
    UINT_PTR uIdSubclass, DWORD_PTR)
{
    switch (msg) {
    case WM_NOTIFY: {
        auto* hdr = reinterpret_cast<LPNMHDR>(lParam);
        if (hdr && hdr->code == NM_CUSTOMDRAW && hdr->hwndFrom == ListView_GetHeader(hwnd)) {
            return draw_header_custom(reinterpret_cast<const NMCUSTOMDRAW*>(lParam));
        }
        break;
    }
    case WM_MOUSEMOVE: {
        LVHITTESTINFO hti{};
        hti.pt.x = static_cast<short>(LOWORD(lParam));
        hti.pt.y = static_cast<short>(HIWORD(lParam));
        int hit = ListView_SubItemHitTest(hwnd, &hti);
        int sub = (hit >= 0) ? hti.iSubItem : -1;
        if (hit != g_app.hover_row || sub != g_app.hover_col) {
            int old_row = g_app.hover_row;
            g_app.hover_row = hit;
            g_app.hover_col = sub;
            if (old_row >= 0) {
                RECT rc{};
                ListView_GetItemRect(hwnd, old_row, &rc, LVIR_BOUNDS);
                InvalidateRect(hwnd, &rc, FALSE);
            }
            if (hit >= 0) {
                RECT rc{};
                ListView_GetItemRect(hwnd, hit, &rc, LVIR_BOUNDS);
                InvalidateRect(hwnd, &rc, FALSE);
            }
            TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&tme);
        }
        break;
    }
    case WM_MOUSELEAVE: {
        if (g_app.hover_row >= 0) {
            int old_row = g_app.hover_row;
            g_app.hover_row = -1;
            g_app.hover_col = -1;
            RECT rc{};
            ListView_GetItemRect(hwnd, old_row, &rc, LVIR_BOUNDS);
            InvalidateRect(hwnd, &rc, FALSE);
        }
        break;
    }
    case WM_SETCURSOR: {
        if (g_app.hover_row >= 0 && g_app.hover_row < static_cast<int>(g_app.display_rows.size())) {
            const auto& row = g_app.display_rows[static_cast<size_t>(g_app.hover_row)];
            if (row.kind == RowKind::FolderHeader ||
                (row.kind == RowKind::ModelItem && g_app.hover_col == 3)) {
                SetCursor(LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
        }
        break;
    }
    case WM_NCDESTROY: {
        RemoveWindowSubclass(hwnd, ListHoverSubclassProc, uIdSubclass);
        break;
    }
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

// -----------------------------------------------------------------------------
// String & Formatting Utilities
// -----------------------------------------------------------------------------

static std::wstring utf8_to_wide(const std::string& s) {
    if (s.empty()) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (needed <= 0) return {};
    std::wstring out(static_cast<size_t>(needed), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), out.data(), needed);
    return out;
}

static std::string wide_to_utf8(const std::wstring& w) {
    if (w.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(static_cast<size_t>(needed), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), out.data(), needed, nullptr, nullptr);
    return out;
}

static std::string to_lower_ascii(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

static std::wstring to_lower_w(std::wstring s) {
    for (wchar_t& c : s) {
        if (c >= L'A' && c <= L'Z') {
            c = static_cast<wchar_t>(c - L'A' + L'a');
        }
    }
    return s;
}

static std::string normalize_slashes(std::string s) {
    std::replace(s.begin(), s.end(), '\\', '/');
    return s;
}

static std::wstring format_size_w(uintmax_t bytes) {
    const wchar_t* units[] = { L"B", L"KB", L"MB", L"GB", L"TB" };
    double val = static_cast<double>(bytes);
    int idx = 0;
    while (val >= 1024.0 && idx < 4) {
        val /= 1024.0;
        ++idx;
    }
    std::wostringstream oss;
    oss << std::fixed << std::setprecision(idx == 0 ? 0 : 2) << val << L" " << units[idx];
    return oss.str();
}

static std::string url_encode_utf8(const std::string& value) {
    static const char hex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(value.size() * 2);
    for (unsigned char c : value) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(static_cast<char>(c));
        }
        else if (c == ' ') {
            out.push_back('+');
        }
        else {
            out.push_back('%');
            out.push_back(hex[(c >> 4) & 0xF]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

// -----------------------------------------------------------------------------
// Lightweight JSON Parser & Workflow String Extractor
// -----------------------------------------------------------------------------

struct JsonValue {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool bool_val = false;
    double num_val = 0.0;
    std::string str_val;
    std::vector<JsonValue> arr_val;
    std::map<std::string, JsonValue> obj_val;

    const JsonValue* get(const std::string& key) const {
        if (type != Type::Object) return nullptr;
        auto it = obj_val.find(key);
        return (it != obj_val.end()) ? &it->second : nullptr;
    }

    std::string as_string(const std::string& def = {}) const {
        return (type == Type::String) ? str_val : def;
    }

    long long as_int(long long def = 0) const {
        return (type == Type::Number) ? static_cast<long long>(num_val) : def;
    }
};

class SimpleJsonParser {
public:
    explicit SimpleJsonParser(const std::string& src) : src_(src), pos_(0) {}

    bool parse(JsonValue& out) {
        skip_ws();
        if (pos_ >= src_.size()) return false;
        out = parse_value();
        return true;
    }

private:
    const std::string& src_;
    size_t pos_;

    void skip_ws() {
        while (pos_ < src_.size() && std::isspace(static_cast<unsigned char>(src_[pos_]))) {
            ++pos_;
        }
    }

    JsonValue parse_value() {
        skip_ws();
        JsonValue v;
        if (pos_ >= src_.size()) return v;
        char c = src_[pos_];
        if (c == '{') return parse_object();
        if (c == '[') return parse_array();
        if (c == '"') {
            v.type = JsonValue::Type::String;
            v.str_val = parse_string();
            return v;
        }
        if (c == 't' && src_.compare(pos_, 4, "true") == 0) {
            pos_ += 4;
            v.type = JsonValue::Type::Bool;
            v.bool_val = true;
            return v;
        }
        if (c == 'f' && src_.compare(pos_, 5, "false") == 0) {
            pos_ += 5;
            v.type = JsonValue::Type::Bool;
            v.bool_val = false;
            return v;
        }
        if (c == 'n' && src_.compare(pos_, 4, "null") == 0) {
            pos_ += 4;
            v.type = JsonValue::Type::Null;
            return v;
        }
        if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) {
            size_t start = pos_;
            while (pos_ < src_.size() &&
                (std::isdigit(static_cast<unsigned char>(src_[pos_])) ||
                 src_[pos_] == '-' || src_[pos_] == '+' ||
                 src_[pos_] == '.' || src_[pos_] == 'e' || src_[pos_] == 'E')) {
                ++pos_;
            }
            v.type = JsonValue::Type::Number;
            try {
                v.num_val = std::stod(src_.substr(start, pos_ - start));
            }
            catch (...) {
                v.num_val = 0.0;
            }
            return v;
        }
        ++pos_;
        return v;
    }

    JsonValue parse_array() {
        JsonValue v;
        v.type = JsonValue::Type::Array;
        ++pos_;
        skip_ws();
        if (pos_ < src_.size() && src_[pos_] == ']') {
            ++pos_;
            return v;
        }
        while (pos_ < src_.size()) {
            v.arr_val.push_back(parse_value());
            skip_ws();
            if (pos_ < src_.size() && src_[pos_] == ',') {
                ++pos_;
                continue;
            }
            if (pos_ < src_.size() && src_[pos_] == ']') {
                ++pos_;
                break;
            }
            ++pos_;
        }
        return v;
    }

    JsonValue parse_object() {
        JsonValue v;
        v.type = JsonValue::Type::Object;
        ++pos_;
        skip_ws();
        if (pos_ < src_.size() && src_[pos_] == '}') {
            ++pos_;
            return v;
        }
        while (pos_ < src_.size()) {
            skip_ws();
            std::string key;
            if (pos_ < src_.size() && src_[pos_] == '"') {
                key = parse_string();
            }
            else {
                ++pos_;
            }
            skip_ws();
            if (pos_ < src_.size() && src_[pos_] == ':') ++pos_;
            v.obj_val.emplace(std::move(key), parse_value());
            skip_ws();
            if (pos_ < src_.size() && src_[pos_] == ',') {
                ++pos_;
                continue;
            }
            if (pos_ < src_.size() && src_[pos_] == '}') {
                ++pos_;
                break;
            }
            ++pos_;
        }
        return v;
    }

    static void append_utf8(std::string& dst, unsigned int cp) {
        if (cp <= 0x7F) {
            dst.push_back(static_cast<char>(cp));
        }
        else if (cp <= 0x7FF) {
            dst.push_back(static_cast<char>(0xC0 | ((cp >> 6) & 0x1F)));
            dst.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
        else if (cp <= 0xFFFF) {
            dst.push_back(static_cast<char>(0xE0 | ((cp >> 12) & 0x0F)));
            dst.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            dst.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
        else if (cp <= 0x10FFFF) {
            dst.push_back(static_cast<char>(0xF0 | ((cp >> 18) & 0x07)));
            dst.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
            dst.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            dst.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
    }

    unsigned int parse_hex4() {
        unsigned int val = 0;
        for (int i = 0; i < 4 && pos_ < src_.size(); ++i, ++pos_) {
            char c = src_[pos_];
            val <<= 4;
            if (c >= '0' && c <= '9') val |= static_cast<unsigned int>(c - '0');
            else if (c >= 'a' && c <= 'f') val |= static_cast<unsigned int>(10 + (c - 'a'));
            else if (c >= 'A' && c <= 'F') val |= static_cast<unsigned int>(10 + (c - 'A'));
        }
        return val;
    }

    std::string parse_string() {
        std::string result;
        if (pos_ >= src_.size() || src_[pos_] != '"') return result;
        ++pos_;
        while (pos_ < src_.size()) {
            char c = src_[pos_++];
            if (c == '"') break;
            if (c == '\\' && pos_ < src_.size()) {
                char esc = src_[pos_++];
                switch (esc) {
                case '"':  result.push_back('"'); break;
                case '\\': result.push_back('\\'); break;
                case '/':  result.push_back('/'); break;
                case 'b':  result.push_back('\b'); break;
                case 'f':  result.push_back('\f'); break;
                case 'n':  result.push_back('\n'); break;
                case 'r':  result.push_back('\r'); break;
                case 't':  result.push_back('\t'); break;
                case 'u': {
                    unsigned int cp = parse_hex4();
                    if (cp >= 0xD800 && cp <= 0xDBFF &&
                        pos_ + 2 < src_.size() && src_[pos_] == '\\' && src_[pos_ + 1] == 'u') {
                        pos_ += 2;
                        unsigned int low = parse_hex4();
                        if (low >= 0xDC00 && low <= 0xDFFF) {
                            cp = 0x10000 + (((cp - 0xD800) << 10) | (low - 0xDC00));
                        }
                    }
                    append_utf8(result, cp);
                    break;
                }
                default: result.push_back(esc); break;
                }
            }
            else {
                result.push_back(c);
            }
        }
        return result;
    }
};

class JsonStringExtractor {
public:
    explicit JsonStringExtractor(const std::string& src) : src_(src), pos_(0) {}

    void extract_all_strings(std::vector<std::string>& out) {
        while (pos_ < src_.size()) {
            if (src_[pos_] == '"') {
                std::string s = parse_string();
                if (!s.empty() && s.size() < 1000) {
                    out.push_back(std::move(s));
                }
            }
            else {
                ++pos_;
            }
        }
    }

private:
    const std::string& src_;
    size_t pos_;

    std::string parse_string() {
        std::string result;
        ++pos_;
        while (pos_ < src_.size()) {
            char c = src_[pos_++];
            if (c == '"') break;
            if (c == '\\' && pos_ < src_.size()) {
                char esc = src_[pos_++];
                switch (esc) {
                case '"':  result.push_back('"'); break;
                case '\\': result.push_back('\\'); break;
                case '/':  result.push_back('/'); break;
                case 'n':  result.push_back('\n'); break;
                case 'r':  result.push_back('\r'); break;
                case 't':  result.push_back('\t'); break;
                default:   result.push_back(esc); break;
                }
            }
            else {
                result.push_back(c);
            }
        }
        return result;
    }
};

// -----------------------------------------------------------------------------
// Model Classification, Placeholder Exclusion & SafeTensors Inspection
// -----------------------------------------------------------------------------

static bool is_ignored_doc_or_placeholder(const std::string& fn_lower) {
    if (fn_lower.rfind("put_", 0) == 0) return true;
    if (fn_lower == "readme.md" || fn_lower == "readme.txt" || fn_lower == ".gitkeep" || fn_lower == ".placeholder") {
        return true;
    }
    return false;
}

static bool is_cache_or_meta_file(const std::string& rel_lower, const std::string& filename_lower) {
    std::string padded = "/" + rel_lower;
    if (padded.find("/.cache/") != std::string::npos || padded.find(".huggingface") != std::string::npos) {
        return true;
    }
    auto ends_with = [](const std::string& s, const std::string& suf) {
        return s.size() >= suf.size() && s.compare(s.size() - suf.size(), suf.size(), suf) == 0;
    };
    if (ends_with(filename_lower, ".metadata") || ends_with(filename_lower, ".lock") ||
        ends_with(filename_lower, ".tmp") || filename_lower == ".validation_cache.json" ||
        filename_lower == ".gitignore" || filename_lower == ".gitattributes" ||
        filename_lower == ".ds_store" || filename_lower == "thumbs.db") {
        return true;
    }
    return false;
}

static std::wstring classify_folder_role(const std::wstring& folder_w, const std::string& fn_lower) {
    std::wstring f = to_lower_w(folder_w);
    if (f == L"checkpoints") return L"Checkpoint";
    if (f == L"diffusion_models" || f == L"unet") return L"Diffusion Model";
    if (f == L"loras") return L"LoRA";
    if (f == L"vae" || f == L"vae_approx") return L"VAE";
    if (f == L"controlnet" || f == L"t2i_adapter") return L"ControlNet";
    if (f == L"clip" || f == L"text_encoders" || f == L"clip_vision") return L"Text Encoder";
    if (f == L"llm" || f == L"vlm") return L"LLM / VLM";
    if (f == L"upscale_models") return L"Upscaler";
    if (f == L"embeddings") return L"Embedding";
    if (f == L"ipadapter" || f == L"pulid" || f == L"instantid") return L"Adapter";
    if (f == L"insightface" || f == L"facerestore_models" || f == L"facedetection") return L"Face Model";
    if (fn_lower.find(".gguf") != std::string::npos) return L"Quantized GGUF";
    return L"Модель";
}

static void detect_hints(const std::string& fn_lower, std::wstring& arch_out, std::wstring& prec_out) {
    if (fn_lower.find("fp8_e4m3fn") != std::string::npos || fn_lower.find("e4m3fn") != std::string::npos) prec_out = L"FP8";
    else if (fn_lower.find("fp8") != std::string::npos) prec_out = L"FP8";
    else if (fn_lower.find("bf16") != std::string::npos) prec_out = L"BF16";
    else if (fn_lower.find("fp16") != std::string::npos || fn_lower.find("f16") != std::string::npos) prec_out = L"FP16";
    else if (fn_lower.find("q4_k") != std::string::npos) prec_out = L"Q4_K";
    else if (fn_lower.find("q8_0") != std::string::npos) prec_out = L"Q8_0";

    if (fn_lower.find("flux") != std::string::npos) arch_out = L"FLUX";
    else if (fn_lower.find("wan2") != std::string::npos || fn_lower.find("wan_2") != std::string::npos) arch_out = L"Wan 2.1/2.2";
    else if (fn_lower.find("hunyuan") != std::string::npos) arch_out = L"HunyuanVideo";
    else if (fn_lower.find("qwen") != std::string::npos) arch_out = L"Qwen";
    else if (fn_lower.find("florence") != std::string::npos) arch_out = L"Florence-2";
    else if (fn_lower.find("sdxl") != std::string::npos) arch_out = L"SDXL";
    else if (fn_lower.find("sd3") != std::string::npos) arch_out = L"SD 3.x";
    else if (fn_lower.find("ltx") != std::string::npos) arch_out = L"LTX-Video";
    else if (fn_lower.find("t5xxl") != std::string::npos || fn_lower.find("umt5") != std::string::npos) arch_out = L"T5";
}

static SafeTensorsMeta read_safetensors_meta(const fs::path& p) {
    SafeTensorsMeta out;
    std::ifstream ifs(p, std::ios::binary);
    if (!ifs) return out;

    uint64_t header_len = 0;
    ifs.read(reinterpret_cast<char*>(&header_len), sizeof(header_len));
    if (!ifs || header_len == 0 || header_len > 262144) return out;

    std::string header_json(static_cast<size_t>(header_len), '\0');
    ifs.read(header_json.data(), static_cast<std::streamsize>(header_len));
    if (!ifs) return out;

    JsonValue root;
    SimpleJsonParser parser(header_json);
    if (!parser.parse(root) || root.type != JsonValue::Type::Object) return out;

    out.valid = true;
    out.tensor_count = root.obj_val.size();
    const JsonValue* meta = root.get("__metadata__");
    if (meta && meta->type == JsonValue::Type::Object) {
        if (out.tensor_count > 0) out.tensor_count -= 1;
        if (const auto* v = meta->get("modelspec.title")) out.title = utf8_to_wide(v->as_string());
        else if (const auto* v2 = meta->get("ss_output_name")) out.title = utf8_to_wide(v2->as_string());
        if (const auto* v = meta->get("modelspec.architecture")) out.architecture = utf8_to_wide(v->as_string());
        if (const auto* v = meta->get("ss_base_model_version")) out.base_model = utf8_to_wide(v->as_string());
        if (const auto* v = meta->get("modelspec.description")) out.description = utf8_to_wide(v->as_string());
    }
    return out;
}

static std::string read_file_bytes(const fs::path& p) {
    std::ifstream ifs(p, std::ios::binary);
    if (!ifs) return {};
    std::ostringstream oss;
    oss << ifs.rdbuf();
    return oss.str();
}

static std::vector<ModelEntry> scan_models_dir(const fs::path& models_dir) {
    std::vector<ModelEntry> result;
    std::error_code ec;

    for (fs::recursive_directory_iterator it(models_dir, fs::directory_options::skip_permission_denied, ec), end;
        it != end; it.increment(ec)) {
        if (ec) {
            ec.clear();
            continue;
        }
        if (!it->is_regular_file(ec)) continue;

        std::wstring fname_w = it->path().filename().wstring();
        std::string fname_lower = to_lower_ascii(wide_to_utf8(fname_w));
        if (is_ignored_doc_or_placeholder(fname_lower)) continue;

        fs::path rel = fs::relative(it->path(), models_dir, ec);
        if (ec) {
            ec.clear();
            continue;
        }

        std::string rel_posix = normalize_slashes(wide_to_utf8(rel.generic_wstring()));
        std::wstring rel_w = rel.generic_wstring();
        std::wstring cat_w = L"root";
        std::wstring sub_w = rel_w;
        auto slash_pos = rel_w.find(L'/');
        if (slash_pos != std::wstring::npos) {
            cat_w = rel_w.substr(0, slash_pos);
            sub_w = rel_w.substr(slash_pos + 1);
        }

        uintmax_t sz = it->file_size(ec);
        if (ec) {
            sz = 0;
            ec.clear();
        }

        ModelEntry entry;
        entry.full_path = it->path();
        entry.name_w = std::move(fname_w);
        entry.rel_path_w = std::move(rel_w);
        entry.sub_path_w = std::move(sub_w);
        entry.category_w = cat_w;
        entry.ext_w = it->path().extension().wstring();
        entry.filename_lower = std::move(fname_lower);
        entry.rel_lower = to_lower_ascii(rel_posix);
        entry.size_bytes = sz;
        entry.is_cache_or_meta = is_cache_or_meta_file(entry.rel_lower, entry.filename_lower);
        entry.role_w = entry.is_cache_or_meta ? L"Кэш / Мета" : classify_folder_role(cat_w, entry.filename_lower);
        detect_hints(entry.filename_lower, entry.arch_hint_w, entry.precision_hint_w);
        entry.selected_for_delete = !entry.is_cache_or_meta;

        if (!entry.is_cache_or_meta && to_lower_w(entry.ext_w) == L".safetensors") {
            entry.safetensors = read_safetensors_meta(entry.full_path);
        }

        result.push_back(std::move(entry));
    }

    return result;
}

static std::vector<fs::path> collect_workflow_files(const fs::path& comfy_dir, bool has_user_dir) {
    std::vector<fs::path> files;
    std::error_code ec;
    fs::path root = has_user_dir ? (comfy_dir / L"user") : comfy_dir;

    for (fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end;
        it != end; it.increment(ec)) {
        if (ec) {
            ec.clear();
            continue;
        }

        if (it->is_directory(ec)) {
            std::string dir_name = to_lower_ascii(wide_to_utf8(it->path().filename().wstring()));
            if (dir_name == "__agent" || dir_name == ".widget-catalog" || dir_name == "scratch" ||
                dir_name == ".git" || dir_name == "__pycache__" || dir_name == "temp" ||
                dir_name == "cache") {
                it.disable_recursion_pending();
                continue;
            }
            if (!has_user_dir &&
                (dir_name == "models" || dir_name == "custom_nodes" ||
                 dir_name == "output" || dir_name == "input")) {
                it.disable_recursion_pending();
                continue;
            }
        }

        if (!it->is_regular_file(ec)) continue;
        std::string fn = to_lower_ascii(wide_to_utf8(it->path().filename().wstring()));
        if (fn == "object_info.json" || fn == "comfy.settings.json") continue;
        if (to_lower_w(it->path().extension().wstring()) == L".json") {
            files.push_back(it->path());
        }
    }

    std::sort(files.begin(), files.end());
    return files;
}

// -----------------------------------------------------------------------------
// Live Hugging Face Lookup via WinHTTP
// -----------------------------------------------------------------------------

static std::string build_clean_hf_query(const ModelEntry& m) {
    std::string target = wide_to_utf8(m.name_w);
    if ((m.filename_lower == "model.safetensors" || m.filename_lower == "config.json" ||
         m.filename_lower == "pytorch_model.bin") && !m.sub_path_w.empty()) {
        std::string sub = wide_to_utf8(m.sub_path_w);
        auto pos = sub.find('/');
        if (pos != std::string::npos) target = sub.substr(0, pos);
    }

    const char* exts[] = { ".safetensors", ".ckpt", ".pt", ".pth", ".bin", ".gguf", ".onnx", ".metadata", ".download" };
    for (int pass = 0; pass < 2; ++pass) {
        std::string lower = to_lower_ascii(target);
        for (const char* ext : exts) {
            size_t len = std::strlen(ext);
            if (lower.size() > len && lower.compare(lower.size() - len, len, ext) == 0) {
                target.resize(target.size() - len);
                break;
            }
        }
    }

    const char* suffixes[] = { "-fp8", "_fp8", "-fp16", "_fp16", "-bf16", "_bf16", "_e4m3fn", "-e4m3fn", "_scaled" };
    for (const char* suf : suffixes) {
        size_t pos = to_lower_ascii(target).find(suf);
        if (pos != std::string::npos) target.erase(pos, std::strlen(suf));
    }
    std::replace(target.begin(), target.end(), '_', ' ');
    return target;
}

static std::string winhttp_get_https(const std::wstring& host, const std::wstring& path_and_query) {
    std::string response;
    HINTERNET hSession = WinHttpOpen(L"ComfyCleaner/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return response;

    WinHttpSetTimeouts(hSession, 4000, 4000, 4000, 5000);
    HINTERNET hConnect = WinHttpConnect(hSession, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (hConnect) {
        HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", path_and_query.c_str(),
            nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (hRequest) {
            if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
                WinHttpReceiveResponse(hRequest, nullptr)) {
                DWORD avail = 0;
                while (WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0) {
                    std::string chunk(avail, '\0');
                    DWORD read = 0;
                    if (WinHttpReadData(hRequest, chunk.data(), avail, &read) && read > 0) {
                        chunk.resize(read);
                        response += chunk;
                    }
                    else {
                        break;
                    }
                }
            }
            WinHttpCloseHandle(hRequest);
        }
        WinHttpCloseHandle(hConnect);
    }
    WinHttpCloseHandle(hSession);
    return response;
}

static HfLookupResult query_huggingface_sync(const ModelEntry& m) {
    HfLookupResult res;
    std::string query = build_clean_hf_query(m);
    res.query_used = utf8_to_wide(query);
    std::string encoded = url_encode_utf8(query);
    std::wstring enc_w = utf8_to_wide(encoded);

    res.hf_search_url = L"https://huggingface.co/models?search=" + enc_w;
    res.mirror_search_url = L"https://hf-mirror.com/models?search=" + enc_w;
    res.civit_search_url = L"https://civitai.com/search/models?query=" + enc_w;

    std::wstring api_path = L"/api/models?search=" + enc_w + L"&limit=3&full=true";
    std::string raw = winhttp_get_https(L"huggingface.co", api_path);
    if (raw.empty()) return res;

    JsonValue json;
    SimpleJsonParser parser(raw);
    if (!parser.parse(json) || json.type != JsonValue::Type::Array) return res;

    res.network_ok = true;
    for (const auto& item : json.arr_val) {
        if (item.type != JsonValue::Type::Object) continue;
        std::string id;
        if (const auto* v = item.get("id")) id = v->as_string();
        else if (const auto* v2 = item.get("modelId")) id = v2->as_string();
        if (id.empty()) continue;

        HfRepoInfo repo;
        repo.id = utf8_to_wide(id);
        repo.url = L"https://huggingface.co/" + repo.id;
        repo.mirror_url = L"https://hf-mirror.com/" + repo.id;
        if (const auto* dl = item.get("downloads")) repo.downloads = dl->as_int();
        if (const auto* lk = item.get("likes")) repo.likes = lk->as_int();
        if (const auto* pt = item.get("pipeline_tag")) repo.pipeline_tag = utf8_to_wide(pt->as_string());
        res.repos.push_back(std::move(repo));
    }
    return res;
}

// -----------------------------------------------------------------------------
// Display Row Construction, Sorting & Summary Update
// -----------------------------------------------------------------------------

static bool detect_system_dark_mode() {
    DWORD val = 0;
    DWORD sz = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme",
            RRF_RT_REG_DWORD,
            nullptr,
            &val,
            &sz) == ERROR_SUCCESS) {
        return val == 0;
    }
    return true;
}

static bool detect_system_russian() {
    LANGID lid = GetUserDefaultUILanguage();
    return PRIMARYLANGID(lid) == LANG_RUSSIAN;
}

static fs::path get_settings_file_path() {
    wchar_t appdata[MAX_PATH]{};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, SHGFP_TYPE_CURRENT, appdata))) {
        return fs::path(appdata) / L"ComfyCleaner" / L"settings.ini";
    }
    return fs::current_path() / L"comfycleaner_settings.ini";
}

static void save_settings() {
    fs::path cfg = get_settings_file_path();
    std::error_code ec;
    fs::create_directories(cfg.parent_path(), ec);
    std::ofstream ofs(cfg, std::ios::binary | std::ios::trunc);
    if (!ofs) return;

    const char* t_str = (g_app.theme_pref == ThemePref::Dark) ? "dark"
        : (g_app.theme_pref == ThemePref::Light ? "light" : "auto");
    const char* l_str = (g_app.lang_pref == LangPref::Ru) ? "ru"
        : (g_app.lang_pref == LangPref::En ? "en" : "auto");

    ofs << "path=" << wide_to_utf8(g_app.saved_path_w) << "\n";
    ofs << "theme=" << t_str << "\n";
    ofs << "lang=" << l_str << "\n";
}

static void load_settings() {
    g_app.theme_pref = ThemePref::Auto;
    g_app.lang_pref = LangPref::Auto;
    g_app.saved_path_w.clear();

    fs::path cfg = get_settings_file_path();
    std::ifstream ifs(cfg, std::ios::binary);
    if (ifs) {
        std::string line;
        while (std::getline(ifs, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            auto eq = line.find('=');
            if (eq == std::string::npos) continue;
            std::string key = line.substr(0, eq);
            std::string val = line.substr(eq + 1);
            if (key == "path") {
                g_app.saved_path_w = utf8_to_wide(val);
            }
            else if (key == "theme") {
                if (val == "dark") g_app.theme_pref = ThemePref::Dark;
                else if (val == "light") g_app.theme_pref = ThemePref::Light;
                else g_app.theme_pref = ThemePref::Auto;
            }
            else if (key == "lang") {
                if (val == "ru") g_app.lang_pref = LangPref::Ru;
                else if (val == "en") g_app.lang_pref = LangPref::En;
                else g_app.lang_pref = LangPref::Auto;
            }
        }
    }

    g_app.is_ru = (g_app.lang_pref == LangPref::Auto)
        ? detect_system_russian()
        : (g_app.lang_pref == LangPref::Ru);
}

static void rebuild_theme_brushes() {
    if (g_app.brush_bg_main) DeleteObject(g_app.brush_bg_main);
    if (g_app.brush_bg_surface) DeleteObject(g_app.brush_bg_surface);
    if (g_app.brush_bg_input) DeleteObject(g_app.brush_bg_input);
    if (g_app.brush_bg_elevated) DeleteObject(g_app.brush_bg_elevated);

    g_app.brush_bg_main     = CreateSolidBrush(g_theme.BgMain);
    g_app.brush_bg_surface  = CreateSolidBrush(g_theme.BgSurface);
    g_app.brush_bg_input    = CreateSolidBrush(g_theme.BgInput);
    g_app.brush_bg_elevated = CreateSolidBrush(g_theme.BgElevated);
}

static void update_summary_controls() {
    size_t sel_count = 0;
    uintmax_t sel_bytes = 0;
    size_t visible_in_tab = 0;
    bool show_used = (g_app.active_tab == ActiveTab::Used);

    for (const auto& m : g_app.all_models) {
        if (m.used == show_used) {
            if (g_app.hide_cache && m.is_cache_or_meta) continue;
            ++visible_in_tab;
            if (m.selected_for_delete) {
                ++sel_count;
                sel_bytes += m.size_bytes;
            }
        }
    }

    if (g_app.has_scanned) {
        std::wostringstream oss;
        oss << tr(L"Выбрано: ", L"Selected: ") << sel_count
            << tr(L" из ", L" of ") << visible_in_tab
            << L"  •  " << format_size_w(sel_bytes);
        SetWindowTextW(g_app.lbl_summary, oss.str().c_str());
    }
    else {
        SetWindowTextW(g_app.lbl_summary,
            tr(L"Укажите путь к ComfyUI и нажмите «Сканировать».",
               L"Enter your ComfyUI folder path and click Scan."));
    }

    ShowWindow(g_app.btn_select_all, SW_SHOW);
    ShowWindow(g_app.btn_unselect_all, SW_SHOW);
    ShowWindow(g_app.btn_delete_trash, SW_SHOW);
    ShowWindow(g_app.btn_delete_perm, SW_SHOW);

    BOOL can_del = (sel_count > 0) ? TRUE : FALSE;
    EnableWindow(g_app.btn_delete_trash, can_del);
    EnableWindow(g_app.btn_delete_perm, can_del);
    InvalidateRect(g_app.btn_delete_trash, nullptr, FALSE);
    InvalidateRect(g_app.btn_delete_perm, nullptr, FALSE);
}

static bool compare_model_indices(size_t ia, size_t ib) {
    const auto& a = g_app.all_models[ia];
    const auto& b = g_app.all_models[ib];
    int cmp = 0;

    switch (g_app.sort_field) {
    case SortField::Folder:
        if (a.category_w != b.category_w) cmp = (a.category_w < b.category_w) ? -1 : 1;
        else cmp = (a.sub_path_w < b.sub_path_w) ? -1 : (a.sub_path_w > b.sub_path_w ? 1 : 0);
        break;
    case SortField::Model:
        cmp = (a.sub_path_w < b.sub_path_w) ? -1 : (a.sub_path_w > b.sub_path_w ? 1 : 0);
        break;
    case SortField::Info:
    case SortField::Details:
        if (g_app.active_tab == ActiveTab::Used) {
            if (a.used_in_workflows.size() != b.used_in_workflows.size())
                cmp = (a.used_in_workflows.size() < b.used_in_workflows.size()) ? -1 : 1;
        }
        else {
            cmp = (a.role_w < b.role_w) ? -1 : (a.role_w > b.role_w ? 1 : 0);
        }
        break;
    case SortField::Size:
        if (a.size_bytes != b.size_bytes) cmp = (a.size_bytes < b.size_bytes) ? -1 : 1;
        break;
    }

    if (cmp == 0) {
        cmp = (a.rel_path_w < b.rel_path_w) ? -1 : (a.rel_path_w > b.rel_path_w ? 1 : 0);
    }
    return g_app.sort_asc ? (cmp < 0) : (cmp > 0);
}

static void rebuild_display_rows() {
    g_app.display_rows.clear();
    g_app.hover_row = -1;
    g_app.hover_col = -1;

    std::wstring q_lower = to_lower_w(g_app.search_query_w);
    std::vector<size_t> filtered;
    filtered.reserve(g_app.all_models.size());

    for (size_t i = 0; i < g_app.all_models.size(); ++i) {
        const auto& m = g_app.all_models[i];
        if (g_app.active_tab == ActiveTab::Used && !m.used) continue;
        if (g_app.active_tab == ActiveTab::Unused && m.used) continue;
        if (g_app.hide_cache && m.is_cache_or_meta) continue;

        if (!q_lower.empty()) {
            bool match = (to_lower_w(m.rel_path_w).find(q_lower) != std::wstring::npos) ||
                         (to_lower_w(m.role_w).find(q_lower) != std::wstring::npos) ||
                         (to_lower_w(m.arch_hint_w).find(q_lower) != std::wstring::npos);
            if (!match) continue;
        }
        filtered.push_back(i);
    }

    if (!g_app.group_by_folder) {
        std::sort(filtered.begin(), filtered.end(), compare_model_indices);
        for (size_t idx : filtered) {
            DisplayRow r;
            r.kind = RowKind::ModelItem;
            r.model_index = idx;
            g_app.display_rows.push_back(std::move(r));
        }
    }
    else {
        struct FolderGroup {
            std::wstring name;
            std::vector<size_t> indices;
            uintmax_t total_bytes = 0;
        };
        std::map<std::wstring, FolderGroup> groups_map;
        for (size_t idx : filtered) {
            const auto& m = g_app.all_models[idx];
            auto& grp = groups_map[m.category_w];
            grp.name = m.category_w;
            grp.indices.push_back(idx);
            grp.total_bytes += m.size_bytes;
        }

        std::vector<FolderGroup> groups;
        groups.reserve(groups_map.size());
        for (auto& kv : groups_map) {
            std::sort(kv.second.indices.begin(), kv.second.indices.end(), compare_model_indices);
            groups.push_back(std::move(kv.second));
        }

        std::sort(groups.begin(), groups.end(), [](const FolderGroup& a, const FolderGroup& b) {
            if (g_app.sort_field == SortField::Size && a.total_bytes != b.total_bytes) {
                return g_app.sort_asc ? (a.total_bytes < b.total_bytes) : (a.total_bytes > b.total_bytes);
            }
            if (g_app.sort_field == SortField::Folder) {
                return g_app.sort_asc ? (a.name < b.name) : (a.name > b.name);
            }
            return a.total_bytes > b.total_bytes;
        });

        for (size_t gi = 0; gi < groups.size(); ++gi) {
            const auto& grp = groups[gi];
            if (gi > 0) {
                DisplayRow spacer;
                spacer.kind = RowKind::Spacer;
                g_app.display_rows.push_back(std::move(spacer));
            }

            bool collapsed = g_app.collapsed_folders.count(grp.name) > 0;
            size_t sel_cnt = 0;
            for (size_t idx : grp.indices) {
                if (g_app.all_models[idx].selected_for_delete) ++sel_cnt;
            }

            DisplayRow hdr;
            hdr.kind = RowKind::FolderHeader;
            hdr.folder_name = grp.name;
            hdr.folder_item_count = grp.indices.size();
            hdr.folder_total_bytes = grp.total_bytes;
            hdr.folder_collapsed = collapsed;
            hdr.folder_all_selected = (!grp.indices.empty() && sel_cnt == grp.indices.size());
            hdr.folder_some_selected = (sel_cnt > 0 && sel_cnt < grp.indices.size());
            g_app.display_rows.push_back(std::move(hdr));

            if (!collapsed) {
                for (size_t idx : grp.indices) {
                    DisplayRow item;
                    item.kind = RowKind::ModelItem;
                    item.model_index = idx;
                    g_app.display_rows.push_back(std::move(item));
                }
            }
        }
    }

    ListView_SetItemCountEx(g_app.list_models, static_cast<int>(g_app.display_rows.size()), LVSICF_NOINVALIDATEALL);
    update_column_widths();
    InvalidateRect(g_app.list_models, nullptr, TRUE);
    InvalidateRect(ListView_GetHeader(g_app.list_models), nullptr, TRUE);
    update_summary_controls();
}

static void update_tab_and_toggle_labels() {
    std::wostringstream u1, u2;
    u1 << tr(L"Неиспользуемые (", L"Unused (") << g_app.unused_models_count << L")";
    u2 << tr(L"Используемые (", L"Used (") << g_app.used_models_count << L")";
    SetWindowTextW(g_app.tab_unused, u1.str().c_str());
    SetWindowTextW(g_app.tab_used, u2.str().c_str());

    SetWindowTextW(g_app.btn_group,
        g_app.group_by_folder ? tr(L"По папкам: ВКЛ", L"By folder: ON") : tr(L"По папкам: ВЫКЛ", L"By folder: OFF"));
    SetWindowTextW(g_app.btn_hide_cache,
        g_app.hide_cache ? tr(L"Кэш: скрыт", L"Cache: hidden") : tr(L"Кэш: показан", L"Cache: shown"));

    InvalidateRect(g_app.tab_unused, nullptr, FALSE);
    InvalidateRect(g_app.tab_used, nullptr, FALSE);
    InvalidateRect(g_app.btn_group, nullptr, FALSE);
    InvalidateRect(g_app.btn_hide_cache, nullptr, FALSE);
}

static void update_tooltip_text(HWND target, const wchar_t* text) {
    if (!g_app.tooltip_hwnd || !target) return;
    TOOLINFOW ti{};
    ti.cbSize = sizeof(ti);
    ti.hwnd = g_app.hwnd;
    ti.uId = reinterpret_cast<UINT_PTR>(target);
    ti.lpszText = const_cast<LPWSTR>(text);
    SendMessageW(g_app.tooltip_hwnd, TTM_UPDATETIPTEXTW, 0, reinterpret_cast<LPARAM>(&ti));
}

static void refresh_localized_controls() {
    SendMessageW(g_app.edit_path, EM_SETCUEBANNER, TRUE,
        reinterpret_cast<LPARAM>(tr(L"Укажите путь к папке ComfyUI...", L"Enter ComfyUI folder path...")));
    SendMessageW(g_app.edit_search, EM_SETCUEBANNER, TRUE,
        reinterpret_cast<LPARAM>(tr(L"Поиск модели...", L"Search model...")));

    SetWindowTextW(g_app.btn_browse, tr(L"Обзор...", L"Browse..."));
    SetWindowTextW(g_app.btn_scan, tr(L"Сканировать", L"Scan"));
    SetWindowTextW(g_app.btn_select_all, tr(L"Выбрать все", L"Select all"));
    SetWindowTextW(g_app.btn_unselect_all, tr(L"Снять все", L"Clear all"));
    SetWindowTextW(g_app.btn_delete_trash, tr(L"Удалить в корзину", L"Move to Trash"));
    SetWindowTextW(g_app.btn_delete_perm, tr(L"Удалить навсегда", L"Delete forever"));

    update_tooltip_text(g_app.btn_open_wf, tr(L"Открыть папку с Workflow", L"Open Workflows folder"));
    update_tooltip_text(g_app.btn_open_models, tr(L"Открыть папку с моделями", L"Open Models folder"));
    update_tooltip_text(g_app.btn_settings, tr(L"Настройки", L"Settings"));

    HWND hdr = ListView_GetHeader(g_app.list_models);
    if (hdr) {
        auto set_col = [&](int idx, const wchar_t* text) {
            LVCOLUMNW col{};
            col.mask = LVCF_TEXT;
            col.pszText = const_cast<LPWSTR>(text);
            ListView_SetColumn(g_app.list_models, idx, &col);
        };
        set_col(0, tr(L"Папка", L"Folder"));
        set_col(1, tr(L"Модель", L"Model"));
        set_col(2, tr(L"Тип", L"Type"));
        set_col(3, tr(L"Описание", L"Details"));
        set_col(4, tr(L"Размер", L"Size"));
    }

    update_tab_and_toggle_labels();
    update_summary_controls();
    InvalidateRect(g_app.hwnd, nullptr, TRUE);
}

static void apply_theme_and_language(bool redraw_ui) {
    bool dark = (g_app.theme_pref == ThemePref::Auto)
        ? detect_system_dark_mode()
        : (g_app.theme_pref == ThemePref::Dark);
    g_theme = dark ? make_dark_palette() : make_light_palette();

    g_app.is_ru = (g_app.lang_pref == LangPref::Auto)
        ? detect_system_russian()
        : (g_app.lang_pref == LangPref::Ru);

    rebuild_theme_brushes();

    if (redraw_ui && g_app.hwnd) {
        BOOL dwm_dark = dark ? TRUE : FALSE;
        DwmSetWindowAttribute(g_app.hwnd, 20, &dwm_dark, sizeof(dwm_dark));
        SetClassLongPtrW(g_app.hwnd, GCLP_HBRBACKGROUND, reinterpret_cast<LONG_PTR>(g_app.brush_bg_main));

        if (g_app.list_models) {
            SetWindowTheme(g_app.list_models, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
            ListView_SetBkColor(g_app.list_models, g_theme.BgSurface);
            ListView_SetTextBkColor(g_app.list_models, g_theme.BgSurface);
        }

        if (g_app.settings_hwnd && IsWindow(g_app.settings_hwnd)) {
            DwmSetWindowAttribute(g_app.settings_hwnd, 20, &dwm_dark, sizeof(dwm_dark));
            SetClassLongPtrW(g_app.settings_hwnd, GCLP_HBRBACKGROUND, reinterpret_cast<LONG_PTR>(g_app.brush_bg_surface));
            InvalidateRect(g_app.settings_hwnd, nullptr, TRUE);
        }

        refresh_localized_controls();
        EnumChildWindows(g_app.hwnd, [](HWND child, LPARAM) -> BOOL {
            InvalidateRect(child, nullptr, TRUE);
            return TRUE;
        }, 0);
        InvalidateRect(g_app.hwnd, nullptr, TRUE);
    }
}

// -----------------------------------------------------------------------------
// Model Inspector / Hugging Face & Mirror Popup Window
// -----------------------------------------------------------------------------

struct DetailsWindowState {
    ModelEntry model;
    size_t total_workflows = 0;
    HfLookupResult hf_result;
    bool loading = true;
    std::shared_ptr<std::atomic<bool>> alive = std::make_shared<std::atomic<bool>>(true);

    HWND hwnd = nullptr;
    HWND edit_body = nullptr;
    HWND btn_hf = nullptr;
    HWND btn_mirror = nullptr;
    HWND btn_civit = nullptr;
    HWND btn_reveal = nullptr;
    HWND btn_close = nullptr;
    HWND hover_hwnd = nullptr;
};

static void reveal_file_in_explorer(const fs::path& full_path) {
    fs::path pref = full_path;
    pref.make_preferred();
    std::wstring w = pref.wstring();
    if (w.empty()) return;

    PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(w.c_str());
    if (pidl) {
        HRESULT hr = SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
        ILFree(pidl);
        if (SUCCEEDED(hr)) return;
    }
    std::wstring args = L"/select,\"" + w + L"\"";
    ShellExecuteW(nullptr, L"open", L"explorer.exe", args.c_str(), nullptr, SW_SHOWNORMAL);
}

static void open_comfy_subfolder(bool open_workflows) {
    wchar_t buf[MAX_PATH * 2]{};
    GetWindowTextW(g_app.edit_path, buf, static_cast<int>(std::size(buf)));
    std::wstring raw(buf);
    while (!raw.empty() && (raw.front() == L' ' || raw.front() == L'"')) raw.erase(raw.begin());
    while (!raw.empty() && (raw.back() == L' ' || raw.back() == L'"')) raw.pop_back();

    if (raw.empty()) {
        MessageBoxW(g_app.hwnd, tr(L"Укажите путь к папке ComfyUI.", L"Please specify the ComfyUI folder path."), L"ComfyCleaner", MB_ICONWARNING);
        return;
    }

    fs::path root(raw);
    std::error_code ec;
    if (!fs::exists(root, ec) || !fs::is_directory(root, ec)) {
        MessageBoxW(g_app.hwnd, tr(L"Указанная папка ComfyUI не найдена.", L"The specified ComfyUI folder was not found."), L"ComfyCleaner", MB_ICONERROR);
        return;
    }

    fs::path target = root;
    if (open_workflows) {
        fs::path wf_default = root / L"user" / L"default" / L"workflows";
        fs::path user_dir = root / L"user";
        if (fs::exists(wf_default, ec) && fs::is_directory(wf_default, ec)) target = wf_default;
        else if (fs::exists(user_dir, ec) && fs::is_directory(user_dir, ec)) target = user_dir;
    }
    else {
        fs::path models_dir = root / L"models";
        if (fs::exists(models_dir, ec) && fs::is_directory(models_dir, ec)) target = models_dir;
    }

    target.make_preferred();
    ShellExecuteW(g_app.hwnd, L"open", target.wstring().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

static std::wstring build_details_text(const DetailsWindowState& st) {
    std::wostringstream oss;
    oss << tr(L"Файл:    ", L"File:    ") << st.model.name_w << L"\r\n";
    oss << tr(L"Путь:    ", L"Path:    ") << L"models/" << st.model.rel_path_w << L"\r\n";
    oss << tr(L"Тип:     ", L"Type:    ") << st.model.role_w;
    if (!st.model.arch_hint_w.empty()) oss << L"  •  " << st.model.arch_hint_w;
    if (!st.model.precision_hint_w.empty()) oss << L"  •  " << st.model.precision_hint_w;
    oss << L"\r\n" << tr(L"Размер:  ", L"Size:    ") << format_size_w(st.model.size_bytes)
        << L" (" << st.model.size_bytes << tr(L" байт)\r\n", L" bytes)\r\n");

    if (st.model.safetensors.valid) {
        oss << L"\r\n" << tr(L"Метаданные SafeTensors:\r\n", L"SafeTensors Metadata:\r\n");
        if (!st.model.safetensors.title.empty())
            oss << tr(L"  Название:     ", L"  Title:        ") << st.model.safetensors.title << L"\r\n";
        if (!st.model.safetensors.architecture.empty())
            oss << tr(L"  Архитектура:  ", L"  Architecture: ") << st.model.safetensors.architecture << L"\r\n";
        if (!st.model.safetensors.base_model.empty())
            oss << tr(L"  База:         ", L"  Base model:   ") << st.model.safetensors.base_model << L"\r\n";
        oss << tr(L"  Тензоров:     ", L"  Tensors:      ") << st.model.safetensors.tensor_count << L"\r\n";
        if (!st.model.safetensors.description.empty())
            oss << tr(L"  Описание:     ", L"  Description:  ") << st.model.safetensors.description << L"\r\n";
    }

    oss << L"\r\n" << tr(L"Использование в воркфлоу:\r\n", L"Workflow Usage:\r\n");
    if (st.model.used) {
        oss << tr(L"  Найдена в ", L"  Used in ") << st.model.used_in_workflows.size()
            << tr(L" воркфлоу:\r\n", L" workflow(s):\r\n");
        for (const auto& wf : st.model.used_in_workflows) {
            oss << L"    • " << wf << L"\r\n";
        }
    }
    else {
        oss << tr(L"  Не найдена ни в одном из ", L"  Not referenced in any of ")
            << st.total_workflows << tr(L" JSON-воркфлоу.\r\n", L" JSON workflows.\r\n");
    }

    oss << L"\r\n" << tr(L"Ссылки (Hugging Face / Зеркало):\r\n", L"Links (Hugging Face / Mirror):\r\n");
    if (st.loading) {
        oss << tr(L"  Поиск модели в каталоге Hugging Face...\r\n", L"  Searching Hugging Face catalog...\r\n");
    }
    else if (!st.hf_result.repos.empty()) {
        for (size_t i = 0; i < st.hf_result.repos.size(); ++i) {
            const auto& r = st.hf_result.repos[i];
            oss << L"  " << (i + 1) << L". " << r.id;
            if (!r.pipeline_tag.empty()) oss << L" [" << r.pipeline_tag << L"]";
            oss << L"  (" << r.downloads << tr(L" скач., ", L" downloads, ") << r.likes << tr(L" лайков)\r\n", L" likes)\r\n");
            oss << L"     Hugging Face: " << r.url << L"\r\n";
            oss << tr(L"     Зеркало:      ", L"     Mirror:       ") << r.mirror_url << L"\r\n";
        }
    }
    else {
        oss << tr(L"  Запрос: \"", L"  Query: \"") << st.hf_result.query_used << L"\"\r\n";
        oss << L"  Hugging Face: " << st.hf_result.hf_search_url << L"\r\n";
        oss << tr(L"  Зеркало:      ", L"  Mirror:       ") << st.hf_result.mirror_search_url << L"\r\n";
    }

    return oss.str();
}

static void add_round_rect_path(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& r, float radius) {
    float d = radius * 2.0f;
    path.AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
    path.AddArc(r.X + r.Width - d, r.Y, d, d, 270.0f, 90.0f);
    path.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0.0f, 90.0f);
    path.AddArc(r.X, r.Y + r.Height - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

static void draw_round_rect_aa(HDC hdc, const RECT& rc, float radius, COLORREF fill, COLORREF border, float border_width = 1.0f) {
    if (rc.right - rc.left <= 2 || rc.bottom - rc.top <= 2) return;
    Gdiplus::Graphics g(hdc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

    Gdiplus::RectF r(
        static_cast<float>(rc.left) + 0.5f,
        static_cast<float>(rc.top) + 0.5f,
        static_cast<float>(rc.right - rc.left) - 1.5f,
        static_cast<float>(rc.bottom - rc.top) - 1.5f);

    Gdiplus::GraphicsPath path;
    add_round_rect_path(path, r, radius);

    Gdiplus::SolidBrush br(gp_col(fill));
    Gdiplus::Pen pen(gp_col(border), border_width);
    g.FillPath(&br, &path);
    g.DrawPath(&pen, &path);
}

static LRESULT CALLBACK DetailsWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<DetailsWindowState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
    case WM_CREATE: {
        BOOL dark = g_theme.is_dark ? TRUE : FALSE;
        DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
        if (g_app.app_icon) {
            SendMessageW(hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(g_app.app_icon));
            SendMessageW(hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(g_app.app_icon));
        }

        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        st = reinterpret_cast<DetailsWindowState*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
        st->hwnd = hwnd;

        auto make_child = [&](LPCWSTR cls, LPCWSTR txt, DWORD style, int id, HFONT font) {
            HWND h = CreateWindowExW(0, cls, txt, WS_CHILD | WS_VISIBLE | style,
                0, 0, 100, 32, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                GetModuleHandleW(nullptr), nullptr);
            SendMessageW(h, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
            return h;
        };

        st->edit_body = make_child(L"EDIT", build_details_text(*st).c_str(),
            WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL, IDC_DET_TEXT_BODY, g_app.font_mono);
        SetWindowTheme(st->edit_body, g_theme.is_dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);

        st->btn_hf     = make_child(L"BUTTON", L"Hugging Face", BS_OWNERDRAW | WS_TABSTOP, IDC_DET_BTN_HF, g_app.font_bold);
        st->btn_mirror = make_child(L"BUTTON", tr(L"Зеркало HF", L"HF-Mirror"), BS_OWNERDRAW | WS_TABSTOP, IDC_DET_BTN_MIRROR, g_app.font_bold);
        st->btn_civit  = make_child(L"BUTTON", L"CivitAI",      BS_OWNERDRAW | WS_TABSTOP, IDC_DET_BTN_CIVIT, g_app.font_bold);
        st->btn_reveal = make_child(L"BUTTON", tr(L"Открыть в папке", L"Show in folder"), BS_OWNERDRAW | WS_TABSTOP, IDC_DET_BTN_REVEAL, g_app.font_bold);
        st->btn_close  = make_child(L"BUTTON", tr(L"Закрыть", L"Close"), BS_OWNERDRAW | WS_TABSTOP, IDC_DET_BTN_CLOSE, g_app.font_bold);

        attach_hover_subclass(st->btn_hf, &st->hover_hwnd);
        attach_hover_subclass(st->btn_mirror, &st->hover_hwnd);
        attach_hover_subclass(st->btn_civit, &st->hover_hwnd);
        attach_hover_subclass(st->btn_reveal, &st->hover_hwnd);
        attach_hover_subclass(st->btn_close, &st->hover_hwnd);

        ModelEntry model_copy = st->model;
        auto alive_flag = st->alive;
        std::thread([hwnd, model_copy, alive_flag]() {
            auto* res = new HfLookupResult(query_huggingface_sync(model_copy));
            if (!alive_flag->load() || !PostMessageW(hwnd, WM_APP_HF_LOADED, 0, reinterpret_cast<LPARAM>(res))) {
                delete res;
            }
        }).detach();
        return 0;
    }
    case WM_SIZE: {
        if (!st) break;
        int w = LOWORD(lParam);
        int h = HIWORD(lParam);
        int pad = 16;
        int btn_h = 36;
        MoveWindow(st->edit_body, pad, pad, w - pad * 2, std::max(100, h - pad * 3 - btn_h), TRUE);

        int y = h - pad - btn_h;
        MoveWindow(st->btn_hf,     pad,       y, 126, btn_h, TRUE);
        MoveWindow(st->btn_mirror, pad + 134, y, 120, btn_h, TRUE);
        MoveWindow(st->btn_civit,  pad + 262, y, 92,  btn_h, TRUE);
        MoveWindow(st->btn_reveal, w - pad - 266, y, 158, btn_h, TRUE);
        MoveWindow(st->btn_close,  w - pad - 100, y, 100, btn_h, TRUE);
        return 0;
    }
    case WM_APP_HF_LOADED: {
        auto* res = reinterpret_cast<HfLookupResult*>(lParam);
        if (st && res) {
            st->hf_result = std::move(*res);
            st->loading = false;
            SetWindowTextW(st->edit_body, build_details_text(*st).c_str());
        }
        delete res;
        return 0;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT: {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        SetTextColor(hdc, g_theme.TextPrimary);
        SetBkColor(hdc, g_theme.BgSurface);
        return reinterpret_cast<LRESULT>(g_app.brush_bg_surface);
    }
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc{};
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, g_app.brush_bg_main);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DRAWITEM: {
        auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
        if (!dis || dis->CtlType != ODT_BUTTON) break;

        int id = static_cast<int>(dis->CtlID);
        bool hovered = (st && st->hover_hwnd == dis->hwndItem);
        bool pressed = (dis->itemState & ODS_SELECTED) != 0;
        bool primary = (id == IDC_DET_BTN_HF);

        COLORREF fill = primary
            ? (hovered ? g_theme.AccentHover : g_theme.Accent)
            : (hovered ? g_theme.BgHover : g_theme.BgElevated);
        COLORREF border = primary
            ? g_theme.AccentHover
            : (hovered ? g_theme.BorderFocus : g_theme.BorderSubtle);
        COLORREF txt_col = primary ? RGB(255, 255, 255) : g_theme.TextPrimary;

        FillRect(dis->hDC, &dis->rcItem, g_app.brush_bg_main);
        RECT r = dis->rcItem;
        if (pressed) OffsetRect(&r, 0, 1);
        draw_round_rect_aa(dis->hDC, r, 7.0f, fill, border);

        wchar_t txt[64]{};
        GetWindowTextW(dis->hwndItem, txt, 64);
        SetBkMode(dis->hDC, TRANSPARENT);
        SetTextColor(dis->hDC, txt_col);
        HGDIOBJ of = SelectObject(dis->hDC, g_app.font_bold);
        DrawTextW(dis->hDC, txt, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(dis->hDC, of);
        return TRUE;
    }
    case WM_COMMAND: {
        if (!st) break;
        int id = LOWORD(wParam);
        if (id == IDC_DET_BTN_CLOSE) {
            DestroyWindow(hwnd);
        }
        else if (id == IDC_DET_BTN_HF) {
            std::wstring url = !st->hf_result.repos.empty()
                ? st->hf_result.repos[0].url
                : (st->hf_result.hf_search_url.empty()
                    ? L"https://huggingface.co/models?search=" + utf8_to_wide(url_encode_utf8(build_clean_hf_query(st->model)))
                    : st->hf_result.hf_search_url);
            ShellExecuteW(hwnd, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        }
        else if (id == IDC_DET_BTN_MIRROR) {
            std::wstring url = !st->hf_result.repos.empty()
                ? st->hf_result.repos[0].mirror_url
                : (st->hf_result.mirror_search_url.empty()
                    ? L"https://hf-mirror.com/models?search=" + utf8_to_wide(url_encode_utf8(build_clean_hf_query(st->model)))
                    : st->hf_result.mirror_search_url);
            ShellExecuteW(hwnd, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        }
        else if (id == IDC_DET_BTN_CIVIT) {
            std::wstring url = st->hf_result.civit_search_url.empty()
                ? L"https://civitai.com/search/models?query=" + utf8_to_wide(url_encode_utf8(build_clean_hf_query(st->model)))
                : st->hf_result.civit_search_url;
            ShellExecuteW(hwnd, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        }
        else if (id == IDC_DET_BTN_REVEAL) {
            reveal_file_in_explorer(st->model.full_path);
        }
        return 0;
    }
    case WM_DESTROY: {
        if (st) {
            st->alive->store(false);
            delete st;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        }
        return 0;
    }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void open_model_details(const ModelEntry& m) {
    static bool registered = false;
    const wchar_t kDetClass[] = L"ComfyCleanerModelDetailsClass";
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = DetailsWndProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hIcon = g_app.app_icon;
        wc.hIconSm = g_app.app_icon;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = g_app.brush_bg_main;
        wc.lpszClassName = kDetClass;
        RegisterClassExW(&wc);
        registered = true;
    }

    auto* st = new DetailsWindowState();
    st->model = m;
    st->total_workflows = g_app.workflow_count;

    std::wstring title = L"ComfyCleaner — " + m.name_w;
    HWND dwnd = CreateWindowExW(
        WS_EX_DLGMODALFRAME, kDetClass, title.c_str(),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME,
        CW_USEDEFAULT, CW_USEDEFAULT, 740, 520,
        g_app.hwnd, nullptr, GetModuleHandleW(nullptr), st);

    if (dwnd) {
        ShowWindow(dwnd, SW_SHOW);
        UpdateWindow(dwnd);
    }
    else {
        delete st;
    }
}

// -----------------------------------------------------------------------------
// Application Settings Window (Theme & Language, modeled cleanly on reference)
// -----------------------------------------------------------------------------

static void apply_theme_and_language(bool redraw_ui);

struct CustomDropdownState {
    std::vector<std::wstring> items;
    int selected_idx = 0;
    int hover_idx = -1;
    int chosen_idx = -1;
    bool finished = false;
    int item_h = 36;
    int pad = 6;
};

static LRESULT CALLBACK CustomDropdownWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* ds = reinterpret_cast<CustomDropdownState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
    case WM_NCCREATE: {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
        return TRUE;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc{};
        GetClientRect(hwnd, &rc);
        if (ds) {
            Gdiplus::Graphics g(hdc);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

            Gdiplus::SolidBrush clear_br(gp_col(g_theme.BgSurface));
            g.FillRectangle(&clear_br, 0, 0, rc.right, rc.bottom);

            Gdiplus::RectF outer(0.5f, 0.5f, static_cast<float>(rc.right) - 1.5f, static_cast<float>(rc.bottom) - 1.5f);
            Gdiplus::GraphicsPath p_out;
            add_round_rect_path(p_out, outer, 10.0f);
            Gdiplus::SolidBrush fill_br(gp_col(g_theme.BgElevated));
            Gdiplus::Pen border_pen(gp_col(g_theme.BorderHover), 1.2f);
            g.FillPath(&fill_br, &p_out);
            g.DrawPath(&border_pen, &p_out);

            SetBkMode(hdc, TRANSPARENT);
            HGDIOBJ of = SelectObject(hdc, g_app.font_ui);

            for (int i = 0; i < static_cast<int>(ds->items.size()); ++i) {
                int y = ds->pad + i * ds->item_h;
                bool active = (i == ds->hover_idx || (ds->hover_idx < 0 && i == ds->selected_idx));
                if (active) {
                    Gdiplus::RectF item_r(
                        static_cast<float>(ds->pad),
                        static_cast<float>(y),
                        static_cast<float>(rc.right - ds->pad * 2),
                        static_cast<float>(ds->item_h));
                    Gdiplus::GraphicsPath p_it;
                    add_round_rect_path(p_it, item_r, 7.0f);
                    Gdiplus::SolidBrush it_br(gp_col(i == ds->hover_idx ? g_theme.TabActiveBg : g_theme.BgHover));
                    g.FillPath(&it_br, &p_it);
                }

                RECT trc{ ds->pad + 12, y, rc.right - ds->pad - 28, y + ds->item_h };
                SetTextColor(hdc, (i == ds->selected_idx) ? g_theme.TextPrimary : g_theme.TextSecondary);
                DrawTextW(hdc, ds->items[static_cast<size_t>(i)].c_str(), -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

                if (i == ds->selected_idx) {
                    Gdiplus::Pen ck(gp_col(g_theme.AccentSoft), 2.0f);
                    ck.SetStartCap(Gdiplus::LineCapRound);
                    ck.SetEndCap(Gdiplus::LineCapRound);
                    ck.SetLineJoin(Gdiplus::LineJoinRound);
                    int cx = rc.right - ds->pad - 16;
                    int cy = y + ds->item_h / 2;
                    Gdiplus::PointF pts[3] = {
                        Gdiplus::PointF(static_cast<float>(cx - 4), static_cast<float>(cy)),
                        Gdiplus::PointF(static_cast<float>(cx - 1), static_cast<float>(cy + 4)),
                        Gdiplus::PointF(static_cast<float>(cx + 5), static_cast<float>(cy - 3))
                    };
                    g.DrawLines(&ck, pts, 3);
                }
            }
            SelectObject(hdc, of);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_MOUSEMOVE: {
        if (!ds) break;
        int my = static_cast<short>(HIWORD(lParam));
        int idx = (my - ds->pad) / ds->item_h;
        if (my < ds->pad || idx < 0 || idx >= static_cast<int>(ds->items.size())) idx = -1;
        if (idx != ds->hover_idx) {
            ds->hover_idx = idx;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hwnd, 0 };
        TrackMouseEvent(&tme);
        return 0;
    }
    case WM_MOUSELEAVE: {
        if (ds && ds->hover_idx != -1) {
            ds->hover_idx = -1;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    }
    case WM_LBUTTONDOWN: {
        if (!ds) break;
        POINT pt{ static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)) };
        RECT rc{};
        GetClientRect(hwnd, &rc);
        if (!PtInRect(&rc, pt)) {
            ds->finished = true;
            return 0;
        }
        int idx = (pt.y - ds->pad) / ds->item_h;
        if (pt.y >= ds->pad && idx >= 0 && idx < static_cast<int>(ds->items.size())) {
            ds->chosen_idx = idx;
        }
        ds->finished = true;
        return 0;
    }
    case WM_KEYDOWN: {
        if (!ds) break;
        if (wParam == VK_ESCAPE) {
            ds->finished = true;
        }
        else if (wParam == VK_RETURN && ds->hover_idx >= 0) {
            ds->chosen_idx = ds->hover_idx;
            ds->finished = true;
        }
        return 0;
    }
    case WM_ACTIVATE: {
        if (ds && LOWORD(wParam) == WA_INACTIVE) {
            ds->finished = true;
        }
        return 0;
    }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static int show_custom_dropdown(HWND owner, HWND anchor, const std::vector<std::wstring>& items, int current_idx) {
    static bool reg = false;
    const wchar_t kDropClass[] = L"ComfyCleanerDropdownPopupClass";
    if (!reg) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = CustomDropdownWndProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hCursor = LoadCursorW(nullptr, IDC_HAND);
        wc.lpszClassName = kDropClass;
        RegisterClassExW(&wc);
        reg = true;
    }

    RECT br{};
    GetWindowRect(anchor, &br);

    CustomDropdownState ds;
    ds.items = items;
    ds.selected_idx = current_idx;
    ds.hover_idx = current_idx;

    int w = br.right - br.left;
    int h = ds.pad * 2 + static_cast<int>(items.size()) * ds.item_h;

    HWND pop = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        kDropClass, L"",
        WS_POPUP,
        br.left, br.bottom + 4, w, h,
        owner, nullptr, GetModuleHandleW(nullptr), &ds);

    if (!pop) return -1;

    HRGN rgn = CreateRoundRectRgn(0, 0, w + 1, h + 1, 18, 18);
    SetWindowRgn(pop, rgn, TRUE);

    ShowWindow(pop, SW_SHOW);
    SetFocus(pop);
    SetCapture(pop);

    MSG msg{};
    while (!ds.finished && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_LBUTTONDOWN || msg.message == WM_RBUTTONDOWN || msg.message == WM_NCLBUTTONDOWN) {
            if (msg.hwnd != pop) {
                ds.finished = true;
                break;
            }
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (GetCapture() == pop) ReleaseCapture();
    DestroyWindow(pop);
    return ds.chosen_idx;
}

struct SettingsWindowState {
    HWND btn_theme = nullptr;
    HWND btn_lang = nullptr;
    HWND btn_save = nullptr;
    HWND hover_hwnd = nullptr;
};

static std::wstring theme_pref_label(ThemePref pref) {
    switch (pref) {
    case ThemePref::Dark:  return tr(L"Тёмная", L"Dark");
    case ThemePref::Light: return tr(L"Светлая", L"Light");
    default:               return tr(L"Тема устройства (авто)", L"System theme (auto)");
    }
}

static std::wstring lang_pref_label(LangPref pref) {
    switch (pref) {
    case LangPref::Ru: return L"Русский";
    case LangPref::En: return L"English";
    default:           return tr(L"Язык устройства (авто)", L"Device language (auto)");
    }
}

static void draw_dropdown_chevron(HDC hdc, int cx, int cy, COLORREF col) {
    Gdiplus::Graphics g(hdc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    Gdiplus::Pen pen(gp_col(col), 1.8f);
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    Gdiplus::PointF pts[3] = {
        Gdiplus::PointF(static_cast<float>(cx - 4), static_cast<float>(cy - 2)),
        Gdiplus::PointF(static_cast<float>(cx),     static_cast<float>(cy + 3)),
        Gdiplus::PointF(static_cast<float>(cx + 4), static_cast<float>(cy - 2))
    };
    g.DrawLines(&pen, pts, 3);
}

static LRESULT CALLBACK SettingsWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<SettingsWindowState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
    case WM_CREATE: {
        BOOL dark = g_theme.is_dark ? TRUE : FALSE;
        DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
        if (g_app.app_icon) {
            SendMessageW(hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(g_app.app_icon));
            SendMessageW(hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(g_app.app_icon));
        }

        st = new SettingsWindowState();
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
        g_app.settings_hwnd = hwnd;

        auto make_btn = [&](LPCWSTR txt, int id) {
            HWND h = CreateWindowExW(0, L"BUTTON", txt, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                0, 0, 100, 42, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                GetModuleHandleW(nullptr), nullptr);
            SendMessageW(h, WM_SETFONT, reinterpret_cast<WPARAM>(g_app.font_ui), TRUE);
            return h;
        };

        st->btn_theme = make_btn(theme_pref_label(g_app.theme_pref).c_str(), IDC_SET_THEME_BTN);
        st->btn_lang  = make_btn(lang_pref_label(g_app.lang_pref).c_str(), IDC_SET_LANG_BTN);
        st->btn_save  = make_btn(tr(L"Сохранить", L"Save"), IDC_SET_DONE);

        attach_hover_subclass(st->btn_theme, &st->hover_hwnd);
        attach_hover_subclass(st->btn_lang, &st->hover_hwnd);
        attach_hover_subclass(st->btn_save, &st->hover_hwnd);
        return 0;
    }
    case WM_SIZE: {
        if (!st) break;
        int w = LOWORD(lParam);
        int h = HIWORD(lParam);
        int pad = 24;
        MoveWindow(st->btn_theme, pad, 140, w - pad * 2, 42, TRUE);
        MoveWindow(st->btn_lang,  pad, 224, w - pad * 2, 42, TRUE);
        MoveWindow(st->btn_save,  w - pad - 130, h - pad - 40, 130, 40, TRUE);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc{};
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, g_app.brush_bg_surface);
        SetBkMode(hdc, TRANSPARENT);

        int pad = 24;
        int w = rc.right - rc.left;

        RECT rt_title{ pad, 22, w - pad, 52 };
        SetTextColor(hdc, g_theme.TextPrimary);
        HGDIOBJ of1 = SelectObject(hdc, g_app.font_heading);
        DrawTextW(hdc, tr(L"Настройки приложения", L"Application Settings"), -1, &rt_title, DT_LEFT | DT_SINGLELINE);
        SelectObject(hdc, of1);

        RECT rt_sub{ pad, 56, w - pad, 98 };
        SetTextColor(hdc, g_theme.TextSecondary);
        HGDIOBJ of2 = SelectObject(hdc, g_app.font_ui);
        DrawTextW(hdc,
            tr(L"Выберите тему оформления и язык интерфейса. По умолчанию используются параметры Windows.",
               L"Choose appearance theme and interface language. Windows settings are used by default."),
            -1, &rt_sub, DT_LEFT | DT_WORDBREAK);

        RECT rt_lbl1{ pad, 114, w - pad, 136 };
        SetTextColor(hdc, g_theme.TextPrimary);
        SelectObject(hdc, g_app.font_bold);
        DrawTextW(hdc, tr(L"Тема оформления", L"Theme"), -1, &rt_lbl1, DT_LEFT | DT_SINGLELINE);

        RECT rt_lbl2{ pad, 198, w - pad, 220 };
        DrawTextW(hdc, tr(L"Язык интерфейса", L"Interface language"), -1, &rt_lbl2, DT_LEFT | DT_SINGLELINE);
        SelectObject(hdc, of2);

        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DRAWITEM: {
        auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
        if (!dis || dis->CtlType != ODT_BUTTON) break;

        int id = static_cast<int>(dis->CtlID);
        bool hovered = (st && st->hover_hwnd == dis->hwndItem);
        bool pressed = (dis->itemState & ODS_SELECTED) != 0;

        FillRect(dis->hDC, &dis->rcItem, g_app.brush_bg_surface);
        RECT r = dis->rcItem;
        if (pressed) OffsetRect(&r, 0, 1);

        if (id == IDC_SET_DONE) {
            COLORREF fill = hovered ? g_theme.AccentHover : g_theme.Accent;
            COLORREF border = hovered ? g_theme.AccentSoft : g_theme.Accent;
            draw_round_rect_aa(dis->hDC, r, 10.0f, fill, border);

            wchar_t txt[64]{};
            GetWindowTextW(dis->hwndItem, txt, 64);
            SetBkMode(dis->hDC, TRANSPARENT);
            SetTextColor(dis->hDC, RGB(255, 255, 255));
            HGDIOBJ of = SelectObject(dis->hDC, g_app.font_bold);
            DrawTextW(dis->hDC, txt, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dis->hDC, of);
        }
        else {
            COLORREF fill = hovered ? g_theme.BgHover : g_theme.BgInput;
            COLORREF border = hovered ? g_theme.BorderFocus : g_theme.BorderSubtle;
            draw_round_rect_aa(dis->hDC, r, 10.0f, fill, border, 1.2f);

            wchar_t txt[128]{};
            GetWindowTextW(dis->hwndItem, txt, 128);
            RECT trc{ r.left + 14, r.top, r.right - 36, r.bottom };
            SetBkMode(dis->hDC, TRANSPARENT);
            SetTextColor(dis->hDC, g_theme.TextPrimary);
            HGDIOBJ of = SelectObject(dis->hDC, g_app.font_ui);
            DrawTextW(dis->hDC, txt, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            SelectObject(dis->hDC, of);

            draw_dropdown_chevron(dis->hDC, r.right - 18, (r.top + r.bottom) / 2, g_theme.AccentSoft);
        }
        return TRUE;
    }
    case WM_COMMAND: {
        if (!st) break;
        int id = LOWORD(wParam);
        if (id == IDC_SET_DONE) {
            save_settings();
            DestroyWindow(hwnd);
            return 0;
        }
        if (id == IDC_SET_THEME_BTN) {
            std::vector<std::wstring> opts = {
                tr(L"Тема устройства (авто)", L"System theme (auto)"),
                tr(L"Светлая", L"Light"),
                tr(L"Тёмная", L"Dark")
            };
            int cur_idx = (g_app.theme_pref == ThemePref::Light) ? 1 : (g_app.theme_pref == ThemePref::Dark ? 2 : 0);
            int picked = show_custom_dropdown(hwnd, st->btn_theme, opts, cur_idx);
            if (picked >= 0 && picked <= 2) {
                g_app.theme_pref = (picked == 1) ? ThemePref::Light : (picked == 2 ? ThemePref::Dark : ThemePref::Auto);
                apply_theme_and_language(true);
                save_settings();
                SetWindowTextW(st->btn_theme, theme_pref_label(g_app.theme_pref).c_str());
                InvalidateRect(st->btn_theme, nullptr, FALSE);
                InvalidateRect(st->btn_lang, nullptr, FALSE);
                InvalidateRect(st->btn_save, nullptr, FALSE);
                InvalidateRect(hwnd, nullptr, TRUE);
            }
        }
        else if (id == IDC_SET_LANG_BTN) {
            std::vector<std::wstring> opts = {
                tr(L"Язык устройства (авто)", L"Device language (auto)"),
                L"Русский",
                L"English"
            };
            int cur_idx = (g_app.lang_pref == LangPref::Ru) ? 1 : (g_app.lang_pref == LangPref::En ? 2 : 0);
            int picked = show_custom_dropdown(hwnd, st->btn_lang, opts, cur_idx);
            if (picked >= 0 && picked <= 2) {
                g_app.lang_pref = (picked == 1) ? LangPref::Ru : (picked == 2 ? LangPref::En : LangPref::Auto);
                apply_theme_and_language(true);
                save_settings();
                SetWindowTextW(hwnd, tr(L"Настройки — ComfyCleaner", L"Settings — ComfyCleaner"));
                SetWindowTextW(st->btn_theme, theme_pref_label(g_app.theme_pref).c_str());
                SetWindowTextW(st->btn_lang, lang_pref_label(g_app.lang_pref).c_str());
                SetWindowTextW(st->btn_save, tr(L"Сохранить", L"Save"));
                InvalidateRect(st->btn_theme, nullptr, FALSE);
                InvalidateRect(st->btn_lang, nullptr, FALSE);
                InvalidateRect(st->btn_save, nullptr, FALSE);
                InvalidateRect(hwnd, nullptr, TRUE);
            }
        }
        return 0;
    }
    case WM_DESTROY: {
        g_app.settings_hwnd = nullptr;
        delete st;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return 0;
    }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void open_settings_dialog() {
    if (g_app.settings_hwnd && IsWindow(g_app.settings_hwnd)) {
        SetForegroundWindow(g_app.settings_hwnd);
        return;
    }

    static bool registered = false;
    const wchar_t kSetClass[] = L"ComfyCleanerSettingsClass";
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = SettingsWndProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hIcon = g_app.app_icon;
        wc.hIconSm = g_app.app_icon;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = g_app.brush_bg_surface;
        wc.lpszClassName = kSetClass;
        RegisterClassExW(&wc);
        registered = true;
    }

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
    DWORD ex_style = WS_EX_DLGMODALFRAME;
    RECT wr{ 0, 0, 456, 352 };
    AdjustWindowRectEx(&wr, style, FALSE, ex_style);

    int w = wr.right - wr.left;
    int h = wr.bottom - wr.top;

    RECT parent_rc{};
    GetWindowRect(g_app.hwnd, &parent_rc);
    int x = (parent_rc.left + parent_rc.right - w) / 2;
    int y = (parent_rc.top + parent_rc.bottom - h) / 2;

    HWND swnd = CreateWindowExW(
        ex_style, kSetClass, tr(L"Настройки — ComfyCleaner", L"Settings — ComfyCleaner"),
        style,
        x, y, w, h,
        g_app.hwnd, nullptr, GetModuleHandleW(nullptr), nullptr);

    if (swnd) {
        ShowWindow(swnd, SW_SHOW);
        UpdateWindow(swnd);
    }
}

// -----------------------------------------------------------------------------
// Actions: Browse, Scan, Select, Recycle Bin & Permanent Delete
// -----------------------------------------------------------------------------

static void browse_folder() {
    IFileDialog* pfd = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pfd));
    if (SUCCEEDED(hr) && pfd) {
        DWORD opts = 0;
        if (SUCCEEDED(pfd->GetOptions(&opts))) {
            pfd->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
        }
        pfd->SetTitle(tr(L"Выберите папку ComfyUI", L"Select ComfyUI folder"));

        wchar_t cur_buf[MAX_PATH]{};
        GetWindowTextW(g_app.edit_path, cur_buf, MAX_PATH);
        if (cur_buf[0] != L'\0') {
            IShellItem* init_item = nullptr;
            if (SUCCEEDED(SHCreateItemFromParsingName(cur_buf, nullptr, IID_PPV_ARGS(&init_item))) && init_item) {
                pfd->SetFolder(init_item);
                init_item->Release();
            }
        }

        if (SUCCEEDED(pfd->Show(g_app.hwnd))) {
            IShellItem* psi = nullptr;
            if (SUCCEEDED(pfd->GetResult(&psi)) && psi) {
                PWSTR path_str = nullptr;
                if (SUCCEEDED(psi->GetDisplayName(SIGDN_FILESYSPATH, &path_str)) && path_str) {
                    SetWindowTextW(g_app.edit_path, path_str);
                    g_app.saved_path_w = path_str;
                    save_settings();
                    CoTaskMemFree(path_str);
                }
                psi->Release();
            }
        }
        pfd->Release();
    }
}

static void run_scan() {
    wchar_t path_buf[MAX_PATH * 2]{};
    GetWindowTextW(g_app.edit_path, path_buf, static_cast<int>(std::size(path_buf)));

    std::wstring raw_path(path_buf);
    while (!raw_path.empty() && (raw_path.front() == L' ' || raw_path.front() == L'"')) raw_path.erase(raw_path.begin());
    while (!raw_path.empty() && (raw_path.back() == L' ' || raw_path.back() == L'"')) raw_path.pop_back();

    if (raw_path.empty()) {
        MessageBoxW(g_app.hwnd, tr(L"Укажите путь к папке ComfyUI.", L"Please specify the ComfyUI folder path."), L"ComfyCleaner", MB_ICONWARNING);
        return;
    }

    fs::path comfy_dir(raw_path);
    std::error_code ec;
    if (!fs::exists(comfy_dir, ec) || !fs::is_directory(comfy_dir, ec)) {
        MessageBoxW(g_app.hwnd, tr(L"Указанная папка ComfyUI не найдена.", L"The specified ComfyUI folder was not found."), L"ComfyCleaner", MB_ICONERROR);
        return;
    }

    g_app.saved_path_w = raw_path;
    save_settings();

    fs::path models_dir = comfy_dir / L"models";
    fs::path user_dir = comfy_dir / L"user";

    bool has_models_dir = fs::exists(models_dir, ec) && fs::is_directory(models_dir, ec);
    bool has_user_dir = fs::exists(user_dir, ec) && fs::is_directory(user_dir, ec);
    g_app.has_scanned = true;

    if (!has_models_dir) {
        g_app.all_models.clear();
        g_app.workflow_count = 0;
        g_app.total_models_count = g_app.used_models_count = g_app.unused_models_count = 0;
        g_app.total_bytes = g_app.used_bytes = g_app.unused_bytes = 0;
        update_tab_and_toggle_labels();
        rebuild_display_rows();
        InvalidateRect(g_app.hwnd, &g_app.rc_summary_strip, TRUE);
        MessageBoxW(g_app.hwnd,
            tr(L"В папке ComfyUI отсутствует подпапка 'models'.", L"The 'models' subfolder was not found inside the ComfyUI directory."),
            L"ComfyCleaner", MB_ICONERROR);
        return;
    }

    auto workflows = collect_workflow_files(comfy_dir, has_user_dir);
    g_app.workflow_count = workflows.size();

    struct WfTokens {
        std::wstring wf_rel_w;
        std::vector<std::string> tokens;
    };
    std::vector<WfTokens> wf_list;
    wf_list.reserve(workflows.size());

    for (const auto& wf : workflows) {
        std::string content = read_file_bytes(wf);
        if (content.empty()) continue;

        std::vector<std::string> strings;
        JsonStringExtractor extractor(content);
        extractor.extract_all_strings(strings);
        for (auto& s : strings) {
            s = to_lower_ascii(normalize_slashes(std::move(s)));
        }
        std::sort(strings.begin(), strings.end());
        strings.erase(std::unique(strings.begin(), strings.end()), strings.end());

        fs::path rel_wf = fs::relative(wf, comfy_dir, ec);
        wf_list.push_back({ ec ? wf.filename().wstring() : rel_wf.generic_wstring(), std::move(strings) });
        if (ec) ec.clear();
    }

    g_app.all_models = scan_models_dir(models_dir);
    g_app.total_models_count = 0;
    g_app.used_models_count = 0;
    g_app.unused_models_count = 0;
    g_app.total_bytes = 0;
    g_app.used_bytes = 0;
    g_app.unused_bytes = 0;

    for (auto& m : g_app.all_models) {
        if (!m.is_cache_or_meta) {
            std::string parent_repo;
            std::string sub_utf8 = to_lower_ascii(wide_to_utf8(m.sub_path_w));
            auto sl = sub_utf8.find('/');
            if (sl != std::string::npos) parent_repo = sub_utf8.substr(0, sl);

            for (const auto& wf : wf_list) {
                bool matched = false;
                for (const auto& t : wf.tokens) {
                    if (t.empty()) continue;
                    if (t == m.filename_lower || t == m.rel_lower ||
                        t.find(m.rel_lower) != std::string::npos ||
                        (m.filename_lower.size() > 5 && t.find(m.filename_lower) != std::string::npos) ||
                        (parent_repo.size() > 3 && t.find(parent_repo) != std::string::npos)) {
                        matched = true;
                        break;
                    }
                }
                if (matched) {
                    m.used_in_workflows.push_back(wf.wf_rel_w);
                }
            }
        }

        m.used = !m.used_in_workflows.empty();
        // Неиспользуемые выделяем сразу, а используемые оставляем снятыми по умолчанию для безопасности
        m.selected_for_delete = !m.used && !m.is_cache_or_meta;
        if (m.is_cache_or_meta) continue;

        ++g_app.total_models_count;
        g_app.total_bytes += m.size_bytes;
        if (m.used) {
            ++g_app.used_models_count;
            g_app.used_bytes += m.size_bytes;
        }
        else {
            ++g_app.unused_models_count;
            g_app.unused_bytes += m.size_bytes;
        }
    }

    g_app.collapsed_folders.clear();
    update_tab_and_toggle_labels();
    rebuild_display_rows();
    InvalidateRect(g_app.hwnd, &g_app.rc_summary_strip, TRUE);
}

static void set_all_visible_checks(bool checked) {
    bool show_used = (g_app.active_tab == ActiveTab::Used);
    for (const auto& r : g_app.display_rows) {
        if (r.kind == RowKind::ModelItem) {
            auto& m = g_app.all_models[r.model_index];
            if (m.used == show_used) m.selected_for_delete = checked;
        }
    }
    rebuild_display_rows();
}

static bool move_file_to_recycle_bin(const fs::path& p) {
    fs::path pref = p;
    pref.make_preferred();
    std::wstring w = pref.wstring();
    if (w.empty()) return false;
    w.push_back(L'\0'); // double-null terminated for SHFileOperationW

    SHFILEOPSTRUCTW op{};
    op.hwnd = g_app.hwnd;
    op.wFunc = FO_DELETE;
    op.pFrom = w.c_str();
    op.fFlags = FOF_ALLOWUNDO | FOF_NOCONFIRMATION | FOF_SILENT | FOF_NOERRORUI;
    int res = SHFileOperationW(&op);
    return (res == 0 && !op.fAnyOperationsAborted);
}

static void delete_selected_models(bool move_to_trash) {
    bool show_used = (g_app.active_tab == ActiveTab::Used);
    size_t target_count = 0;
    uintmax_t target_bytes = 0;
    for (const auto& m : g_app.all_models) {
        if (m.used == show_used && m.selected_for_delete) {
            if (g_app.hide_cache && m.is_cache_or_meta) continue;
            ++target_count;
            target_bytes += m.size_bytes;
        }
    }
    if (target_count == 0) return;

    std::wostringstream msg;
    if (show_used) {
        msg << tr(L"ВНИМАНИЕ: выбранные модели используются в воркфлоу!\n\n",
                  L"WARNING: the selected models are currently used in workflows!\n\n");
    }

    if (move_to_trash) {
        msg << tr(L"Переместить выбранные модели (", L"Move selected models (")
            << target_count << tr(L" шт., ", L" files, ")
            << format_size_w(target_bytes) << tr(L") в Корзину Windows?\n\n", L") to the Windows Recycle Bin?\n\n")
            << tr(L"Если понадобится, вы сможете восстановить их из Корзины.",
                  L"You can restore them from the Recycle Bin if needed.");
        if (MessageBoxW(g_app.hwnd, msg.str().c_str(), tr(L"Удаление в корзину", L"Move to Recycle Bin"), MB_YESNO | (show_used ? MB_ICONWARNING : MB_ICONQUESTION)) != IDYES) {
            return;
        }
    }
    else {
        msg << tr(L"ВНИМАНИЕ: удалить выбранные модели (", L"WARNING: permanently delete selected models (")
            << target_count << tr(L" шт., ", L" files, ")
            << format_size_w(target_bytes) << tr(L") НАВСЕГДА?\n\n", L") FOREVER?\n\n")
            << tr(L"Файлы будут удалены с диска без возможности восстановления.",
                  L"Files will be permanently erased from disk and cannot be recovered.");
        if (MessageBoxW(g_app.hwnd, msg.str().c_str(), tr(L"Безвозвратное удаление", L"Permanent Deletion"), MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES) {
            return;
        }
    }

    size_t deleted = 0;
    uintmax_t freed = 0;
    std::vector<ModelEntry> remaining;
    remaining.reserve(g_app.all_models.size());

    for (auto& m : g_app.all_models) {
        bool target = (m.used == show_used) && m.selected_for_delete && !(g_app.hide_cache && m.is_cache_or_meta);
        if (target) {
            bool ok = false;
            if (move_to_trash) {
                ok = move_file_to_recycle_bin(m.full_path);
            }
            else {
                std::error_code del_ec;
                ok = fs::remove(m.full_path, del_ec) && !del_ec;
            }
            if (ok) {
                ++deleted;
                freed += m.size_bytes;
                continue;
            }
        }
        remaining.push_back(std::move(m));
    }

    g_app.all_models = std::move(remaining);
    g_app.total_models_count = g_app.used_models_count = g_app.unused_models_count = 0;
    g_app.total_bytes = g_app.used_bytes = g_app.unused_bytes = 0;
    for (const auto& m : g_app.all_models) {
        if (m.is_cache_or_meta) continue;
        ++g_app.total_models_count;
        g_app.total_bytes += m.size_bytes;
        if (m.used) {
            ++g_app.used_models_count;
            g_app.used_bytes += m.size_bytes;
        }
        else {
            ++g_app.unused_models_count;
            g_app.unused_bytes += m.size_bytes;
        }
    }

    update_tab_and_toggle_labels();
    rebuild_display_rows();
    InvalidateRect(g_app.hwnd, &g_app.rc_summary_strip, TRUE);

    std::wostringstream done_msg;
    done_msg << (move_to_trash ? tr(L"Перемещено в корзину: ", L"Moved to Recycle Bin: ") : tr(L"Удалено навсегда: ", L"Deleted permanently: "))
             << deleted << tr(L" файл(ов)\nОсвобождено места: ", L" file(s)\nSpace freed: ") << format_size_w(freed);
    MessageBoxW(g_app.hwnd, done_msg.str().c_str(), tr(L"ComfyCleaner — Готово", L"ComfyCleaner — Done"), MB_ICONINFORMATION);
}

// -----------------------------------------------------------------------------
// Anti-Aliased GDI+ Vector Drawing
// -----------------------------------------------------------------------------

static void draw_checkbox_aa(HDC hdc, int cx, int cy, int state /* 0=off, 1=on, 2=mixed */) {
    Gdiplus::Graphics g(hdc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

    const float sz = 18.0f;
    Gdiplus::RectF box(
        static_cast<float>(cx) - sz * 0.5f,
        static_cast<float>(cy) - sz * 0.5f,
        sz, sz);

    Gdiplus::GraphicsPath path;
    add_round_rect_path(path, box, 4.5f);

    COLORREF fill = (state != 0) ? g_theme.Accent : g_theme.BgInput;
    COLORREF border = (state != 0) ? g_theme.AccentHover : g_theme.BorderHover;
    Gdiplus::SolidBrush br(gp_col(fill));
    Gdiplus::Pen pen(gp_col(border), 1.3f);
    g.FillPath(&br, &path);
    g.DrawPath(&pen, &path);

    if (state == 1) {
        Gdiplus::Pen check_pen(Gdiplus::Color(255, 255, 255, 255), 2.0f);
        check_pen.SetStartCap(Gdiplus::LineCapRound);
        check_pen.SetEndCap(Gdiplus::LineCapRound);
        check_pen.SetLineJoin(Gdiplus::LineJoinRound);
        Gdiplus::PointF pts[3] = {
            Gdiplus::PointF(box.X + 4.3f, box.Y + 9.2f),
            Gdiplus::PointF(box.X + 7.6f, box.Y + 12.6f),
            Gdiplus::PointF(box.X + 13.7f, box.Y + 5.6f)
        };
        g.DrawLines(&check_pen, pts, 3);
    }
    else if (state == 2) {
        Gdiplus::Pen dash_pen(Gdiplus::Color(255, 255, 255, 255), 2.0f);
        dash_pen.SetStartCap(Gdiplus::LineCapRound);
        dash_pen.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&dash_pen,
            Gdiplus::PointF(box.X + 4.5f, box.Y + sz * 0.5f),
            Gdiplus::PointF(box.X + sz - 4.5f, box.Y + sz * 0.5f));
    }
}

static void draw_folder_icon_aa(HDC hdc, int x, int cy, COLORREF col) {
    Gdiplus::Graphics g(hdc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    Gdiplus::SolidBrush br(gp_col(col));
    Gdiplus::PointF pts[6] = {
        Gdiplus::PointF(static_cast<float>(x),      static_cast<float>(cy - 5)),
        Gdiplus::PointF(static_cast<float>(x + 5),  static_cast<float>(cy - 5)),
        Gdiplus::PointF(static_cast<float>(x + 7),  static_cast<float>(cy - 3)),
        Gdiplus::PointF(static_cast<float>(x + 14), static_cast<float>(cy - 3)),
        Gdiplus::PointF(static_cast<float>(x + 14), static_cast<float>(cy + 5)),
        Gdiplus::PointF(static_cast<float>(x),      static_cast<float>(cy + 5))
    };
    g.FillPolygon(&br, pts, 6);
}

static void draw_chevron_aa(HDC hdc, int cx, int cy, bool collapsed) {
    Gdiplus::Graphics g(hdc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    Gdiplus::Pen pen(gp_col(g_theme.TextSecondary), 1.8f);
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    if (collapsed) {
        Gdiplus::PointF pts[3] = {
            Gdiplus::PointF(static_cast<float>(cx - 2), static_cast<float>(cy - 4)),
            Gdiplus::PointF(static_cast<float>(cx + 3), static_cast<float>(cy)),
            Gdiplus::PointF(static_cast<float>(cx - 2), static_cast<float>(cy + 4))
        };
        g.DrawLines(&pen, pts, 3);
    }
    else {
        Gdiplus::PointF pts[3] = {
            Gdiplus::PointF(static_cast<float>(cx - 4), static_cast<float>(cy - 2)),
            Gdiplus::PointF(static_cast<float>(cx),     static_cast<float>(cy + 3)),
            Gdiplus::PointF(static_cast<float>(cx + 4), static_cast<float>(cy - 2))
        };
        g.DrawLines(&pen, pts, 3);
    }
}

static void draw_gear_icon_aa(HDC hdc, int cx, int cy, COLORREF col, COLORREF bg_col) {
    Gdiplus::Graphics g(hdc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

    Gdiplus::Pen pen(gp_col(col), 2.0f);
    for (int i = 0; i < 8; ++i) {
        double ang = i * 3.14159265 / 4.0;
        float x1 = static_cast<float>(cx) + static_cast<float>(std::cos(ang) * 5.2);
        float y1 = static_cast<float>(cy) + static_cast<float>(std::sin(ang) * 5.2);
        float x2 = static_cast<float>(cx) + static_cast<float>(std::cos(ang) * 8.2);
        float y2 = static_cast<float>(cy) + static_cast<float>(std::sin(ang) * 8.2);
        g.DrawLine(&pen, x1, y1, x2, y2);
    }
    Gdiplus::SolidBrush fill_ring(gp_col(col));
    g.FillEllipse(&fill_ring, static_cast<float>(cx - 6), static_cast<float>(cy - 6), 12.0f, 12.0f);
    Gdiplus::SolidBrush hole(gp_col(bg_col));
    g.FillEllipse(&hole, static_cast<float>(cx - 2.6f), static_cast<float>(cy - 2.6f), 5.2f, 5.2f);
}

static void draw_workflow_folder_icon_aa(HDC hdc, int cx, int cy, COLORREF col) {
    Gdiplus::Graphics g(hdc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    Gdiplus::Pen pen(gp_col(col), 1.6f);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    Gdiplus::RectF r(static_cast<float>(cx - 7), static_cast<float>(cy - 8), 14.0f, 16.0f);
    Gdiplus::GraphicsPath p;
    add_round_rect_path(p, r, 2.5f);
    g.DrawPath(&pen, &p);

    Gdiplus::SolidBrush node_br(gp_col(g_theme.AccentSoft));
    g.FillEllipse(&node_br, static_cast<float>(cx - 4.5f), static_cast<float>(cy - 4.0f), 4.0f, 4.0f);
    g.FillEllipse(&node_br, static_cast<float>(cx + 0.5f), static_cast<float>(cy + 1.0f), 4.0f, 4.0f);
    g.DrawLine(&pen, static_cast<float>(cx - 1.5f), static_cast<float>(cy - 2.0f),
        static_cast<float>(cx + 2.0f), static_cast<float>(cy + 2.5f));
}

static void draw_styled_button(const DRAWITEMSTRUCT* dis) {
    int id = static_cast<int>(dis->CtlID);
    bool disabled = (dis->itemState & ODS_DISABLED) != 0;
    bool pressed = (dis->itemState & ODS_SELECTED) != 0;
    bool hovered = (g_app.hover_hwnd == dis->hwndItem) && !disabled;

    bool is_tab = (id == IDC_TAB_UNUSED || id == IDC_TAB_USED);
    bool tab_active = (id == IDC_TAB_UNUSED && g_app.active_tab == ActiveTab::Unused) ||
                      (id == IDC_TAB_USED && g_app.active_tab == ActiveTab::Used);

    bool is_toggle_on = (id == IDC_BTN_GROUP && g_app.group_by_folder) ||
                        (id == IDC_BTN_HIDE_CACHE && g_app.hide_cache);

    bool is_primary = (id == IDC_BTN_SCAN || id == IDC_BTN_DELETE_TRASH);
    bool is_danger = (id == IDC_BTN_DELETE_PERM);
    bool is_icon_btn = (id == IDC_BTN_SETTINGS || id == IDC_BTN_OPEN_WF || id == IDC_BTN_OPEN_MODELS);

    COLORREF fill = g_theme.BgElevated;
    COLORREF border = g_theme.BorderSubtle;
    COLORREF text_col = disabled ? g_theme.TextMuted : g_theme.TextPrimary;
    float border_w = 1.0f;

    if (is_primary) {
        fill = disabled ? g_theme.BtnDisabledBg : (hovered ? g_theme.AccentHover : g_theme.Accent);
        border = disabled ? g_theme.BorderSubtle : (hovered ? g_theme.AccentSoft : g_theme.Accent);
        text_col = disabled ? g_theme.TextMuted : RGB(255, 255, 255);
    }
    else if (is_danger) {
        fill = disabled ? g_theme.BtnDisabledBg : (hovered ? g_theme.DangerHover : g_theme.DangerSurface);
        border = disabled ? g_theme.BorderSubtle : (hovered ? RGB(239, 68, 68) : g_theme.DangerBorder);
        text_col = disabled ? g_theme.TextMuted : (hovered ? RGB(255, 255, 255) : g_theme.DangerText);
    }
    else if (is_tab) {
        if (tab_active) {
            fill = hovered ? g_theme.TabActiveHover : g_theme.TabActiveBg;
            border = g_theme.Accent;
            text_col = g_theme.TextPrimary;
            border_w = 1.5f;
        }
        else {
            fill = hovered ? g_theme.BgHover : g_theme.BgSurface;
            border = hovered ? g_theme.BorderHover : g_theme.BorderSubtle;
            text_col = hovered ? g_theme.TextPrimary : g_theme.TextSecondary;
        }
    }
    else if (is_toggle_on) {
        fill = hovered ? g_theme.TabActiveHover : g_theme.TabActiveBg;
        border = hovered ? g_theme.AccentSoft : g_theme.Accent;
        text_col = g_theme.AccentSoft;
    }
    else {
        fill = hovered ? g_theme.BgHover : g_theme.BgElevated;
        border = hovered ? g_theme.BorderFocus : g_theme.BorderSubtle;
    }

    RECT rc = dis->rcItem;
    FillRect(dis->hDC, &dis->rcItem, g_app.brush_bg_main);
    if (pressed && !disabled) OffsetRect(&rc, 0, 1);

    draw_round_rect_aa(dis->hDC, rc, is_icon_btn ? 9.0f : 8.0f, fill, border, border_w);

    if (id == IDC_BTN_SETTINGS) {
        int cx = (rc.left + rc.right) / 2;
        int cy = (rc.top + rc.bottom) / 2;
        draw_gear_icon_aa(dis->hDC, cx, cy, hovered ? RGB(255, 255, 255) : g_theme.TextPrimary, fill);
        return;
    }
    if (id == IDC_BTN_OPEN_WF) {
        int cx = (rc.left + rc.right) / 2;
        int cy = (rc.top + rc.bottom) / 2;
        draw_workflow_folder_icon_aa(dis->hDC, cx, cy, hovered ? RGB(255, 255, 255) : g_theme.TextPrimary);
        return;
    }
    if (id == IDC_BTN_OPEN_MODELS) {
        int cx = (rc.left + rc.right) / 2;
        int cy = (rc.top + rc.bottom) / 2;
        draw_folder_icon_aa(dis->hDC, cx - 7, cy, hovered ? g_theme.AccentHover : g_theme.AccentSoft);
        return;
    }

    wchar_t text[128]{};
    GetWindowTextW(dis->hwndItem, text, 128);
    SetBkMode(dis->hDC, TRANSPARENT);
    SetTextColor(dis->hDC, text_col);
    HGDIOBJ old_font = SelectObject(dis->hDC, g_app.font_bold);
    DrawTextW(dis->hDC, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dis->hDC, old_font);
}

static void draw_listview_item(const DRAWITEMSTRUCT* dis) {
    int idx = static_cast<int>(dis->itemID);
    if (idx < 0 || idx >= static_cast<int>(g_app.display_rows.size())) return;

    const auto& row = g_app.display_rows[static_cast<size_t>(idx)];
    bool selected_row = (dis->itemState & ODS_SELECTED) != 0;
    bool hovered_row = (g_app.hover_row == idx);

    SetBkMode(dis->hDC, TRANSPARENT);

    if (row.kind == RowKind::Spacer) {
        FillRect(dis->hDC, &dis->rcItem, g_app.brush_bg_main);
        return;
    }

    if (row.kind == RowKind::FolderHeader) {
        COLORREF grp_bg = hovered_row ? g_theme.GroupRowHover : g_theme.BgGroupRow;
        HBRUSH bg_br = CreateSolidBrush(grp_bg);
        FillRect(dis->hDC, &dis->rcItem, bg_br);
        DeleteObject(bg_br);

        HPEN top_pen = CreatePen(PS_SOLID, 1, g_theme.GroupBorder);
        HGDIOBJ op = SelectObject(dis->hDC, top_pen);
        MoveToEx(dis->hDC, dis->rcItem.left, dis->rcItem.top, nullptr);
        LineTo(dis->hDC, dis->rcItem.right, dis->rcItem.top);
        MoveToEx(dis->hDC, dis->rcItem.left, dis->rcItem.bottom - 1, nullptr);
        LineTo(dis->hDC, dis->rcItem.right, dis->rcItem.bottom - 1);
        SelectObject(dis->hDC, op);
        DeleteObject(top_pen);

        int cy = (dis->rcItem.top + dis->rcItem.bottom) / 2;
        int cur_x = dis->rcItem.left + 16;

        int cb_state = row.folder_all_selected ? 1 : (row.folder_some_selected ? 2 : 0);
        draw_checkbox_aa(dis->hDC, cur_x + 9, cy, cb_state);
        cur_x += 32;

        draw_chevron_aa(dis->hDC, cur_x + 4, cy, row.folder_collapsed);
        cur_x += 18;

        draw_folder_icon_aa(dis->hDC, cur_x, cy, g_theme.Accent);
        cur_x += 22;

        std::wostringstream title;
        title << row.folder_name << L"   (" << row.folder_item_count << L")";
        RECT txt_rc{ cur_x, dis->rcItem.top, dis->rcItem.right - 140, dis->rcItem.bottom };
        SetTextColor(dis->hDC, g_theme.TextPrimary);
        HGDIOBJ of = SelectObject(dis->hDC, g_app.font_bold);
        DrawTextW(dis->hDC, title.str().c_str(), -1, &txt_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

        std::wstring sz = format_size_w(row.folder_total_bytes);
        RECT sz_rc{ dis->rcItem.right - 135, dis->rcItem.top, dis->rcItem.right - 16, dis->rcItem.bottom };
        SetTextColor(dis->hDC, g_theme.AccentSoft);
        DrawTextW(dis->hDC, sz.c_str(), -1, &sz_rc, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        SelectObject(dis->hDC, of);
        return;
    }

    const auto& entry = g_app.all_models[row.model_index];
    COLORREF row_bg = selected_row
        ? g_theme.BgRowSel
        : (hovered_row ? g_theme.BgHover : ((idx % 2 == 0) ? g_theme.BgSurface : g_theme.BgRowAlt));
    HBRUSH bg_br = CreateSolidBrush(row_bg);
    FillRect(dis->hDC, &dis->rcItem, bg_br);
    DeleteObject(bg_br);

    HPEN line_pen = CreatePen(PS_SOLID, 1, g_theme.RowSeparator);
    HGDIOBJ old_pen = SelectObject(dis->hDC, line_pen);
    MoveToEx(dis->hDC, dis->rcItem.left, dis->rcItem.bottom - 1, nullptr);
    LineTo(dis->hDC, dis->rcItem.right, dis->rcItem.bottom - 1);
    SelectObject(dis->hDC, old_pen);
    DeleteObject(line_pen);

    HWND hdr = ListView_GetHeader(dis->hwndItem);
    int col_count = Header_GetItemCount(hdr);
    int x = dis->rcItem.left;
    int cy = (dis->rcItem.top + dis->rcItem.bottom) / 2;

    for (int col = 0; col < col_count; ++col) {
        HDITEMW hdi{};
        hdi.mask = HDI_WIDTH;
        Header_GetItem(hdr, col, &hdi);
        int w = hdi.cxy;
        RECT cell{ x, dis->rcItem.top, x + w, dis->rcItem.bottom };

        if (col == 0) {
            int cb_x = cell.left + (g_app.group_by_folder ? 30 : 24);
            draw_checkbox_aa(dis->hDC, cb_x, cy, entry.selected_for_delete ? 1 : 0);
            if (!g_app.group_by_folder) {
                RECT txt_rc{ cell.left + 46, cell.top, cell.right - 8, cell.bottom };
                SetTextColor(dis->hDC, g_theme.TextSecondary);
                HGDIOBJ old_f = SelectObject(dis->hDC, g_app.font_ui);
                DrawTextW(dis->hDC, entry.category_w.c_str(), -1, &txt_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                SelectObject(dis->hDC, old_f);
            }
        }
        else if (col == 1) {
            std::wstring label = entry.sub_path_w;
            if (!entry.arch_hint_w.empty() || !entry.precision_hint_w.empty()) {
                label += L"   (";
                if (!entry.arch_hint_w.empty()) label += entry.arch_hint_w;
                if (!entry.arch_hint_w.empty() && !entry.precision_hint_w.empty()) label += L" · ";
                if (!entry.precision_hint_w.empty()) label += entry.precision_hint_w;
                label += L")";
            }
            RECT txt_rc{ cell.left + 12, cell.top, cell.right - 12, cell.bottom };
            SetTextColor(dis->hDC, entry.is_cache_or_meta ? g_theme.TextMuted : g_theme.TextPrimary);
            HGDIOBJ old_f = SelectObject(dis->hDC, g_app.font_mono);
            DrawTextW(dis->hDC, label.c_str(), -1, &txt_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            SelectObject(dis->hDC, old_f);
        }
        else if (col == 2) {
            RECT txt_rc{ cell.left + 8, cell.top, cell.right - 8, cell.bottom };
            std::wstring info_txt;
            if (g_app.active_tab == ActiveTab::Used) {
                std::wostringstream wfs;
                wfs << entry.used_in_workflows.size() << tr(L" воркфлоу", L" workflow(s)");
                info_txt = wfs.str();
            }
            else {
                info_txt = entry.role_w;
            }
            SetTextColor(dis->hDC, g_theme.TextSecondary);
            HGDIOBJ old_f = SelectObject(dis->hDC, g_app.font_ui);
            DrawTextW(dis->hDC, info_txt.c_str(), -1, &txt_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            SelectObject(dis->hDC, old_f);
        }
        else if (col == 3) {
            bool btn_hover = hovered_row && (g_app.hover_col == 3);
            RECT btn_rc{ cell.left + 8, cell.top + 6, cell.right - 8, cell.bottom - 6 };
            COLORREF btn_fill = btn_hover ? g_theme.Accent : g_theme.BgElevated;
            COLORREF btn_border = btn_hover ? g_theme.AccentHover : g_theme.BorderSubtle;
            COLORREF btn_text = btn_hover ? RGB(255, 255, 255) : g_theme.TextPrimary;

            draw_round_rect_aa(dis->hDC, btn_rc, 6.0f, btn_fill, btn_border);
            SetTextColor(dis->hDC, btn_text);
            HGDIOBJ old_f = SelectObject(dis->hDC, g_app.font_small_bold);
            DrawTextW(dis->hDC, tr(L"Подробнее", L"Details"), -1, &btn_rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dis->hDC, old_f);
        }
        else if (col == 4) {
            std::wstring sz_str = format_size_w(entry.size_bytes);
            RECT txt_rc{ cell.left + 8, cell.top, cell.right - 16, cell.bottom };
            SetTextColor(dis->hDC, g_theme.TextPrimary);
            HGDIOBJ old_f = SelectObject(dis->hDC, g_app.font_mono);
            DrawTextW(dis->hDC, sz_str.c_str(), -1, &txt_rc, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dis->hDC, old_f);
        }

        x += w;
    }
}

static LRESULT draw_header_custom(const NMCUSTOMDRAW* nmcd) {
    if (nmcd->dwDrawStage == CDDS_PREPAINT) {
        RECT hdr_rc{};
        GetClientRect(nmcd->hdr.hwndFrom, &hdr_rc);
        FillRect(nmcd->hdc, &hdr_rc, g_app.brush_bg_elevated);
        return CDRF_NOTIFYITEMDRAW | CDRF_NOTIFYPOSTPAINT;
    }
    if (nmcd->dwDrawStage == CDDS_POSTPAINT) {
        RECT hdr_rc{};
        GetClientRect(nmcd->hdr.hwndFrom, &hdr_rc);
        int cnt = Header_GetItemCount(nmcd->hdr.hwndFrom);
        int right_edge = 0;
        if (cnt > 0) {
            RECT last_rc{};
            Header_GetItemRect(nmcd->hdr.hwndFrom, cnt - 1, &last_rc);
            right_edge = last_rc.right;
        }
        if (right_edge < hdr_rc.right) {
            RECT rem{ right_edge, hdr_rc.top, hdr_rc.right, hdr_rc.bottom };
            FillRect(nmcd->hdc, &rem, g_app.brush_bg_elevated);
        }
        HPEN pen = CreatePen(PS_SOLID, 1, g_theme.BorderSubtle);
        HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
        MoveToEx(nmcd->hdc, hdr_rc.left, hdr_rc.bottom - 1, nullptr);
        LineTo(nmcd->hdc, hdr_rc.right, hdr_rc.bottom - 1);
        SelectObject(nmcd->hdc, old_p);
        DeleteObject(pen);
        return CDRF_DODEFAULT;
    }
    if (nmcd->dwDrawStage != CDDS_ITEMPREPAINT) {
        return CDRF_DODEFAULT;
    }

    RECT rc = nmcd->rc;
    FillRect(nmcd->hdc, &rc, g_app.brush_bg_elevated);

    HPEN pen = CreatePen(PS_SOLID, 1, g_theme.BorderSubtle);
    HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
    MoveToEx(nmcd->hdc, rc.left, rc.bottom - 1, nullptr);
    LineTo(nmcd->hdc, rc.right, rc.bottom - 1);
    MoveToEx(nmcd->hdc, rc.right - 1, rc.top + 6, nullptr);
    LineTo(nmcd->hdc, rc.right - 1, rc.bottom - 6);
    SelectObject(nmcd->hdc, old_p);
    DeleteObject(pen);

    int col_idx = static_cast<int>(nmcd->dwItemSpec);
    wchar_t buf[128]{};
    HDITEMW hdi{};
    hdi.mask = HDI_TEXT | HDI_FORMAT;
    hdi.pszText = buf;
    hdi.cchTextMax = 128;
    Header_GetItem(nmcd->hdr.hwndFrom, col_idx, &hdi);

    std::wstring label(buf);
    if (col_idx == 0 && g_app.group_by_folder) {
        label = L"";
    }
    else if (col_idx == 2) {
        label = (g_app.active_tab == ActiveTab::Used) ? tr(L"Воркфлоу", L"Workflows") : tr(L"Тип", L"Type");
    }
    if (!label.empty() && col_idx != 3 && static_cast<int>(g_app.sort_field) == col_idx) {
        label += g_app.sort_asc ? L" ▲" : L" ▼";
    }

    RECT txt_rc{ rc.left + 12, rc.top, rc.right - 12, rc.bottom };
    UINT fmt = DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
    fmt |= (hdi.fmt & HDF_RIGHT) ? DT_RIGHT : (col_idx == 3 ? DT_CENTER : DT_LEFT);

    SetBkMode(nmcd->hdc, TRANSPARENT);
    SetTextColor(nmcd->hdc, (col_idx != 3 && static_cast<int>(g_app.sort_field) == col_idx) ? g_theme.AccentSoft : g_theme.TextSecondary);
    HGDIOBJ old_f = SelectObject(nmcd->hdc, g_app.font_bold);
    DrawTextW(nmcd->hdc, label.c_str(), -1, &txt_rc, fmt);
    SelectObject(nmcd->hdc, old_f);
    return CDRF_SKIPDEFAULT;
}

static void draw_summary_strip(HDC hdc) {
    const RECT& strip = g_app.rc_summary_strip;
    draw_round_rect_aa(hdc, strip, 10.0f, g_theme.BgSurface, g_theme.BorderSubtle);

    int total_w = strip.right - strip.left;
    int col_w = total_w / 4;
    SetBkMode(hdc, TRANSPARENT);

    for (int i = 1; i < 4; ++i) {
        int sx = strip.left + col_w * i;
        HPEN pen = CreatePen(PS_SOLID, 1, g_theme.BorderSubtle);
        HGDIOBJ op = SelectObject(hdc, pen);
        MoveToEx(hdc, sx, strip.top + 10, nullptr);
        LineTo(hdc, sx, strip.bottom - 10);
        SelectObject(hdc, op);
        DeleteObject(pen);
    }

    auto draw_cell = [&](int col, const wchar_t* title, const std::wstring& val, COLORREF val_col) {
        RECT rt{ strip.left + col * col_w + 18, strip.top + 10, strip.left + (col + 1) * col_w - 12, strip.top + 28 };
        SetTextColor(hdc, g_theme.TextMuted);
        HGDIOBJ of1 = SelectObject(hdc, g_app.font_ui);
        DrawTextW(hdc, title, -1, &rt, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(hdc, of1);

        RECT rv{ strip.left + col * col_w + 18, strip.top + 30, strip.left + (col + 1) * col_w - 12, strip.bottom - 10 };
        SetTextColor(hdc, val_col);
        HGDIOBJ of2 = SelectObject(hdc, g_app.font_title);
        DrawTextW(hdc, val.c_str(), -1, &rv, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(hdc, of2);
    };

    draw_cell(0, tr(L"JSON воркфлоу", L"JSON workflows"),
        g_app.has_scanned ? std::to_wstring(g_app.workflow_count) : L"—",
        g_theme.TextPrimary);

    draw_cell(1, tr(L"Моделей всего", L"Total models"),
        g_app.has_scanned ? (std::to_wstring(g_app.total_models_count) + L"  •  " + format_size_w(g_app.total_bytes)) : L"—",
        g_theme.TextPrimary);

    draw_cell(2, tr(L"Используются", L"Used"),
        g_app.has_scanned ? (std::to_wstring(g_app.used_models_count) + L"  •  " + format_size_w(g_app.used_bytes)) : L"—",
        g_theme.TextSecondary);

    draw_cell(3, tr(L"Не используются", L"Unused"),
        g_app.has_scanned ? (std::to_wstring(g_app.unused_models_count) + L"  •  " + format_size_w(g_app.unused_bytes)) : L"—",
        g_app.has_scanned ? g_theme.AccentSoft : g_theme.TextSecondary);
}

// -----------------------------------------------------------------------------
// Layout & Window Chrome
// -----------------------------------------------------------------------------

static void update_column_widths() {
    if (!g_app.list_models) return;
    RECT rc{};
    GetClientRect(g_app.list_models, &rc);
    int list_w = std::max(460, static_cast<int>(rc.right - rc.left));

    int col0_w = g_app.group_by_folder ? 52 : 155;
    int col2_w = 132;
    int col3_w = 114;
    int col4_w = 112;
    int col1_w = std::max(220, list_w - col0_w - col2_w - col3_w - col4_w);
    ListView_SetColumnWidth(g_app.list_models, 0, col0_w);
    ListView_SetColumnWidth(g_app.list_models, 1, col1_w);
    ListView_SetColumnWidth(g_app.list_models, 2, col2_w);
    ListView_SetColumnWidth(g_app.list_models, 3, col3_w);
    ListView_SetColumnWidth(g_app.list_models, 4, col4_w);
}

static void layout_controls(int width, int height) {
    const int margin = 20;
    const int gap = 8;
    const int box_h = 40;
    const int icon_w = 40;
    const int browse_w = 108;
    const int scan_w = 124;

    int right_controls_w = icon_w + gap + icon_w + gap + browse_w + gap + scan_w + gap + icon_w;
    int path_box_w = std::max(200, width - margin * 2 - right_controls_w - gap);
    g_app.rc_path_box = { margin, margin, margin + path_box_w, margin + box_h };
    MoveWindow(g_app.edit_path, margin + 14, margin + 10, std::max(100, path_box_w - 28), 20, TRUE);

    int bx = margin + path_box_w + gap;
    MoveWindow(g_app.btn_open_wf,     bx, margin, icon_w, box_h, TRUE);
    bx += icon_w + gap;
    MoveWindow(g_app.btn_open_models, bx, margin, icon_w, box_h, TRUE);
    bx += icon_w + gap;
    MoveWindow(g_app.btn_browse,      bx, margin, browse_w, box_h, TRUE);
    bx += browse_w + gap;
    MoveWindow(g_app.btn_scan,        bx, margin, scan_w, box_h, TRUE);
    bx += scan_w + gap;
    MoveWindow(g_app.btn_settings,    bx, margin, icon_w, box_h, TRUE);

    int summary_y = margin + box_h + 14;
    int summary_h = 68;
    g_app.rc_summary_strip = { margin, summary_y, width - margin, summary_y + summary_h };

    int toolbar_y = summary_y + summary_h + 14;
    int tab1_w = 196;
    int tab2_w = 178;
    MoveWindow(g_app.tab_unused, margin, toolbar_y, tab1_w, 36, TRUE);
    MoveWindow(g_app.tab_used, margin + tab1_w + 8, toolbar_y, tab2_w, 36, TRUE);

    int toggle_w = 154;
    int cache_w = 128;
    int right_edge = width - margin;
    MoveWindow(g_app.btn_hide_cache, right_edge - cache_w, toolbar_y, cache_w, 36, TRUE);
    MoveWindow(g_app.btn_group, right_edge - cache_w - 8 - toggle_w, toolbar_y, toggle_w, 36, TRUE);

    int search_x = margin + tab1_w + 8 + tab2_w + 16;
    int search_w = std::max(120, (right_edge - cache_w - 8 - toggle_w - 12) - search_x);
    g_app.rc_search_box = { search_x, toolbar_y, search_x + search_w, toolbar_y + 36 };
    MoveWindow(g_app.edit_search, search_x + 12, toolbar_y + 8, std::max(60, search_w - 24), 20, TRUE);

    int list_top = toolbar_y + 48;
    int bottom_h = 38;
    int list_h = std::max(160, height - list_top - bottom_h - margin * 2);
    MoveWindow(g_app.list_models, margin, list_top, width - margin * 2, list_h, TRUE);
    update_column_widths();

    int bottom_y = list_top + list_h + 14;
    MoveWindow(g_app.btn_select_all, margin, bottom_y, 126, 36, TRUE);
    MoveWindow(g_app.btn_unselect_all, margin + 134, bottom_y, 118, 36, TRUE);

    int perm_w = 166;
    int trash_w = 174;
    MoveWindow(g_app.btn_delete_perm, width - margin - perm_w, bottom_y, perm_w, 36, TRUE);
    MoveWindow(g_app.btn_delete_trash, width - margin - perm_w - 8 - trash_w, bottom_y, trash_w, 36, TRUE);

    int sum_x = margin + 266;
    int sum_right = width - margin - perm_w - 8 - trash_w - 12;
    int sum_w = std::max(120, sum_right - sum_x);
    MoveWindow(g_app.lbl_summary, sum_x, bottom_y + 9, sum_w, 20, TRUE);
}

static void create_controls(HWND hwnd) {
    g_app.hwnd = hwnd;

    g_app.font_ui = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_app.font_bold = CreateFontW(-14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_app.font_small_bold = CreateFontW(-12, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_app.font_title = CreateFontW(-17, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_app.font_heading = CreateFontW(-20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_app.font_mono = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        FIXED_PITCH | FF_MODERN, L"Consolas");

    rebuild_theme_brushes();

    auto make_ctrl = [&](LPCWSTR cls, LPCWSTR text, DWORD style, int id, HFONT font) -> HWND {
        HWND h = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style,
            0, 0, 100, 24, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
            GetModuleHandleW(nullptr), nullptr);
        SendMessageW(h, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        return h;
    };

    g_app.edit_path = make_ctrl(L"EDIT", g_app.saved_path_w.c_str(), WS_TABSTOP | ES_AUTOHSCROLL, IDC_EDIT_PATH, g_app.font_mono);

    g_app.btn_open_wf     = make_ctrl(L"BUTTON", L"",                    WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_OPEN_WF, g_app.font_bold);
    g_app.btn_open_models = make_ctrl(L"BUTTON", L"",                    WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_OPEN_MODELS, g_app.font_bold);
    g_app.btn_browse      = make_ctrl(L"BUTTON", L"Обзор...",            WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_BROWSE, g_app.font_bold);
    g_app.btn_scan        = make_ctrl(L"BUTTON", L"Сканировать",         WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_SCAN, g_app.font_bold);
    g_app.btn_settings    = make_ctrl(L"BUTTON", L"",                    WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_SETTINGS, g_app.font_bold);
    g_app.tab_unused      = make_ctrl(L"BUTTON", L"Неиспользуемые (0)",  WS_TABSTOP | BS_OWNERDRAW, IDC_TAB_UNUSED, g_app.font_bold);
    g_app.tab_used        = make_ctrl(L"BUTTON", L"Используемые (0)",    WS_TABSTOP | BS_OWNERDRAW, IDC_TAB_USED, g_app.font_bold);
    g_app.edit_search     = make_ctrl(L"EDIT",   L"",                    WS_TABSTOP | ES_AUTOHSCROLL, IDC_EDIT_SEARCH, g_app.font_ui);

    g_app.btn_group       = make_ctrl(L"BUTTON", L"По папкам: ВКЛ",      WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_GROUP, g_app.font_bold);
    g_app.btn_hide_cache  = make_ctrl(L"BUTTON", L"Кэш: скрыт",          WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_HIDE_CACHE, g_app.font_bold);

    g_app.list_models = make_ctrl(
        WC_LISTVIEWW, L"",
        WS_TABSTOP | LVS_REPORT | LVS_SHOWSELALWAYS | LVS_OWNERDRAWFIXED | LVS_OWNERDATA,
        IDC_LIST_MODELS, g_app.font_ui);

    SetWindowTheme(g_app.list_models, g_theme.is_dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
    ListView_SetExtendedListViewStyle(g_app.list_models, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    ListView_SetBkColor(g_app.list_models, g_theme.BgSurface);
    ListView_SetTextBkColor(g_app.list_models, g_theme.BgSurface);
    SetWindowSubclass(g_app.list_models, ListHoverSubclassProc, 1, 0);

    HIMAGELIST img_list = ImageList_Create(1, 36, ILC_COLOR32, 1, 1);
    ListView_SetImageList(g_app.list_models, img_list, LVSIL_SMALL);

    HWND hdr = ListView_GetHeader(g_app.list_models);
    if (hdr) {
        SetWindowTheme(hdr, L"", L"");
        SetWindowSubclass(hdr, DarkHeaderSubclassProc, 1, 0);
        LONG_PTR hstyle = GetWindowLongPtrW(hdr, GWL_STYLE);
        SetWindowLongPtrW(hdr, GWL_STYLE, hstyle | HDS_FLAT);
        SetWindowPos(hdr, nullptr, 0, 0, 0, 34, SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }

    LVCOLUMNW col{};
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
    col.fmt = LVCFMT_LEFT;
    col.pszText = const_cast<LPWSTR>(L"Папка");
    col.cx = 52;
    ListView_InsertColumn(g_app.list_models, 0, &col);

    col.pszText = const_cast<LPWSTR>(L"Модель");
    col.cx = 460;
    ListView_InsertColumn(g_app.list_models, 1, &col);

    col.pszText = const_cast<LPWSTR>(L"Тип");
    col.cx = 128;
    ListView_InsertColumn(g_app.list_models, 2, &col);

    col.pszText = const_cast<LPWSTR>(L"Описание");
    col.cx = 114;
    ListView_InsertColumn(g_app.list_models, 3, &col);

    col.fmt = LVCFMT_RIGHT;
    col.pszText = const_cast<LPWSTR>(L"Размер");
    col.cx = 110;
    ListView_InsertColumn(g_app.list_models, 4, &col);

    g_app.btn_select_all   = make_ctrl(L"BUTTON", L"Выбрать все",       WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_SELECT_ALL, g_app.font_bold);
    g_app.btn_unselect_all = make_ctrl(L"BUTTON", L"Снять все",         WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_UNSELECT_ALL, g_app.font_bold);
    g_app.lbl_summary      = make_ctrl(L"STATIC", L"",                  0,                         IDC_LBL_SUMMARY, g_app.font_ui);
    g_app.btn_delete_trash = make_ctrl(L"BUTTON", L"Удалить в корзину", WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_DELETE_TRASH, g_app.font_bold);
    g_app.btn_delete_perm  = make_ctrl(L"BUTTON", L"Удалить навсегда",  WS_TABSTOP | BS_OWNERDRAW, IDC_BTN_DELETE_PERM, g_app.font_bold);
    EnableWindow(g_app.btn_delete_trash, FALSE);
    EnableWindow(g_app.btn_delete_perm, FALSE);

    attach_hover_subclass(g_app.btn_open_wf, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_open_models, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_browse, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_scan, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_settings, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.tab_unused, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.tab_used, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_group, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_hide_cache, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_select_all, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_unselect_all, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_delete_trash, &g_app.hover_hwnd);
    attach_hover_subclass(g_app.btn_delete_perm, &g_app.hover_hwnd);

    g_app.tooltip_hwnd = CreateWindowExW(
        WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr,
        WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        hwnd, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (g_app.tooltip_hwnd) {
        auto add_tip = [&](HWND target, const wchar_t* text) {
            TOOLINFOW ti{};
            ti.cbSize = sizeof(ti);
            ti.uFlags = TTF_SUBCLASS | TTF_IDISHWND;
            ti.hwnd = hwnd;
            ti.uId = reinterpret_cast<UINT_PTR>(target);
            ti.lpszText = const_cast<LPWSTR>(text);
            SendMessageW(g_app.tooltip_hwnd, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
        };
        add_tip(g_app.btn_open_wf, L"");
        add_tip(g_app.btn_open_models, L"");
        add_tip(g_app.btn_settings, L"");
    }

    refresh_localized_controls();
}

static void handle_list_click(const NMITEMACTIVATE* nmia, bool is_double_click) {
    if (!nmia || nmia->iItem < 0 || nmia->iItem >= static_cast<int>(g_app.display_rows.size())) return;

    const auto& row = g_app.display_rows[static_cast<size_t>(nmia->iItem)];
    if (row.kind == RowKind::Spacer) return;

    bool show_used = (g_app.active_tab == ActiveTab::Used);

    if (row.kind == RowKind::FolderHeader) {
        if (nmia->ptAction.x <= 42) {
            bool target_sel = !row.folder_all_selected;
            for (auto& m : g_app.all_models) {
                if (m.used == show_used && m.category_w == row.folder_name) {
                    if (g_app.hide_cache && m.is_cache_or_meta) continue;
                    m.selected_for_delete = target_sel;
                }
            }
            rebuild_display_rows();
        }
        else {
            if (g_app.collapsed_folders.count(row.folder_name)) {
                g_app.collapsed_folders.erase(row.folder_name);
            }
            else {
                g_app.collapsed_folders.insert(row.folder_name);
            }
            rebuild_display_rows();
        }
        return;
    }

    auto& model = g_app.all_models[row.model_index];
    if (is_double_click || nmia->iSubItem == 3) {
        open_model_details(model);
        return;
    }

    model.selected_for_delete = !model.selected_for_delete;
    rebuild_display_rows();
}

static void paint_window_chrome(HWND hwnd) {
    PAINTSTRUCT ps{};
    HDC hdc = BeginPaint(hwnd, &ps);

    RECT rc{};
    GetClientRect(hwnd, &rc);
    FillRect(hdc, &rc, g_app.brush_bg_main);

    draw_round_rect_aa(hdc, g_app.rc_path_box, 8.0f, g_theme.BgInput,
        g_app.path_focused ? g_theme.BorderFocus : g_theme.BorderSubtle);

    draw_round_rect_aa(hdc, g_app.rc_search_box, 8.0f, g_theme.BgInput,
        g_app.search_focused ? g_theme.BorderFocus : g_theme.BorderSubtle);

    draw_summary_strip(hdc);

    if (g_app.list_models && IsWindowVisible(g_app.list_models)) {
        RECT lv_rc{};
        GetWindowRect(g_app.list_models, &lv_rc);
        MapWindowPoints(nullptr, hwnd, reinterpret_cast<LPPOINT>(&lv_rc), 2);
        InflateRect(&lv_rc, 1, 1);
        HPEN pen = CreatePen(PS_SOLID, 1, g_theme.BorderSubtle);
        HGDIOBJ old_p = SelectObject(hdc, pen);
        HGDIOBJ old_b = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, lv_rc.left, lv_rc.top, lv_rc.right, lv_rc.bottom);
        SelectObject(hdc, old_b);
        SelectObject(hdc, old_p);
        DeleteObject(pen);
    }

    EndPaint(hwnd, &ps);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        BOOL dark = g_theme.is_dark ? TRUE : FALSE;
        DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
        if (g_app.app_icon) {
            SendMessageW(hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(g_app.app_icon));
            SendMessageW(hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(g_app.app_icon));
        }
        create_controls(hwnd);
        RECT rc{};
        GetClientRect(hwnd, &rc);
        layout_controls(rc.right - rc.left, rc.bottom - rc.top);

        if (!g_app.saved_path_w.empty()) {
            std::error_code ec;
            if (fs::exists(fs::path(g_app.saved_path_w), ec) && fs::is_directory(fs::path(g_app.saved_path_w), ec)) {
                PostMessageW(hwnd, WM_APP_AUTO_SCAN, 0, 0);
            }
        }
        return 0;
    }
    case WM_APP_AUTO_SCAN: {
        run_scan();
        return 0;
    }
    case WM_SETTINGCHANGE: {
        if (g_app.theme_pref == ThemePref::Auto || g_app.lang_pref == LangPref::Auto) {
            apply_theme_and_language(true);
        }
        return 0;
    }
    case WM_PAINT: {
        paint_window_chrome(hwnd);
        return 0;
    }
    case WM_SIZE: {
        layout_controls(LOWORD(lParam), HIWORD(lParam));
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;
    }
    case WM_GETMINMAXINFO: {
        auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
        mmi->ptMinTrackSize.x = 960;
        mmi->ptMinTrackSize.y = 540;
        return 0;
    }
    case WM_LBUTTONDOWN: {
        POINT pt{ static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)) };
        if (PtInRect(&g_app.rc_path_box, pt)) SetFocus(g_app.edit_path);
        else if (PtInRect(&g_app.rc_search_box, pt)) SetFocus(g_app.edit_search);
        break;
    }
    case WM_CTLCOLOREDIT: {
        HDC hdc_ed = reinterpret_cast<HDC>(wParam);
        SetTextColor(hdc_ed, g_theme.TextPrimary);
        SetBkColor(hdc_ed, g_theme.BgInput);
        return reinterpret_cast<LRESULT>(g_app.brush_bg_input);
    }
    case WM_CTLCOLORSTATIC: {
        HDC hdc_st = reinterpret_cast<HDC>(wParam);
        SetBkMode(hdc_st, TRANSPARENT);
        SetTextColor(hdc_st, g_theme.TextSecondary);
        return reinterpret_cast<LRESULT>(g_app.brush_bg_main);
    }
    case WM_DRAWITEM: {
        auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
        if (!dis) break;
        if (dis->CtlID == IDC_LIST_MODELS) {
            draw_listview_item(dis);
            return TRUE;
        }
        if (dis->CtlType == ODT_BUTTON) {
            draw_styled_button(dis);
            return TRUE;
        }
        break;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);
        if (id == IDC_EDIT_PATH) {
            if (code == EN_SETFOCUS || code == EN_KILLFOCUS) {
                g_app.path_focused = (code == EN_SETFOCUS);
                InvalidateRect(hwnd, &g_app.rc_path_box, FALSE);
                if (code == EN_KILLFOCUS) {
                    wchar_t buf[MAX_PATH * 2]{};
                    GetWindowTextW(g_app.edit_path, buf, static_cast<int>(std::size(buf)));
                    g_app.saved_path_w = buf;
                    save_settings();
                }
            }
            return 0;
        }
        if (id == IDC_EDIT_SEARCH) {
            if (code == EN_SETFOCUS || code == EN_KILLFOCUS) {
                g_app.search_focused = (code == EN_SETFOCUS);
                InvalidateRect(hwnd, &g_app.rc_search_box, FALSE);
            }
            else if (code == EN_CHANGE) {
                wchar_t buf[256]{};
                GetWindowTextW(g_app.edit_search, buf, 256);
                g_app.search_query_w = buf;
                rebuild_display_rows();
            }
            return 0;
        }

        switch (id) {
        case IDC_BTN_OPEN_WF: open_comfy_subfolder(true); break;
        case IDC_BTN_OPEN_MODELS: open_comfy_subfolder(false); break;
        case IDC_BTN_BROWSE: browse_folder(); break;
        case IDC_BTN_SCAN: run_scan(); break;
        case IDC_BTN_SETTINGS: open_settings_dialog(); break;
        case IDC_TAB_UNUSED:
            g_app.active_tab = ActiveTab::Unused;
            update_tab_and_toggle_labels();
            {
                RECT rc{};
                GetClientRect(hwnd, &rc);
                layout_controls(rc.right - rc.left, rc.bottom - rc.top);
            }
            rebuild_display_rows();
            break;
        case IDC_TAB_USED:
            g_app.active_tab = ActiveTab::Used;
            update_tab_and_toggle_labels();
            {
                RECT rc{};
                GetClientRect(hwnd, &rc);
                layout_controls(rc.right - rc.left, rc.bottom - rc.top);
            }
            rebuild_display_rows();
            break;
        case IDC_BTN_GROUP:
            g_app.group_by_folder = !g_app.group_by_folder;
            update_tab_and_toggle_labels();
            update_column_widths();
            rebuild_display_rows();
            break;
        case IDC_BTN_HIDE_CACHE:
            g_app.hide_cache = !g_app.hide_cache;
            update_tab_and_toggle_labels();
            rebuild_display_rows();
            break;
        case IDC_BTN_SELECT_ALL: set_all_visible_checks(true); break;
        case IDC_BTN_UNSELECT_ALL: set_all_visible_checks(false); break;
        case IDC_BTN_DELETE_TRASH: delete_selected_models(true); break;
        case IDC_BTN_DELETE_PERM: delete_selected_models(false); break;
        }
        return 0;
    }
    case WM_NOTIFY: {
        auto* hdr = reinterpret_cast<LPNMHDR>(lParam);
        if (!hdr) break;

        if (hdr->idFrom == IDC_LIST_MODELS) {
            if (hdr->code == NM_CLICK) {
                handle_list_click(reinterpret_cast<LPNMITEMACTIVATE>(lParam), false);
            }
            else if (hdr->code == NM_DBLCLK) {
                handle_list_click(reinterpret_cast<LPNMITEMACTIVATE>(lParam), true);
            }
            else if (hdr->code == LVN_COLUMNCLICK) {
                auto* nmlv = reinterpret_cast<LPNMLISTVIEW>(lParam);
                if (nmlv->iSubItem == 3) return 0;
                SortField clicked = static_cast<SortField>(nmlv->iSubItem);
                if (g_app.sort_field == clicked) {
                    g_app.sort_asc = !g_app.sort_asc;
                }
                else {
                    g_app.sort_field = clicked;
                    g_app.sort_asc = (clicked != SortField::Size && clicked != SortField::Info);
                }
                rebuild_display_rows();
            }
            else if (hdr->code == NM_CUSTOMDRAW) {
                auto* nmcd = reinterpret_cast<NMCUSTOMDRAW*>(lParam);
                if (nmcd->hdr.hwndFrom == ListView_GetHeader(g_app.list_models)) {
                    return draw_header_custom(nmcd);
                }
            }
        }
        return 0;
    }
    case WM_DESTROY: {
        wchar_t buf[MAX_PATH * 2]{};
        if (g_app.edit_path) {
            GetWindowTextW(g_app.edit_path, buf, static_cast<int>(std::size(buf)));
            g_app.saved_path_w = buf;
            save_settings();
        }
        if (g_app.font_ui) DeleteObject(g_app.font_ui);
        if (g_app.font_bold) DeleteObject(g_app.font_bold);
        if (g_app.font_small_bold) DeleteObject(g_app.font_small_bold);
        if (g_app.font_title) DeleteObject(g_app.font_title);
        if (g_app.font_heading) DeleteObject(g_app.font_heading);
        if (g_app.font_mono) DeleteObject(g_app.font_mono);
        if (g_app.brush_bg_main) DeleteObject(g_app.brush_bg_main);
        if (g_app.brush_bg_surface) DeleteObject(g_app.brush_bg_surface);
        if (g_app.brush_bg_input) DeleteObject(g_app.brush_bg_input);
        if (g_app.brush_bg_elevated) DeleteObject(g_app.brush_bg_elevated);
        PostQuitMessage(0);
        return 0;
    }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    HRESULT co_hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    Gdiplus::GdiplusStartupInput gdiplus_input;
    ULONG_PTR gdiplus_token = 0;
    Gdiplus::GdiplusStartup(&gdiplus_token, &gdiplus_input, nullptr);

    INITCOMMONCONTROLSEX icc{};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_LISTVIEW_CLASSES | ICC_BAR_CLASSES;
    InitCommonControlsEx(&icc);

    load_settings();
    apply_theme_and_language(false);

    g_app.app_icon = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_APP_ICON));

    const wchar_t kClassName[] = L"ComfyCleanerGUIWindowClass";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hIcon = g_app.app_icon;
    wc.hIconSm = g_app.app_icon;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = g_app.brush_bg_main;
    wc.lpszClassName = kClassName;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(
        0, kClassName, L"ComfyCleaner",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1180, 720,
        nullptr, nullptr, hInstance, nullptr);

    if (!hwnd) {
        if (gdiplus_token) Gdiplus::GdiplusShutdown(gdiplus_token);
        if (SUCCEEDED(co_hr)) CoUninitialize();
        return 1;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (gdiplus_token) Gdiplus::GdiplusShutdown(gdiplus_token);
    if (SUCCEEDED(co_hr)) CoUninitialize();
    return static_cast<int>(msg.wParam);
}
