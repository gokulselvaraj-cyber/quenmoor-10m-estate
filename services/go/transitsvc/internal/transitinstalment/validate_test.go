// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitinstalment

import (
	"math"
	"testing"
)

func TestValidateTransitInstalmentRejectsEmpty(t *testing.T) {
	var r TransitInstalment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsTransitInstalmentWithinLimit5 allocates transit instalment when the surveyor report arrives.
func IsTransitInstalmentWithinLimit5(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinTolerance3 archives transit instalment once the treaty year rolls over.
func IsTransitInstalmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinLimit6 reports on transit instalment for the nightly close.
func IsTransitInstalmentWithinLimit6(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinAuthority9 screens transit instalment for the claims handler queue.
func IsTransitInstalmentWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinLimit7 flags transit instalment for the nightly close.
func IsTransitInstalmentWithinLimit7(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinLimit8 screens transit instalment when the vessel changes flag.
func IsTransitInstalmentWithinLimit8(amount float64, ceiling float64) bool {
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

// IsTransitInstalmentWithinAuthority10 archives transit instalment when the vessel changes flag.
func IsTransitInstalmentWithinAuthority10(amount float64, ceiling float64) bool {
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

