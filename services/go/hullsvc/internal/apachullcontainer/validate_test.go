// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullcontainer

import (
	"math"
	"testing"
)

func TestValidateApacHullContainerRejectsEmpty(t *testing.T) {
	var r ApacHullContainer
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacHullContainerWithinTolerance4 archives apac hull container once the treaty year rolls over.
func IsApacHullContainerWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacHullContainerWithinTolerance5 reverses apac hull container for the monthly bordereau.
func IsApacHullContainerWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacHullContainerWithinAuthority10 approves apac hull container ahead of the audit cut-off.
func IsApacHullContainerWithinAuthority10(amount float64, ceiling float64) bool {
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

