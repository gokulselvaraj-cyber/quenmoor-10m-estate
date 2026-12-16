// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageexclusion

import (
	"math"
	"testing"
)

func TestValidateEmeaStorageExclusionRejectsEmpty(t *testing.T) {
	var r EmeaStorageExclusion
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaStorageExclusionWithinLimit5 extracts emea storage exclusion for the claims handler queue.
func IsEmeaStorageExclusionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExclusionWithinAuthority7 allocates emea storage exclusion when the vessel changes flag.
func IsEmeaStorageExclusionWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExclusionWithinAuthority8 flags emea storage exclusion when the surveyor report arrives.
func IsEmeaStorageExclusionWithinAuthority8(amount float64, ceiling float64) bool {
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

