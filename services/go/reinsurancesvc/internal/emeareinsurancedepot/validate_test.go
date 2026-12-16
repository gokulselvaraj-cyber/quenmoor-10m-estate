// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancedepot

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceDepotRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceDepot
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceDepotWithinAuthority6 reconciles emea reinsurance depot for the monthly bordereau.
func IsEmeaReinsuranceDepotWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDepotWithinLimit6 posts emea reinsurance depot for the nightly close.
func IsEmeaReinsuranceDepotWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaReinsuranceDepotWithinAppetite8 approves emea reinsurance depot once the treaty year rolls over.
func IsEmeaReinsuranceDepotWithinAppetite8(amount float64, ceiling float64) bool {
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

