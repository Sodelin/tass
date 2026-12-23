-- SPDX-License-Identifier: MIT
-- R is exact recovery at both inputs. S is equality of the demanded outputs
-- whenever the two observations agree. This is a two-input statement.
universe u v
namespace TASS

theorem sameObservation {X : Sort u} {Y : Sort v}
    (reconstruct : X → Y) {x y : X} {a b : Y}
    (same : x = y) (first : reconstruct x = a) (second : reconstruct y = b) :
    a = b :=
  Eq.trans (Eq.symm first) (Eq.trans (congrArg reconstruct same) second)

theorem impossiblePair {X : Sort u} {Y : Sort v}
    (reconstruct : X → Y) {x y : X} {a b : Y}
    (same : x = y) (different : a = b → False) :
    (reconstruct x = a ∧ reconstruct y = b) → False :=
  fun both => different (sameObservation reconstruct same both.left both.right)

theorem sharedInput {X : Type u} {Y : Type v} (x : X) (a b : Y) :
    (∃ f : X → Y, f x = a ∧ f x = b) ↔ a = b :=
  Iff.intro
    (fun h => Exists.elim h (fun f p => sameObservation f (Eq.refl x) p.left p.right))
    (fun h => Exists.intro (fun _ => a) (And.intro (Eq.refl a) h))

#print sameObservation
#print axioms sameObservation
#print impossiblePair
#print axioms impossiblePair
#print sharedInput
#print axioms sharedInput
#print Eq.trans
#print Eq.symm
#print congrArg
#print Exists.elim
#print And.left
#print And.right
end TASS
