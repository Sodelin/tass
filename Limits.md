# Geometry and evidence boundaries

Use a clean directory with Windows x86-64 MSYS2 UCRT64 GCC and the UCRT64 GMP development package. Keep the UCRT64 bin directory on PATH for libgmp-10.dll. The area tool is dynamically linked. GMP is an external dependency. Use trusted canonical type.c outputs, never arbitrary SVG. PowerShell 7.4+ preserves native bytes.

```powershell
gcc -O3 -std=c17 -Wall -Wextra -Werror -static -s -municode type.c -lgdi32 -o type213.exe
gcc -O3 -std=c17 -Wall -Wextra -Werror area.c -lgmp -o area.exe
gcc -O3 -std=c17 -Wall -Wextra -Werror -static -s inventory.c -o inventory.exe
gcc -O3 -std=c17 -Wall -Wextra -Werror limits.c -o limits.exe
.\limits.exe
.\type213.exe --file line.txt anchor long.svg Long.lean
.\type213.exe --peak --file line.txt anchor peak.svg Peak.lean
.\area.exe long.svg peak.svg > Same.lean
.\area.exe large.svg unit.svg > Large.lean
if ((Get-FileHash Large.lean).Hash -ne (Get-FileHash large.expected.lean).Hash) { throw 'unexpected square' }
.\area.exe cube.svg unit.svg > Curve.lean
.\inventory.exe big.ass big.csv Big.lean
foreach ($n in 'Identifiability','Long','Peak','Same','Large','Curve','Big') {
    lean +leanprover/lean4:v4.33.1 "$n.lean"
    if ($LASTEXITCODE) { throw $n }
}
.\area.exe broken.svg unit.svg
if (!$LASTEXITCODE) { throw 'damaged path accepted' }
```

Check every program exit status. Any unexpected failure invalidates its outputs. Use fresh filenames. The expected area ratios are 1/1, 10^60/1 and 3/5. The last is the exact integral for the cubic from (0,0) through (0,1) and (1,1) to (1,0), closed by its chord. The giant path contains 220000 deliberately degenerate lines before a square of side 10^30. It tests streaming and arithmetic scale independently of artistic complexity. The 406-character input includes 326 visible glyphs. The synthetic subtitle contains 65536 ASCII text characters. No test claims to reach hardware exhaustion.

## Where the limits come from

* Input is a single UTF-8 line without BOM. File mode avoids shell argument length. Windows conversion still accepts signed int byte counts. GDI reports the point count before allocation. The drawing origin stays local to each glyph. Horizontal layout grows to include margins and drift within signed int coordinates. Fixed height, a 112-unit font, default margins, chosen animation and basic single-code-unit text layout are design choices. A very wide canvas is a master for later layout, not a readable subtitle on a small screen.
* area.c streams the canonical unsigned integer M/L/C/Z path data in constant point count. Integer storage grows with operand size through GMP. Memory and runtime depend on digit lengths. Parser ignores other SVG markup, so it cannot validate a whole XML document. A missing entire path requires an independent manifest. Signed contour area is distinct from geometric union when shapes overlap.
* inventory.c allocates space for the longest row encountered and counts rows with size_t. One-digit hours and positive centisecond kf events follow this project profile. Check for a nonzero theorem count. Audio alignment requires an independent reference.
* Numeric receipts rely on C measurements. The proof for a product equality checks the reported ratio. It does not derive a path integral or authenticate an input. Host kernel, GDI, GMP, compiler, storage and input selection remain trusted.

## Logical boundary

R asks for a deterministic function producing two specified outputs on a shared input. S asks whether those outputs are equal. For all types and supplied values sharedInput proves both directions. Equality elimination gives necessity. A constant function witnesses sufficiency. Measured in additional mathematical hypotheses beyond the fixed context, the equivalence costs zero, the natural lower bound. This says nothing about implementation cost or a globally minimal proof basis. For distinct demanded outputs at one input the basis is inconsistent. If evidence is expanded to distinguish the two cases this particular obstruction disappears. Existence for the pair does not teach an estimator which value is true. No assertion that a specific filmed object is ambiguous follows without actual competing explanations. The inspected logical helpers use equality transport, projections and one-step existential elimination. No inductive search is used.
