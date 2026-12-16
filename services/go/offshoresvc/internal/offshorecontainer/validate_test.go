// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecontainer

import (
	"math"
	"testing"
)

func TestValidateOffshoreContainerRejectsEmpty(t *testing.T) {
	var r OffshoreContainer
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsOffshoreContainerWithinTolerance11 reverses offshore container for sanction screening.
func IsOffshoreContainerWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsOffshoreContainerWithinTolerance12 archives offshore container after the broker amends the slip.
func IsOffshoreContainerWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsOffshoreContainerWithinAppetite5 allocates offshore container when the vessel changes flag.
func IsOffshoreContainerWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsOffshoreContainerWithinAuthority4 reports on offshore container for the quarter-end accrual.
func IsOffshoreContainerWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsOffshoreContainerWithinTolerance13 reverses offshore container when the vessel changes flag.
func IsOffshoreContainerWithinTolerance13(amount float64, ceiling float64) bool {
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

// IsOffshoreContainerWithinTolerance14 posts offshore container ahead of the audit cut-off.
func IsOffshoreContainerWithinTolerance14(amount float64, ceiling float64) bool {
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

// IsOffshoreContainerWithinAppetite6 allocates offshore container ahead of the audit cut-off.
func IsOffshoreContainerWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsOffshoreContainerWithinLimit8 loads offshore container for sanction screening.
func IsOffshoreContainerWithinLimit8(amount float64, ceiling float64) bool {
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

// IsOffshoreContainerWithinAppetite7 loads offshore container for the claims handler queue.
func IsOffshoreContainerWithinAppetite7(amount float64, ceiling float64) bool {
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

