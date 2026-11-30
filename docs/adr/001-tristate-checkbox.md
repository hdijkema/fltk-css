# ADR-001: Native three-state checkbox in the widget collection

Date: 2026-12-01. Status: accepted and implemented.

## Make or Reuse Open Source

Pinned FLTK's Fl_Button::value clamps zero/nonzero to a binary value and
Fl_Light_Button draws any nonzero value as checked. Assigning value(2) therefore
does not supply a mixed state. Reuse Fl_Check_Button input/frame/label/focus and
add a small standalone subclass; no new GUI framework or application-specific
widget is justified. It ships as a header in the existing fltk-css native widget
collection, independent of CSS and document engines. Hosts may reuse it with FLTK
alone. No package ABI or parser change is needed.

## Decision

Fl_Tristate_Check_Button exposes silent state(off/on/mixed), initially mixed.
Native activation cycles mixed -> on -> off -> mixed. Native handling retains
mouse drag cancellation, Space/shortcuts and focus; original callbacks run once
on commit after the three-state value is set. Mixed paints a theme-derived gray
dash inside the native square and stays active. The host supplies its meaning,
legend and tooltip; Typelior maps mixed to an absent inherited property.

The inherited value() remains binary, so hosts must use state(). Notifications
subscribe through CHANGED/RELEASE but represent committed state, not provisional
mouse painting. Setters do not notify. Hide/deactivation cancel pending input.
Parent ownership and GUI thread are unchanged. The ordinary CSS native classifier
already recognizes the checkbox base and applies palette/selection color.

## Verification and limits

Windows static native suite passes 3/3 including a new three-state contract; an
independent installed consumer passes 1/1 against the actual installed header and
exported target. Typelior additionally captures light/dark gray/on states in its
real modal font/paragraph editors. Native event payload tests do not establish
physical input, OS accessibility or every-platform equivalence. There is no
new CSS pseudo-selector, style storage policy or engine dependency.
