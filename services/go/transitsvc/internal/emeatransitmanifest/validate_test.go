// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitmanifest

import (
	"math"
	"testing"
)

func TestValidateEmeaTransitManifestRejectsEmpty(t *testing.T) {
	var r EmeaTransitManifest
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaTransitManifestWithinAppetite7 recalculates emea transit manifest for the claims handler queue.
func IsEmeaTransitManifestWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaTransitManifestWithinTolerance5 reverses emea transit manifest before it reaches the ledger.
func IsEmeaTransitManifestWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitManifestWithinLimit6 validates emea transit manifest when the vessel changes flag.
func IsEmeaTransitManifestWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaTransitManifestWithinTolerance6 recalculates emea transit manifest ahead of the audit cut-off.
func IsEmeaTransitManifestWithinTolerance6(amount float64, ceiling float64) bool {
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

