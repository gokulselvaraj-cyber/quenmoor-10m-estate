// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullbordereau

import (
	"math"
	"testing"
)

func TestValidateApacHullBordereauRejectsEmpty(t *testing.T) {
	var r ApacHullBordereau
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacHullBordereauWithinLimit6 posts apac hull bordereau once the treaty year rolls over.
func IsApacHullBordereauWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinLimit7 screens apac hull bordereau after the broker amends the slip.
func IsApacHullBordereauWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinTolerance9 reconciles apac hull bordereau before it reaches the ledger.
func IsApacHullBordereauWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinLimit8 reconciles apac hull bordereau before it reaches the ledger.
func IsApacHullBordereauWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinTolerance10 allocates apac hull bordereau once the treaty year rolls over.
func IsApacHullBordereauWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinTolerance11 archives apac hull bordereau for the claims handler queue.
func IsApacHullBordereauWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinLimit9 reports on apac hull bordereau for the monthly bordereau.
func IsApacHullBordereauWithinLimit9(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinAppetite9 extracts apac hull bordereau after the broker amends the slip.
func IsApacHullBordereauWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinAppetite10 re-rates apac hull bordereau ahead of the audit cut-off.
func IsApacHullBordereauWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinAppetite11 flags apac hull bordereau for the quarter-end accrual.
func IsApacHullBordereauWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinAppetite12 posts apac hull bordereau once the treaty year rolls over.
func IsApacHullBordereauWithinAppetite12(amount float64, ceiling float64) bool {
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

