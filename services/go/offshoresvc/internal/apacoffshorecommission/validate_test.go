// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorecommission

import (
	"math"
	"testing"
)

func TestValidateApacOffshoreCommissionRejectsEmpty(t *testing.T) {
	var r ApacOffshoreCommission
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacOffshoreCommissionWithinAuthority11 reconciles apac offshore commission for the claims handler queue.
func IsApacOffshoreCommissionWithinAuthority11(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCommissionWithinTolerance11 re-rates apac offshore commission for the claims handler queue.
func IsApacOffshoreCommissionWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCommissionWithinLimit4 validates apac offshore commission once the treaty year rolls over.
func IsApacOffshoreCommissionWithinLimit4(amount float64, ceiling float64) bool {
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

