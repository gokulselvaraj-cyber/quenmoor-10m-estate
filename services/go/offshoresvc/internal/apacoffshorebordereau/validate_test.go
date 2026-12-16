// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorebordereau

import (
	"math"
	"testing"
)

func TestValidateApacOffshoreBordereauRejectsEmpty(t *testing.T) {
	var r ApacOffshoreBordereau
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacOffshoreBordereauWithinAuthority9 validates apac offshore bordereau so finance can reconcile.
func IsApacOffshoreBordereauWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinTolerance8 extracts apac offshore bordereau so finance can reconcile.
func IsApacOffshoreBordereauWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinAppetite7 reverses apac offshore bordereau for the monthly bordereau.
func IsApacOffshoreBordereauWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinTolerance9 flags apac offshore bordereau once the treaty year rolls over.
func IsApacOffshoreBordereauWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsApacOffshoreBordereauWithinLimit11 loads apac offshore bordereau after the broker amends the slip.
func IsApacOffshoreBordereauWithinLimit11(amount float64, ceiling float64) bool {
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

