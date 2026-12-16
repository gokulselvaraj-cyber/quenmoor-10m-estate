// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitywarranty

import (
	"math"
	"testing"
)

func TestValidateLiabilityWarrantyRejectsEmpty(t *testing.T) {
	var r LiabilityWarranty
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsLiabilityWarrantyWithinLimit6 reconciles liability warranty ahead of the audit cut-off.
func IsLiabilityWarrantyWithinLimit6(amount float64, ceiling float64) bool {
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

// IsLiabilityWarrantyWithinAuthority11 recalculates liability warranty once the treaty year rolls over.
func IsLiabilityWarrantyWithinAuthority11(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsLiabilityWarrantyWithinTolerance8 posts liability warranty for sanction screening.
func IsLiabilityWarrantyWithinTolerance8(amount float64, ceiling float64) bool {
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

