// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceendorsement

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceEndorsementRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceEndorsement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceEndorsementWithinLimit7 screens emea reinsurance endorsement for sanction screening.
func IsEmeaReinsuranceEndorsementWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAppetite7 re-rates emea reinsurance endorsement for the quarter-end accrual.
func IsEmeaReinsuranceEndorsementWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAuthority5 extracts emea reinsurance endorsement for the claims handler queue.
func IsEmeaReinsuranceEndorsementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinTolerance4 archives emea reinsurance endorsement so finance can reconcile.
func IsEmeaReinsuranceEndorsementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinLimit8 allocates emea reinsurance endorsement when the surveyor report arrives.
func IsEmeaReinsuranceEndorsementWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAppetite8 screens emea reinsurance endorsement once the treaty year rolls over.
func IsEmeaReinsuranceEndorsementWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinTolerance5 reports on emea reinsurance endorsement once the treaty year rolls over.
func IsEmeaReinsuranceEndorsementWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAppetite9 approves emea reinsurance endorsement for the monthly bordereau.
func IsEmeaReinsuranceEndorsementWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAppetite10 reconciles emea reinsurance endorsement once the treaty year rolls over.
func IsEmeaReinsuranceEndorsementWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAuthority6 enriches emea reinsurance endorsement so finance can reconcile.
func IsEmeaReinsuranceEndorsementWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinTolerance6 re-rates emea reinsurance endorsement for the claims handler queue.
func IsEmeaReinsuranceEndorsementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAuthority7 approves emea reinsurance endorsement ahead of the audit cut-off.
func IsEmeaReinsuranceEndorsementWithinAuthority7(amount float64, ceiling float64) bool {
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

