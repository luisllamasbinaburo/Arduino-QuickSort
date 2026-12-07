# Changelog

## 1.2.1

- Preserve the element type when selecting a pivot, including fractional floats and large unsigned integers.
- Prevent unsigned index underflow and bound recursion by sorting the smaller partition first.
- Add `SortDescending`; retain the original `SortDescencing` spelling as a compatibility alias.
- Fix template arguments in examples and add basic, descending, and subrange sketches.
- Add native regression tests, an SVG generator, CI, and English documentation.
- Document the existing source/license-file discrepancy without changing the original notices.
