// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceadjuster

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceAdjusterRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceAdjuster
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceAdjusterWithinAuthority4 loads emea reinsurance adjuster for the nightly close.
func IsEmeaReinsuranceAdjusterWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinAuthority5 posts emea reinsurance adjuster so finance can reconcile.
func IsEmeaReinsuranceAdjusterWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinAppetite5 loads emea reinsurance adjuster for the monthly bordereau.
func IsEmeaReinsuranceAdjusterWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinAuthority6 reconciles emea reinsurance adjuster for the nightly close.
func IsEmeaReinsuranceAdjusterWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinAuthority7 archives emea reinsurance adjuster for the nightly close.
func IsEmeaReinsuranceAdjusterWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinAppetite6 reports on emea reinsurance adjuster for the monthly bordereau.
func IsEmeaReinsuranceAdjusterWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinLimit8 archives emea reinsurance adjuster so finance can reconcile.
func IsEmeaReinsuranceAdjusterWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinTolerance6 archives emea reinsurance adjuster for the claims handler queue.
func IsEmeaReinsuranceAdjusterWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinAuthority8 recalculates emea reinsurance adjuster for the monthly bordereau.
func IsEmeaReinsuranceAdjusterWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinAppetite7 archives emea reinsurance adjuster when the surveyor report arrives.
func IsEmeaReinsuranceAdjusterWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinLimit9 approves emea reinsurance adjuster for the claims handler queue.
func IsEmeaReinsuranceAdjusterWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAdjusterWithinAuthority9 validates emea reinsurance adjuster when the vessel changes flag.
func IsEmeaReinsuranceAdjusterWithinAuthority9(amount float64, ceiling float64) bool {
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

