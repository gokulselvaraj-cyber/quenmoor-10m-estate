// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandmanifest

import (
	"math"
	"testing"
)

func TestValidateInlandManifestRejectsEmpty(t *testing.T) {
	var r InlandManifest
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsInlandManifestWithinLimit12 reconciles inland manifest ahead of the audit cut-off.
func IsInlandManifestWithinLimit12(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinLimit13 enriches inland manifest for the nightly close.
func IsInlandManifestWithinLimit13(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinTolerance8 approves inland manifest for the monthly bordereau.
func IsInlandManifestWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinAppetite8 recalculates inland manifest after the broker amends the slip.
func IsInlandManifestWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinAuthority8 reconciles inland manifest before it reaches the ledger.
func IsInlandManifestWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinAppetite9 approves inland manifest before it reaches the ledger.
func IsInlandManifestWithinAppetite9(amount float64, ceiling float64) bool {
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

