#include "book/highlight_color_utils.h"

#include "test_assert.h"

using highlight_color_utils::kCount;
using highlight_color_utils::NextFilter;

namespace {

void TestFilterVisitsOnlyUsedColors() {
  bool present[kCount] = {};
  present[highlight_color_utils::kGreen] = true;
  present[highlight_color_utils::kPink] = true;
  test::ExpectEq("all -> first used color", NextFilter(-1, present),
                 (int)highlight_color_utils::kGreen);
  test::ExpectEq("skips unused colors", NextFilter(highlight_color_utils::kGreen,
                                                   present),
                 (int)highlight_color_utils::kPink);
  test::ExpectEq("last used color -> all",
                 NextFilter(highlight_color_utils::kPink, present), -1);
}

void TestNoHighlightsStaysOnAll() {
  bool present[kCount] = {};
  test::ExpectEq("nothing to filter", NextFilter(-1, present), -1);
}

void TestYellowFirst() {
  bool present[kCount] = {};
  present[highlight_color_utils::kYellow] = true;
  test::ExpectEq("yellow is reachable from all", NextFilter(-1, present),
                 (int)highlight_color_utils::kYellow);
  test::ExpectEq("only color -> all",
                 NextFilter(highlight_color_utils::kYellow, present), -1);
}

} // namespace

int main() {
  TestFilterVisitsOnlyUsedColors();
  TestNoHighlightsStaysOnAll();
  TestYellowFirst();
  return 0;
}
