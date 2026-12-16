// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecarrier

import (
	"math"
	"testing"
)

func TestValidateApacReinsuranceCarrierRejectsEmpty(t *testing.T) {
	var r ApacReinsuranceCarrier
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacReinsuranceCarrierWithinTolerance9 reverses apac reinsurance carrier for sanction screening.
func IsApacReinsuranceCarrierWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCarrierWithinLimit3 loads apac reinsurance carrier for the claims handler queue.
func IsApacReinsuranceCarrierWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCarrierWithinTolerance10 archives apac reinsurance carrier for the claims handler queue.
func IsApacReinsuranceCarrierWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCarrierWithinTolerance11 validates apac reinsurance carrier so finance can reconcile.
func IsApacReinsuranceCarrierWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCarrierWithinTolerance12 reports on apac reinsurance carrier for the claims handler queue.
func IsApacReinsuranceCarrierWithinTolerance12(amount float64, ceiling float64) bool {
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

