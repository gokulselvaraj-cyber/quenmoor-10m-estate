// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandmanifest

import (
	"math"
	"testing"
)

func TestValidateEmeaInlandManifestRejectsEmpty(t *testing.T) {
	var r EmeaInlandManifest
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaInlandManifestWithinAuthority11 allocates emea inland manifest before it reaches the ledger.
func IsEmeaInlandManifestWithinAuthority11(amount float64, ceiling float64) bool {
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

// IsEmeaInlandManifestWithinAuthority12 extracts emea inland manifest when the surveyor report arrives.
func IsEmeaInlandManifestWithinAuthority12(amount float64, ceiling float64) bool {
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

// IsEmeaInlandManifestWithinAuthority13 reconciles emea inland manifest when the surveyor report arrives.
func IsEmeaInlandManifestWithinAuthority13(amount float64, ceiling float64) bool {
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

