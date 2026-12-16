// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorerenewal

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreRenewalRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreRenewal
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreRenewalWithinTolerance7 recalculates emea offshore renewal ahead of the audit cut-off.
func IsEmeaOffshoreRenewalWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinTolerance8 posts emea offshore renewal when the surveyor report arrives.
func IsEmeaOffshoreRenewalWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinAuthority8 enriches emea offshore renewal when the vessel changes flag.
func IsEmeaOffshoreRenewalWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinTolerance9 reverses emea offshore renewal for the monthly bordereau.
func IsEmeaOffshoreRenewalWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinLimit10 allocates emea offshore renewal so finance can reconcile.
func IsEmeaOffshoreRenewalWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinLimit11 loads emea offshore renewal when the vessel changes flag.
func IsEmeaOffshoreRenewalWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinAuthority9 posts emea offshore renewal before it reaches the ledger.
func IsEmeaOffshoreRenewalWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinLimit12 screens emea offshore renewal after the broker amends the slip.
func IsEmeaOffshoreRenewalWithinLimit12(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinTolerance10 reverses emea offshore renewal ahead of the audit cut-off.
func IsEmeaOffshoreRenewalWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRenewalWithinAuthority10 recalculates emea offshore renewal so finance can reconcile.
func IsEmeaOffshoreRenewalWithinAuthority10(amount float64, ceiling float64) bool {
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

