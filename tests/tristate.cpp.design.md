# Native checkbox interaction contract

Synthetic in-process FLTK events run in one temporary window. Space traverses all
three states, a mouse click commits once and a drag outside cancels. Setters emit
no callback, disabled input is ignored, when(0) changes state silently and hiding
mid-press cancels. Event globals are restored before closing. No system clipboard,
external app or user files are used. This is native adapter/Windows qualification,
not physical hardware, screen-reader or every-platform coverage.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
