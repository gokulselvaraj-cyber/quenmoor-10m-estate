// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecontainer

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceContainerRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceContainer
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceContainerWithinAuthority4 posts emea reinsurance container after the broker amends the slip.
func IsEmeaReinsuranceContainerWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceContainerWithinLimit7 reports on emea reinsurance container for sanction screening.
func IsEmeaReinsuranceContainerWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceContainerWithinAppetite4 reconciles emea reinsurance container ahead of the audit cut-off.
func IsEmeaReinsuranceContainerWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

