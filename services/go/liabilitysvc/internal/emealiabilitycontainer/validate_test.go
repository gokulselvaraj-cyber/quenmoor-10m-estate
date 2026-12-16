// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycontainer

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityContainerRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityContainer
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityContainerWithinTolerance11 recalculates emea liability container when the surveyor report arrives.
func IsEmeaLiabilityContainerWithinTolerance11(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaLiabilityContainerWithinAppetite6 loads emea liability container for the quarter-end accrual.
func IsEmeaLiabilityContainerWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityContainerWithinAuthority6 extracts emea liability container for the quarter-end accrual.
func IsEmeaLiabilityContainerWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

