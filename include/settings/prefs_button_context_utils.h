#pragma once

#include "settings/prefs_button_ids.h"

namespace settings {

// Pages: GENERAL 0 (main), 1 (style), 2 (extras). BOOK 0 (main),
// 1 (layout, when the book has one), 2 (reader: reflowable books only).
struct PrefsPageContext {
  bool from_book;
  int page;
  bool fixed_layout;
  bool include_line_wrap_fix;

  PrefsPageContext()
      : from_book(false), page(0), fixed_layout(false),
        include_line_wrap_fix(false) {}
};

int PrefsRowPitch(unsigned char visible_count);

unsigned char PrefsPageButtonCount(const PrefsPageContext &context);
int PrefsPageButtonForSlot(const PrefsPageContext &context,
                           unsigned char slot);

unsigned char VisiblePrefsButtonCount(bool from_book,
                                      bool include_line_wrap_fix);
int PrefsButtonForVisibleSlot(bool from_book, bool include_line_wrap_fix,
                              unsigned char slot);
unsigned char ExtraPrefsButtonCount();
int ExtraPrefsButtonForSlot(unsigned char slot);
unsigned char BookPrefsPage2ButtonCount(bool fixed_layout);
int BookPrefsPage2ButtonForSlot(bool fixed_layout, unsigned char slot);
// BOOK page 2: the reader page (status bar, time-remaining reset). Only
// reflowable books have it.
bool BookHasReaderPrefsPage(bool fixed_layout);
unsigned char BookReaderPrefsButtonCount();
int BookReaderPrefsButtonForSlot(unsigned char slot);

} // namespace settings
