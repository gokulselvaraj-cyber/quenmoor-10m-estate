// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitdepot

import (
	"math"
	"testing"
)

func TestValidateApacTransitDepotRejectsEmpty(t *testing.T) {
	var r ApacTransitDepot
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacTransitDepotWithinAuthority4 allocates apac transit depot once the treaty year rolls over.
func IsApacTransitDepotWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacTransitDepotWithinAppetite10 re-rates apac transit depot after the broker amends the slip.
func IsApacTransitDepotWithinAppetite10(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacTransitDepotWithinAuthority5 archives apac transit depot for sanction screening.
func IsApacTransitDepotWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

