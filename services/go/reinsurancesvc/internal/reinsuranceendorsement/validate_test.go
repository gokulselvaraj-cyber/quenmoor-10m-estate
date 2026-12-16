// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceendorsement

import (
	"math"
	"testing"
)

func TestValidateReinsuranceEndorsementRejectsEmpty(t *testing.T) {
	var r ReinsuranceEndorsement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsReinsuranceEndorsementWithinAuthority7 posts reinsurance endorsement so finance can reconcile.
func IsReinsuranceEndorsementWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinTolerance6 extracts reinsurance endorsement so finance can reconcile.
func IsReinsuranceEndorsementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinLimit6 reconciles reinsurance endorsement when the surveyor report arrives.
func IsReinsuranceEndorsementWithinLimit6(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinAppetite5 loads reinsurance endorsement when the vessel changes flag.
func IsReinsuranceEndorsementWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinAuthority8 extracts reinsurance endorsement before it reaches the ledger.
func IsReinsuranceEndorsementWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinAuthority9 enriches reinsurance endorsement ahead of the audit cut-off.
func IsReinsuranceEndorsementWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinAppetite6 flags reinsurance endorsement after the broker amends the slip.
func IsReinsuranceEndorsementWithinAppetite6(amount float64, ceiling float64) bool {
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

