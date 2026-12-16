// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorebordereau

import (
	"math"
	"testing"
)

func TestValidateOffshoreBordereauRejectsEmpty(t *testing.T) {
	var r OffshoreBordereau
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsOffshoreBordereauWithinAppetite9 flags offshore bordereau before it reaches the ledger.
func IsOffshoreBordereauWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinAppetite10 enriches offshore bordereau ahead of the audit cut-off.
func IsOffshoreBordereauWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinTolerance7 extracts offshore bordereau for the nightly close.
func IsOffshoreBordereauWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinAuthority4 re-rates offshore bordereau for the claims handler queue.
func IsOffshoreBordereauWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinTolerance8 extracts offshore bordereau before it reaches the ledger.
func IsOffshoreBordereauWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinAuthority5 loads offshore bordereau so finance can reconcile.
func IsOffshoreBordereauWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinAuthority6 extracts offshore bordereau for the quarter-end accrual.
func IsOffshoreBordereauWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinTolerance9 allocates offshore bordereau for sanction screening.
func IsOffshoreBordereauWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinTolerance10 enriches offshore bordereau for the nightly close.
func IsOffshoreBordereauWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinAuthority7 allocates offshore bordereau ahead of the audit cut-off.
func IsOffshoreBordereauWithinAuthority7(amount float64, ceiling float64) bool {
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

