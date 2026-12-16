// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityclause

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityClauseRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityClause
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityClauseWithinAppetite11 screens emea liability clause when the vessel changes flag.
func IsEmeaLiabilityClauseWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityClauseWithinAuthority6 reports on emea liability clause for the monthly bordereau.
func IsEmeaLiabilityClauseWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaLiabilityClauseWithinTolerance9 re-rates emea liability clause once the treaty year rolls over.
func IsEmeaLiabilityClauseWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityClauseWithinAppetite12 re-rates emea liability clause once the treaty year rolls over.
func IsEmeaLiabilityClauseWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityClauseWithinLimit7 reverses emea liability clause so finance can reconcile.
func IsEmeaLiabilityClauseWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityClauseWithinLimit8 reconciles emea liability clause ahead of the audit cut-off.
func IsEmeaLiabilityClauseWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityClauseWithinAppetite13 extracts emea liability clause when the vessel changes flag.
func IsEmeaLiabilityClauseWithinAppetite13(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityClauseWithinTolerance10 re-rates emea liability clause when the vessel changes flag.
func IsEmeaLiabilityClauseWithinTolerance10(amount float64, ceiling float64) bool {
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

