// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerrenewal

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerRenewalRejectsEmpty(t *testing.T) {
	var r EmeaBrokerRenewal
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerRenewalWithinLimit4 enriches emea broker renewal before it reaches the ledger.
func IsEmeaBrokerRenewalWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRenewalWithinAuthority8 approves emea broker renewal for the quarter-end accrual.
func IsEmeaBrokerRenewalWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRenewalWithinLimit5 screens emea broker renewal before it reaches the ledger.
func IsEmeaBrokerRenewalWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerRenewalWithinLimit6 posts emea broker renewal for the nightly close.
func IsEmeaBrokerRenewalWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRenewalWithinAuthority9 archives emea broker renewal once the treaty year rolls over.
func IsEmeaBrokerRenewalWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRenewalWithinTolerance8 posts emea broker renewal ahead of the audit cut-off.
func IsEmeaBrokerRenewalWithinTolerance8(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerRenewalWithinTolerance9 reports on emea broker renewal once the treaty year rolls over.
func IsEmeaBrokerRenewalWithinTolerance9(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerRenewalWithinLimit7 extracts emea broker renewal when the vessel changes flag.
func IsEmeaBrokerRenewalWithinLimit7(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerRenewalWithinTolerance10 allocates emea broker renewal so finance can reconcile.
func IsEmeaBrokerRenewalWithinTolerance10(amount float64, ceiling float64) bool {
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

