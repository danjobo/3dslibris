#include "settings/prefs_button_context_utils.h"

namespace settings {

int PrefsRowPitch(unsigned char visible_count) {
  // Eight per-book style rows must clear the footer, including touch slack.
  return visible_count > 7 ? 35 : 38;
}

namespace {

static const int kGeneralPrefsButtons[] = {
    PREFS_BUTTON_STYLE_CUSTOMIZATION,
    PREFS_BUTTON_TIME24H,
    PREFS_BUTTON_TIME_REMAINING,
    PREFS_BUTTON_COLORMODE,
    PREFS_BUTTON_LIBRARY_VIEW,
    PREFS_BUTTON_LIBRARY_SORT,
    PREFS_BUTTON_SYNC_DEVICES,
};

static const int kGeneralExtraButtons[] = {
    PREFS_BUTTON_ORIENTATION,
    PREFS_BUTTON_HANDEDNESS,
    PREFS_BUTTON_REOPEN_LAST_BOOK,
    PREFS_BUTTON_CIRCLE_PAD_PAGE_TURN,
    PREFS_BUTTON_RESET_DEFAULTS,
    PREFS_BUTTON_CLEAR_CACHE,
    PREFS_BUTTON_EXPORT_HIGHLIGHTS,
};

static const int kGeneralStyleButtons[] = {
    PREFS_BUTTON_FONT_CONFIG,
    PREFS_BUTTON_FONTSIZE,
    PREFS_BUTTON_LINE_SPACING,
    PREFS_BUTTON_PARASPACING,
    PREFS_BUTTON_PUBLISHER_TEXT_INDENT,
    PREFS_BUTTON_PUBLISHER_BLOCK_MARGINS,
    PREFS_BUTTON_PUBLISHER_HORIZONTAL_MARGINS,
};

static const int kBookPrefsButtons[] = {
    PREFS_BUTTON_STYLE_CUSTOMIZATION,
    PREFS_BUTTON_TIME24H,
    PREFS_BUTTON_TIME_REMAINING,
    PREFS_BUTTON_BOOK_INFO,
    PREFS_BUTTON_INDEX,
    PREFS_BUTTON_BOOKMARKS,
    PREFS_BUTTON_CHARACTERS,
};

static const int kBookPrefsButtonsWithBookOption[] = {
    PREFS_BUTTON_STYLE_CUSTOMIZATION,
    PREFS_BUTTON_LIBRARY_VIEW,
    PREFS_BUTTON_TIME24H,
    PREFS_BUTTON_TIME_REMAINING,
    PREFS_BUTTON_BOOK_INFO,
    PREFS_BUTTON_INDEX,
    PREFS_BUTTON_BOOKMARKS,
    PREFS_BUTTON_CHARACTERS,
};

static const int kReflowBookPrefsPage2Buttons[] = {
    PREFS_BUTTON_ORIENTATION,
    PREFS_BUTTON_HANDEDNESS,
    PREFS_BUTTON_FONTSIZE,
    PREFS_BUTTON_LINE_SPACING,
    PREFS_BUTTON_PARASPACING,
    PREFS_BUTTON_PUBLISHER_TEXT_INDENT,
    PREFS_BUTTON_PUBLISHER_BLOCK_MARGINS,
    PREFS_BUTTON_PUBLISHER_HORIZONTAL_MARGINS,
};

static const int kFixedLayoutBookPrefsPage2Buttons[] = {
    PREFS_BUTTON_ORIENTATION,
    PREFS_BUTTON_HANDEDNESS,
    PREFS_BUTTON_LIBRARY_VIEW,
};

static const int kBookReaderPrefsButtons[] = {
    PREFS_BUTTON_STATUS_BAR,
    PREFS_BUTTON_RESET_READING_PACE,
};

} // namespace

unsigned char PrefsPageButtonCount(const PrefsPageContext &context) {
  if (!context.from_book && context.page == 1) {
    return (unsigned char)(sizeof(kGeneralStyleButtons) /
                           sizeof(kGeneralStyleButtons[0]));
  }
  if (!context.from_book && context.page == 2)
    return ExtraPrefsButtonCount();
  if (context.from_book && context.page == 1)
    return BookPrefsPage2ButtonCount(context.fixed_layout);
  if (context.from_book && context.page == 2)
    return BookReaderPrefsButtonCount();
  return VisiblePrefsButtonCount(context.from_book,
                                 context.include_line_wrap_fix);
}

int PrefsPageButtonForSlot(const PrefsPageContext &context,
                           unsigned char slot) {
  if (!context.from_book && context.page == 1)
    return kGeneralStyleButtons[slot];
  if (!context.from_book && context.page == 2)
    return ExtraPrefsButtonForSlot(slot);
  if (context.from_book && context.page == 1)
    return BookPrefsPage2ButtonForSlot(context.fixed_layout, slot);
  if (context.from_book && context.page == 2)
    return BookReaderPrefsButtonForSlot(slot);
  return PrefsButtonForVisibleSlot(context.from_book,
                                   context.include_line_wrap_fix, slot);
}

unsigned char VisiblePrefsButtonCount(bool from_book,
                                      bool include_line_wrap_fix) {
  if (!from_book)
    return (unsigned char)(sizeof(kGeneralPrefsButtons) / sizeof(kGeneralPrefsButtons[0]));
  if (include_line_wrap_fix)
    return (unsigned char)(sizeof(kBookPrefsButtonsWithBookOption) /
                           sizeof(kBookPrefsButtonsWithBookOption[0]));
  return (unsigned char)(sizeof(kBookPrefsButtons) / sizeof(kBookPrefsButtons[0]));
}

int PrefsButtonForVisibleSlot(bool from_book, bool include_line_wrap_fix,
                              unsigned char slot) {
  if (!from_book)
    return kGeneralPrefsButtons[slot];
  if (include_line_wrap_fix)
    return kBookPrefsButtonsWithBookOption[slot];
  return kBookPrefsButtons[slot];
}

unsigned char ExtraPrefsButtonCount() {
  return (unsigned char)(sizeof(kGeneralExtraButtons) / sizeof(kGeneralExtraButtons[0]));
}

int ExtraPrefsButtonForSlot(unsigned char slot) {
  return kGeneralExtraButtons[slot];
}

unsigned char BookPrefsPage2ButtonCount(bool fixed_layout) {
  if (fixed_layout) {
    return (unsigned char)(sizeof(kFixedLayoutBookPrefsPage2Buttons) /
                           sizeof(kFixedLayoutBookPrefsPage2Buttons[0]));
  }
  return (unsigned char)(sizeof(kReflowBookPrefsPage2Buttons) /
                         sizeof(kReflowBookPrefsPage2Buttons[0]));
}

int BookPrefsPage2ButtonForSlot(bool fixed_layout, unsigned char slot) {
  return fixed_layout ? kFixedLayoutBookPrefsPage2Buttons[slot]
                      : kReflowBookPrefsPage2Buttons[slot];
}

bool BookHasReaderPrefsPage(bool fixed_layout) { return !fixed_layout; }

unsigned char BookReaderPrefsButtonCount() {
  return (unsigned char)(sizeof(kBookReaderPrefsButtons) /
                         sizeof(kBookReaderPrefsButtons[0]));
}

int BookReaderPrefsButtonForSlot(unsigned char slot) {
  return kBookReaderPrefsButtons[slot];
}

} // namespace settings
