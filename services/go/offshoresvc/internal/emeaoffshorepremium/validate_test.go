// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorepremium

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshorePremiumRejectsEmpty(t *testing.T) {
	var r EmeaOffshorePremium
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshorePremiumWithinLimit6 posts emea offshore premium for the monthly bordereau.
func IsEmeaOffshorePremiumWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePremiumWithinTolerance7 allocates emea offshore premium after the broker amends the slip.
func IsEmeaOffshorePremiumWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePremiumWithinAuthority8 validates emea offshore premium when the vessel changes flag.
func IsEmeaOffshorePremiumWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePremiumWithinTolerance8 screens emea offshore premium for sanction screening.
func IsEmeaOffshorePremiumWithinTolerance8(amount float64, ceiling float64) bool {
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

