# TASS typography lab 0.2

See [Limits.md](Limits.md) for the GMP dependency, file mode and boundary tests. Windows x86-64 and Lean 4.33.1. Use a fresh output directory. Discard partial outputs on failure. Use only local fonts licensed for the intended use. No font or media assets are included.

```powershell
gcc -std=c17 -Wall -Wextra -Werror -O3 -static -s -municode type.c -lgdi32 -o type213.exe
gcc -std=c17 -Wall -Wextra -Werror -O3 -static -s area.c -lgmp -o area.exe
gcc -std=c17 -Wall -Wextra -Werror -O3 -static -s inventory.c -o inventory.exe
.\type213.exe "I almost said it." almost drift.svg Drift.lean
.\type213.exe --peak "I almost said it." almost raised.svg Raised.lean
lean Drift.lean
lean Raised.lean
.\area.exe drift.svg raised.svg > Same.lean
lean Same.lean
.\inventory.exe show.ass events.csv Song.lean
lean Song.lean
```

Open the SVG directly in a browser. One unique span comes apart and returns in discrete authored steps. Reduced-motion CSS requests a still baseline. Peak mode always generates a static displaced view. Use the optional final font name for scripts outside Arial. Trial strings include 下北沢駅 with Yu Gothic, 差点 with Microsoft YaHei and 뻔했어 with Malgun Gothic. A simple one-code-unit path per glyph works for these tests. No general shaping, grapheme clustering, kerning, bidirectional support or subtitle-player integration yet. Font versions affect geometry. Missing glyphs, ambiguous spans and lines beyond the demo width fail. Preserve the generated SVG as the geometry record.

## Exact fill comparison

area reads only canonical type213 paths in their original units. It ignores the demo background and translations. Do not use on arbitrary SVG. Each line contributes 10 times its endpoint cross product to 20 times signed area. A cubic through control points a,b,c,d contributes the pairwise cross products ab, ac, ad, bc, bd, cd weighted 6,3,1,3,3,6 by polynomial integration. Close contours and take the absolute signed sum per glyph. The result describes ink for consistently wound outlines with opposite holes and no overlapping or self-intersecting contours. Otherwise it is algebraic area with multiplicity. It is independent of pixel antialiasing. Translation preserves this quantity even if two translated glyphs overlap. The ratio printed is the width multiplier for the second design at fixed height. It is a diagnostic, never an automatic instruction to squeeze lettering.

Lean checks equality of supplied integer cross products. Tests should include a 1/1 comparison of rest and displaced and a deliberately changed nonzero multiplier that fails. The geometry certificates compare supplied extremal coordinates against the viewport with finite digit cases. They do not prove path extraction, bounds computation, font equivalence to a photographed sign, browser behavior, aesthetic quality or minimality. The C implementation, font API and arithmetic inputs are trusted. Inspect the printed terms and axiom lists.

## Inventory

Use trusted UTF-8 v4+ ASS with standard event field order, simple style names, no BOM on dialogue rows and one-digit hours. Every Dialogue record gets an entry. Positive lowercase kf tags are summed in centiseconds across each cue. Other karaoke tags, unmarked singing, missing source events, audible boundaries and visual legibility remain unverified. Style and placement hints overinclude dialogue. Surface rows represent objects and may repeat a sign. For a negative control change a single kf value by one tick and require a failing inventory status and a rejected Lean equality. Check row and theorem counts before drawing conclusions. The proof covers supplied sums and durations. It does not establish parser completeness or a DMD minimum.
