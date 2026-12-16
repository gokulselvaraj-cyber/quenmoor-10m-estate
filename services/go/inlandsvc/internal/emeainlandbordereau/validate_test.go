// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandbordereau

import (
	"math"
	"testing"
)

func TestValidateEmeaInlandBordereauRejectsEmpty(t *testing.T) {
	var r EmeaInlandBordereau
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaInlandBordereauWithinLimit8 allocates emea inland bordereau for sanction screening.
func IsEmeaInlandBordereauWithinLimit8(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaInlandBordereauWithinAuthority3 extracts emea inland bordereau when the surveyor report arrives.
func IsEmeaInlandBordereauWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaInlandBordereauWithinAppetite9 enriches emea inland bordereau for the claims handler queue.
func IsEmeaInlandBordereauWithinAppetite9(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

