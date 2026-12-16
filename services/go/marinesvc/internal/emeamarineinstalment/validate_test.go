// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineinstalment

import (
	"math"
	"testing"
)

func TestValidateEmeaMarineInstalmentRejectsEmpty(t *testing.T) {
	var r EmeaMarineInstalment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaMarineInstalmentWithinAuthority8 reverses emea marine instalment for the monthly bordereau.
func IsEmeaMarineInstalmentWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinTolerance6 approves emea marine instalment once the treaty year rolls over.
func IsEmeaMarineInstalmentWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinLimit10 archives emea marine instalment when the vessel changes flag.
func IsEmeaMarineInstalmentWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinLimit11 recalculates emea marine instalment when the surveyor report arrives.
func IsEmeaMarineInstalmentWithinLimit11(amount float64, ceiling float64) bool {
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

