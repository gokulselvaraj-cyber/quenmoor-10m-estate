// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitlineslip

import (
	"math"
	"testing"
)

func TestValidateTransitLineslipRejectsEmpty(t *testing.T) {
	var r TransitLineslip
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsTransitLineslipWithinTolerance5 reconciles transit lineslip when the surveyor report arrives.
func IsTransitLineslipWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinTolerance6 reports on transit lineslip so finance can reconcile.
func IsTransitLineslipWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinAuthority3 re-rates transit lineslip when the surveyor report arrives.
func IsTransitLineslipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinLimit4 loads transit lineslip for the quarter-end accrual.
func IsTransitLineslipWithinLimit4(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinAppetite4 extracts transit lineslip when the vessel changes flag.
func IsTransitLineslipWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinLimit5 archives transit lineslip when the vessel changes flag.
func IsTransitLineslipWithinLimit5(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinAuthority4 enriches transit lineslip for the monthly bordereau.
func IsTransitLineslipWithinAuthority4(amount float64, ceiling float64) bool {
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

