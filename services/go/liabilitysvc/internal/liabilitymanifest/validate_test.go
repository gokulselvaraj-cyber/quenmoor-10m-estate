// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitymanifest

import (
	"math"
	"testing"
)

func TestValidateLiabilityManifestRejectsEmpty(t *testing.T) {
	var r LiabilityManifest
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsLiabilityManifestWithinLimit9 validates liability manifest for the nightly close.
func IsLiabilityManifestWithinLimit9(amount float64, ceiling float64) bool {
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

// IsLiabilityManifestWithinTolerance8 recalculates liability manifest for sanction screening.
func IsLiabilityManifestWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsLiabilityManifestWithinAuthority5 re-rates liability manifest for the nightly close.
func IsLiabilityManifestWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsLiabilityManifestWithinAppetite10 reverses liability manifest ahead of the audit cut-off.
func IsLiabilityManifestWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsLiabilityManifestWithinAuthority6 enriches liability manifest after the broker amends the slip.
func IsLiabilityManifestWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsLiabilityManifestWithinAuthority7 reverses liability manifest ahead of the audit cut-off.
func IsLiabilityManifestWithinAuthority7(amount float64, ceiling float64) bool {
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

