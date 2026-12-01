# ADR-002: Opt-in flat native appearance

Date: 2026-12-01. Status: implemented in 0.1.2.

## Make or Reuse Open Source

Reuse FLTK standard boxtype registration, native geometry, focus/input/menu/
scrollbar behavior and the existing CSS palette/adapters. Add compact box/frame
painters rather than a second widget toolkit or Office clone. No fork, paid
service or new dependency is required; licensing remains unchanged.

The static use_flat_scheme entry selects base then replaces ordinary raised/sunken
painting. Insets remain native; callbacks derive edges from current palette/fill,
so later popups and both themes agree. Default CSS parsing/application is unchanged.
CSS-aware wrappers retain border/radius/state rules. No widget/sheet pointer is stored.

The mode is process-wide. Hosts choose it before showing windows; a later scheme
reload replaces it. Radio/custom/title-bar paths remain native. An installed consumer
proves the export and checkbox contract. Typelior light/dark/narrow/child-popup output
is inspected. This does not qualify every platform or complete Office appearance.
