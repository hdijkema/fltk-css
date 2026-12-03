# Stylesheet parser and cascade

The parser owns rules behind FLTK_Css::Data. parse/load publish complete rules
or retain the previous sheet with diagnostics. Declarations validate supported
colors, lengths, fonts and border shorthand before publication. Selectors match
actual ancestry, specificity, source order and important flags; style returns an
owned resolved value with inherited text properties and explicit inherit/initial.

menu-line-spacing is a validated 0..32px non-inherited extension with native
initial value four. Parsing/resolution do not change FLTK process state;
fltk_css_widgets.cpp applies the global menu metric when apply_palette is called.
Parser tests cover defaults, cascade, invalid atomic replacement and standard
embedded themes. No CSS layout engine or horizontal menu padding is implemented.

menu-horizontal-padding is a non-inherited 0..24px extension (initial zero).
Like menu-line-spacing, it is applied from the global menu role during palette
activation. Parse failures retain the previous rules; there is no label padding
or mutation of menu strings during parsing.
