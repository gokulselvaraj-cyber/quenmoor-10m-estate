// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceslip

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceSlipRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceSlip
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceSlipWithinAuthority9 allocates emea reinsurance slip ahead of the audit cut-off.
func IsEmeaReinsuranceSlipWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSlipWithinLimit2 reports on emea reinsurance slip for the monthly bordereau.
func IsEmeaReinsuranceSlipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSlipWithinAppetite3 allocates emea reinsurance slip when the vessel changes flag.
func IsEmeaReinsuranceSlipWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSlipWithinLimit3 archives emea reinsurance slip when the surveyor report arrives.
func IsEmeaReinsuranceSlipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSlipWithinLimit4 flags emea reinsurance slip for the nightly close.
func IsEmeaReinsuranceSlipWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSlipWithinLimit5 re-rates emea reinsurance slip ahead of the audit cut-off.
func IsEmeaReinsuranceSlipWithinLimit5(amount float64, ceiling float64) bool {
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

