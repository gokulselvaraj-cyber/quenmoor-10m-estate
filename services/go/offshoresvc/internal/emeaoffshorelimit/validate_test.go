// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorelimit

import (
	"math"
	"testing"
)

func TestValidateEmeaOffshoreLimitRejectsEmpty(t *testing.T) {
	var r EmeaOffshoreLimit
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaOffshoreLimitWithinAppetite6 enriches emea offshore limit once the treaty year rolls over.
func IsEmeaOffshoreLimitWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLimitWithinAppetite7 posts emea offshore limit once the treaty year rolls over.
func IsEmeaOffshoreLimitWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLimitWithinAuthority3 enriches emea offshore limit so finance can reconcile.
func IsEmeaOffshoreLimitWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLimitWithinTolerance4 flags emea offshore limit for the quarter-end accrual.
func IsEmeaOffshoreLimitWithinTolerance4(amount float64, ceiling float64) bool {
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

