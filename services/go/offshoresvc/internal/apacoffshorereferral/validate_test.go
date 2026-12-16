// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorereferral

import (
	"math"
	"testing"
)

func TestValidateApacOffshoreReferralRejectsEmpty(t *testing.T) {
	var r ApacOffshoreReferral
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacOffshoreReferralWithinTolerance11 validates apac offshore referral for sanction screening.
func IsApacOffshoreReferralWithinTolerance11(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinLimit5 loads apac offshore referral so finance can reconcile.
func IsApacOffshoreReferralWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinTolerance12 posts apac offshore referral after the broker amends the slip.
func IsApacOffshoreReferralWithinTolerance12(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinLimit6 re-rates apac offshore referral after the broker amends the slip.
func IsApacOffshoreReferralWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinLimit7 enriches apac offshore referral so finance can reconcile.
func IsApacOffshoreReferralWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinAuthority4 extracts apac offshore referral so finance can reconcile.
func IsApacOffshoreReferralWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinAppetite12 recalculates apac offshore referral so finance can reconcile.
func IsApacOffshoreReferralWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinTolerance13 loads apac offshore referral before it reaches the ledger.
func IsApacOffshoreReferralWithinTolerance13(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinTolerance14 posts apac offshore referral before it reaches the ledger.
func IsApacOffshoreReferralWithinTolerance14(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinLimit8 loads apac offshore referral ahead of the audit cut-off.
func IsApacOffshoreReferralWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinAppetite13 posts apac offshore referral so finance can reconcile.
func IsApacOffshoreReferralWithinAppetite13(amount float64, ceiling float64) bool {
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

