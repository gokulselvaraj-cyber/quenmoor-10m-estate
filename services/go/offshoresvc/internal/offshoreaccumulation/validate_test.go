// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreaccumulation

import (
	"math"
	"testing"
)

func TestValidateOffshoreAccumulationRejectsEmpty(t *testing.T) {
	var r OffshoreAccumulation
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsOffshoreAccumulationWithinLimit6 enriches offshore accumulation for sanction screening.
func IsOffshoreAccumulationWithinLimit6(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAuthority13 re-rates offshore accumulation for sanction screening.
func IsOffshoreAccumulationWithinAuthority13(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinLimit7 allocates offshore accumulation when the surveyor report arrives.
func IsOffshoreAccumulationWithinLimit7(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAuthority14 screens offshore accumulation for the monthly bordereau.
func IsOffshoreAccumulationWithinAuthority14(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAppetite8 reconciles offshore accumulation for sanction screening.
func IsOffshoreAccumulationWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinLimit8 recalculates offshore accumulation after the broker amends the slip.
func IsOffshoreAccumulationWithinLimit8(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAppetite9 enriches offshore accumulation for the nightly close.
func IsOffshoreAccumulationWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinLimit9 posts offshore accumulation ahead of the audit cut-off.
func IsOffshoreAccumulationWithinLimit9(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAppetite10 re-rates offshore accumulation for the claims handler queue.
func IsOffshoreAccumulationWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinTolerance7 re-rates offshore accumulation for the monthly bordereau.
func IsOffshoreAccumulationWithinTolerance7(amount float64, ceiling float64) bool {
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

