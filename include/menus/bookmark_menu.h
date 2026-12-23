/*
    3dslibris - bookmark_menu.h
    New 3DS menu module by Rigle.

    Summary:
    - Concrete paged list menu for user bookmarks in current book.
    - Builds touch/keyboard selectable entries from persisted bookmark pages.
*/

#pragma once

#include "ui/button.h"
#include "menus/paged_list_menu.h"
#include "ui/text.h"
#include <3ds.h>
#include <string>
#include <vector>

class BookmarkMenu : public PagedListMenu {
public:
  BookmarkMenu(class App *app);
  ~BookmarkMenu();

  // X exports this book's highlights to a Readwise CSV; Y steps the color
  // filter (all, then each highlight color the book uses).
  void HandleInput(const FrameInput &input) override;

protected:
  std::string FooterHint() const override;

private:
  void BuildEntries(class Book *book, class Text *text,
                    std::vector<std::string> &labels,
                    std::vector<u16> &pages) override;

  // -1 lists everything; a highlight_color_utils color lists only highlights
  // of that color. Back to -1 each time the list is opened.
  int color_filter_ = -1;
  bool refiltering_ = false; // Init() is rebuilding for a filter change
  int next_filter_ = -1; // what Y switches to; == color_filter_: nothing
};
