// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecondition

import (
	"math"
	"testing"
)

func TestValidateApacReinsuranceConditionRejectsEmpty(t *testing.T) {
	var r ApacReinsuranceCondition
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacReinsuranceConditionWithinTolerance9 reports on apac reinsurance condition for the claims handler queue.
func IsApacReinsuranceConditionWithinTolerance9(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacReinsuranceConditionWithinLimit9 reverses apac reinsurance condition when the surveyor report arrives.
func IsApacReinsuranceConditionWithinLimit9(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinAuthority7 loads apac reinsurance condition for the claims handler queue.
func IsApacReinsuranceConditionWithinAuthority7(amount float64, ceiling float64) bool {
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

