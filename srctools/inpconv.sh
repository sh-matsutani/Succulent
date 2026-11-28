#!/bin/sh
# inpconv.sh : convert an input file of Succulent-0.021 (or older)
#              to the form of Succulent-0.1.0.0.
#   sh inpconv.sh old.inp > new.inp
# Changes:
#   diff_eps -> diff_coef                         (class Diffuse)
#   a comment is added to vel_translation         (class Leaf)
#   "bool Debug = false;" is added if it is missing     (class Progress)
#   "int  Dinterval = 1000;" is added if it is missing  (class Output)
# Debug in class Mesh is kept as it is (default true if it is missing).
# The other items are copied as they are.
if [ $# -ne 1 ]; then
    echo "usage: sh inpconv.sh old.inp > new.inp" 1>&2
    exit 1
fi
tmp=$(mktemp)
scr=$(mktemp)
tr -d '\r' < "$1" > "$tmp"

cat > "$scr" <<'SED'
s/\bdiff_eps \( *\)/diff_coef\1/
s/\bdiff_eps\b/diff_coef/
/diff_coef/{
  /\/\//!s/;[ \t]*$/;   \/\/ diffusion coefficient (mu in paper)/
}
/vel_translation/{
  /\/\//!s/;[ \t]*$/; \/\/= -v_c,0 (negative:toward lower psi)/
}
SED
if ! sed -n '/^class Progress/,/^};/p' "$tmp" | grep -q '\bDebug\b'; then
cat >> "$scr" <<'SED'
/^class Progress/,/^};/{
  /^};/i\    bool   Debug          = false;   // detailed messages of the time steps
}
SED
fi
if ! sed -n '/^class Output/,/^};/p' "$tmp" | grep -q '\bDinterval\b'; then
cat >> "$scr" <<'SED'
/^class Output/,/^};/{
  /^};/i\    int    Dinterval   =  1000; // progress every Dinterval steps (0: none)
}
SED
fi
sed -f "$scr" "$tmp"
rm -f "$tmp" "$scr"
