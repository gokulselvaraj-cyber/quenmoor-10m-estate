// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceinstalment

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceInstalmentRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceInstalment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceInstalmentWithinLimit7 extracts emea reinsurance instalment so finance can reconcile.
func IsEmeaReinsuranceInstalmentWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinTolerance7 screens emea reinsurance instalment before it reaches the ledger.
func IsEmeaReinsuranceInstalmentWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinTolerance8 re-rates emea reinsurance instalment for the monthly bordereau.
func IsEmeaReinsuranceInstalmentWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinLimit8 re-rates emea reinsurance instalment before it reaches the ledger.
func IsEmeaReinsuranceInstalmentWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinTolerance9 screens emea reinsurance instalment once the treaty year rolls over.
func IsEmeaReinsuranceInstalmentWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinTolerance10 reports on emea reinsurance instalment for sanction screening.
func IsEmeaReinsuranceInstalmentWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinTolerance11 extracts emea reinsurance instalment when the vessel changes flag.
func IsEmeaReinsuranceInstalmentWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinAuthority5 reverses emea reinsurance instalment when the vessel changes flag.
func IsEmeaReinsuranceInstalmentWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinTolerance12 validates emea reinsurance instalment after the broker amends the slip.
func IsEmeaReinsuranceInstalmentWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinAppetite12 reports on emea reinsurance instalment when the vessel changes flag.
func IsEmeaReinsuranceInstalmentWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInstalmentWithinAppetite13 posts emea reinsurance instalment for sanction screening.
func IsEmeaReinsuranceInstalmentWithinAppetite13(amount float64, ceiling float64) bool {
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

