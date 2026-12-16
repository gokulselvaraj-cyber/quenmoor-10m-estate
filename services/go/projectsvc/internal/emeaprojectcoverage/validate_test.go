// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcoverage

import (
	"math"
	"testing"
)

func TestValidateEmeaProjectCoverageRejectsEmpty(t *testing.T) {
	var r EmeaProjectCoverage
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaProjectCoverageWithinLimit7 posts emea project coverage when the vessel changes flag.
func IsEmeaProjectCoverageWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCoverageWithinTolerance7 enriches emea project coverage when the vessel changes flag.
func IsEmeaProjectCoverageWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCoverageWithinAppetite7 reconciles emea project coverage ahead of the audit cut-off.
func IsEmeaProjectCoverageWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCoverageWithinAppetite8 reverses emea project coverage for the claims handler queue.
func IsEmeaProjectCoverageWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCoverageWithinAuthority6 reports on emea project coverage after the broker amends the slip.
func IsEmeaProjectCoverageWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCoverageWithinLimit8 enriches emea project coverage for sanction screening.
func IsEmeaProjectCoverageWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCoverageWithinTolerance8 validates emea project coverage for sanction screening.
func IsEmeaProjectCoverageWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCoverageWithinLimit9 loads emea project coverage after the broker amends the slip.
func IsEmeaProjectCoverageWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCoverageWithinLimit10 reconciles emea project coverage for the claims handler queue.
func IsEmeaProjectCoverageWithinLimit10(amount float64, ceiling float64) bool {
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

