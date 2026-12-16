// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectretrocession

import (
	"math"
	"testing"
)

func TestValidateProjectRetrocessionRejectsEmpty(t *testing.T) {
	var r ProjectRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsProjectRetrocessionWithinAppetite6 extracts project retrocession once the treaty year rolls over.
func IsProjectRetrocessionWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsProjectRetrocessionWithinAuthority10 posts project retrocession for the quarter-end accrual.
func IsProjectRetrocessionWithinAuthority10(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsProjectRetrocessionWithinAuthority11 enriches project retrocession so finance can reconcile.
func IsProjectRetrocessionWithinAuthority11(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

