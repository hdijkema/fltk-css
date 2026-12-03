# Reusable native three-state checkbox

Fl_Tristate_Check_Button is a standalone header requiring only FLTK 1.4.5/C++17.
It is shipped with fltk-css's native widget collection and can be used without a
CSS object. Existing apply/native classification recognizes its Fl_Check_Button
base, including palette and selection colors. It adds no document dependencies.

State is off/on/mixed, initially mixed. state(value) is silent and authoritative;
the inherited binary value() reflects only on. Hosts assign domain semantics to
mixed, for example inherited style properties. Activation cycles mixed -> on ->
off -> mixed. Space, shortcut/focus and mouse drag cancellation use native FLTK.

handle temporarily routes native callbacks into a local commit flag, retaining
original callback/user_data/when. It restores them after native handling, updates
State and dispatches at most one original callback after a committed activation.
CHANGED/RELEASE subscribe to committed changes, not intermediate mouse previews;
when(0) stays silent. Callbacks may delete the widget because nothing accesses it
after dispatch. Native provisional binary press state survives push/drag/release;
hide/deactivation cancel it. Disabled activation is ignored.

draw first uses the native checkbox/label/focus, then replaces mixed interior with
a theme-derived gray fill/dash. Frame coordinates follow native label/box metrics.
Mixed remains active, not disabled. Parent ownership, GUI thread and normal toggle
type are required; do not treat binary value() as the three-state model. Hosts own
translated labels/tooltips/legends. No OS accessibility/cross-platform parity is
claimed from Windows synthetic event tests. Tests cover setters, all cycles,
notification counts, drag/hide cancellation, disabled/silent activation; an installed
consumer qualifies the exported header and native CSS mapping.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
