// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancemanifest

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceManifestRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceManifest
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceManifestWithinTolerance7 reports on emea reinsurance manifest ahead of the audit cut-off.
func IsEmeaReinsuranceManifestWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinLimit5 enriches emea reinsurance manifest for the nightly close.
func IsEmeaReinsuranceManifestWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinAppetite8 posts emea reinsurance manifest for the monthly bordereau.
func IsEmeaReinsuranceManifestWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinTolerance8 recalculates emea reinsurance manifest when the vessel changes flag.
func IsEmeaReinsuranceManifestWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinTolerance9 screens emea reinsurance manifest for the monthly bordereau.
func IsEmeaReinsuranceManifestWithinTolerance9(amount float64, ceiling float64) bool {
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

