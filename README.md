# TASS • frame-indexed sign overlays

Keep the original presentation timestamps in integer ticks. Place paint and lettering separately on every selected frame. Export a standalone ASS overlay for existing players. A second C program checks selected fields by reading the exported events back. Optional Lean files make the numeric checks inspectable.

## Try the two-frame example

Build with GCC, or use the unsigned Windows x86-64 release. Run in a clean directory with PowerShell 7.4+ for byte-preserving native redirection. Always use fresh output names. A failed command can truncate a redirected file.

```powershell
gcc -O3 -std=c17 -Wall -Wextra -Werror tass.c -o tass.exe
gcc -O3 -std=c17 -Wall -Wextra -Werror verify.c -o tass-verify.exe
.\tass.exe demo.tass Timing.lean > demo.ass
.\tass-verify.exe demo.tass demo.ass Fields.lean
lean Timing.lean
lean Fields.lean
.\tass.exe --exact exact.tass Exact.lean > exact.ass
lean Exact.lean
.\tass.exe --exact demo.tass > rejected.ass
```

The last command must fail. Frame 1 begins at 1001/30000 s. ASS can express 0.03 s, which selects the right frame when evaluated at the listed samples, but the edge is 101/30000 s early. Exact mode refuses that substitution. The 25 fps example has exact edges. Tested with Lean 4.33.1.

## TASS 1

UTF-8 without BOM. Whitespace separates fields. Use short lines under 8192 bytes. A frame owns all following objects until the next frame. Gaps are allowed. Supply the actual neighboring presentation timestamps including a predecessor for frame zero.

```text
TASS 1 width height ticksPerSecond
F previousPTS currentPTS nextPTS
R left top width height RRGGBB blurThousandths
T centerX centerY fontSize horizontalPercent rotationMillidegrees RRGGBB blurThousandths relief text
```

Integer pixel positions. Relief 0 selects Arial, 1 selects Arial Black with a shadow. Text accepts hard breaks (\N) and excludes braces. Rectangles sit below letters. Use multiple bands for changing light. This prototype assumes trusted files and available fonts. It does no tracking, OCR or translation.

## What the checks establish

For frequency H and start/end centiseconds A and B obtained by flooring, acceptance requires

    100 previous < H A ≤ 100 current < H B ≤ 100 next

This is a sample visibility contract for half-open events. Removing either outer bound can admit a neighboring frame. Removing either inner bound can hide the intended frame. Strict mode additionally requires equality at current and next. The exporter rejects an unrepresentable interval. A player may resample time or choose different fonts. Test decoded frames on the intended playback path.

C computes products and adds a common positive offset. Lean checks supplied fixed-width decimal comparisons by finite digit cases and reflexivity. The field certificate checks supplied mismatch counts against zero. Inspect the printed terms and axiom reports. The trusted boundary includes timestamp collection, C arithmetic, serialization, the checker and the Lean kernel. No proof of the C implementation, minimal basis, renderer or visual match is claimed.

Use tass-verify only on canonical pairs before merging other subtitles. It checks event timing, position, primary color, size, rotation, blur, relief and text. Style definitions and complete vector paths are outside its scope. A useful negative control is to change one exported letter color and require failure. Keep the original video, original subtitle file and editable TASS measurements separate.
