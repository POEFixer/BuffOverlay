// The few settings-tab helpers the SDK kit (POEFixer/plugin_sdk/PluginUi.h)
// does not have: a row continuation in a label column, wrap-if-it-does-not-fit
// for button rows, the widths of a combo and of a number field, coloured
// wrapped text, a length-capped text field, a status dot, text cut with an
// ellipsis and a colour swatch that dims when disabled. Everything else comes
// from PluginUi.
#pragma once

#include "../../../../POEFixer/plugin_sdk/PluginUi.h"
#include "../../../../POEFixer/imgui/imgui_internal.h"
#include "../TextUtil.h"

#include <string>

namespace BuffOverlay::UiExtra {

// Width LabelColumn::Row gives its control: the rest of the row, 4 to 15 em.
// For a field that shares its row with a button (field + button = this width).
inline float FieldWidth() {
    const float avail = ImGui::GetContentRegionAvail().x;
    const float em = ImGui::GetFontSize();
    return (std::max)(em * 4.0f, (std::min)(avail, em * 15.0f));
}

// Starts a row without a label: the cursor goes to the column's control edge.
inline void Indent(const PluginUi::LabelColumn& col) { col.RowNoWidth(""); }

// Next item on the same line when it fits, else on a new line (at the column's
// control edge when a column is given).
inline void SameLineOrWrap(float itemWidth) {
    ImGui::SameLine();
    if (ImGui::GetContentRegionAvail().x < itemWidth) ImGui::NewLine();
}
inline void SameLineOrWrap(const PluginUi::LabelColumn& col, float itemWidth) {
    ImGui::SameLine();
    if (ImGui::GetContentRegionAvail().x < itemWidth) {
        ImGui::NewLine();
        Indent(col);
    }
}

// Same, with the new line starting at `x` (a window-local position).
inline void SameLineOrWrap(float x, float itemWidth) {
    ImGui::SameLine();
    if (ImGui::GetContentRegionAvail().x < itemWidth) {
        ImGui::NewLine();
        ImGui::SetCursorPosX(x);
    }
}

// Width of a combo that shows a text `textWidth` wide in full: its padding and the arrow.
inline float ComboWidth(float textWidth) {
    return std::ceil(textWidth) + ImGui::GetStyle().FramePadding.x * 2.0f + ImGui::GetFrameHeight();
}

// Width of an InputInt that shows a number `textWidth` wide in full: its padding and the two step buttons.
inline float NumberWidth(float textWidth) {
    const ImGuiStyle& style = ImGui::GetStyle();
    return std::ceil(textWidth) + style.FramePadding.x * 2.0f +
           (ImGui::GetFrameHeight() + style.ItemInnerSpacing.x) * 2.0f;
}

// Text in a colour, wrapped at the region edge (warnings, confirmations).
inline void ColoredWrapped(const ImVec4& color, const char* text) {
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(text ? text : "");
    ImGui::PopTextWrapPos();
    ImGui::PopStyleColor();
}

// Primary-colour text wrapped at the region edge (a value in a label row).
inline void ValueText(const char* text) {
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(text ? text : "");
    ImGui::PopTextWrapPos();
}

// PluginUi::InputString, cut to maxLen bytes after an edit (on a character boundary).
inline bool InputStringMax(const char* id, const char* hint, std::string& text, size_t maxLen) {
    const bool changed = PluginUi::InputString(id, hint, text);
    if (changed && text.size() > maxLen) Utf8Truncate(text, maxLen);
    return changed;
}

// Small filled dot, vertically centred on a frame-height row.
inline float StatusDotRadius() { return std::floor(ImGui::GetFontSize() * 0.28f); }
inline float StatusDotWidth() { return StatusDotRadius() * 2.0f; }
inline void StatusDot(const ImVec4& color) {
    const float r = StatusDotRadius();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float h = ImGui::GetFrameHeight();
    ImGui::GetWindowDrawList()->AddCircleFilled(ImVec2(std::floor(p.x + r) + 0.5f, std::floor(p.y + h * 0.5f) + 0.5f), r,
                                                ImGui::ColorConvertFloat4ToU32(color), 12);
    ImGui::Dummy(ImVec2(r * 2.0f, h));
}

// One line of text in `color`, cut with "..." at the region edge, on a
// frame-height row (lines up with checkboxes and selectables beside it).
inline void TextEllipsis(const char* text, const ImVec4& color) {
    if (!text) text = "";
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float w = (std::max)(1.0f, ImGui::GetContentRegionAvail().x);
    const ImVec2 ts = ImGui::CalcTextSize(text);
    ImGui::Dummy(ImVec2(w, ImGui::GetFrameHeight()));
    if (!ImGui::IsItemVisible()) return;
    const float y = p.y + ImGui::GetStyle().FramePadding.y;
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    ImGui::RenderTextEllipsis(ImGui::GetWindowDrawList(), ImVec2(p.x, y), ImVec2(p.x + w, y + ts.y), p.x + w, text,
                              nullptr, &ts);
    ImGui::PopStyleColor();
}

// PluginUi::Swatch that also looks disabled: ImGui does not dim colour
// swatches inside BeginDisabled, so the shown colour gets the disabled alpha.
inline bool SwatchDimmable(const char* id, float rgba[4], bool disabled) {
    if (!disabled) return PluginUi::Swatch(id, rgba);
    float shown[4] = { rgba[0], rgba[1], rgba[2], rgba[3] * ImGui::GetStyle().DisabledAlpha };
    ImGui::BeginDisabled();
    PluginUi::Swatch(id, shown);
    ImGui::EndDisabled();
    return false;
}

} // namespace BuffOverlay::UiExtra
