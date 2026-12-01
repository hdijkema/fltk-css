# Optional flat native scheme

FLTK_Css::use_flat_scheme is explicit process-wide GUI-thread policy. It resets
FLTK to its base scheme and replaces ordinary up/down/thin box/frame painters with
solid fills and quiet single edges. Content insets remain the base scheme's values;
CSS-aware boxtypes, widget classes, callbacks, keyboard editing and values remain.
Late native menus and scrollbar buttons use those same painters.

edge mixes current global foreground and supplied fill, with lower inactive
contrast. down adds a small fill tint without a bevel/gradient. replace carries
native content geometry into the callback. Painters retain no widget/stylesheet
pointer, registry, allocation or external resource. Round/radio/custom boxtypes
stay native. Host apply_palette supplies either palette. Calling Fl::scheme or
reload_scheme later replaces this optional mode; reapply explicitly if desired.

Choose before showing windows. All FLTK windows in a process share this policy.
The installed consumer calls the new export. Actual Typelior light/dark/popup
captures qualify appearance; native CSS tests retain input/checkbox contracts.
No Office/WinUI or accessibility/cross-platform equivalence is claimed.
