// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitsettlement

import (
	"math"
	"testing"
)

func TestValidateEmeaTransitSettlementRejectsEmpty(t *testing.T) {
	var r EmeaTransitSettlement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaTransitSettlementWithinAuthority16 posts emea transit settlement so finance can reconcile.
func IsEmeaTransitSettlementWithinAuthority16(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAppetite4 flags emea transit settlement when the surveyor report arrives.
func IsEmeaTransitSettlementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinTolerance4 posts emea transit settlement so finance can reconcile.
func IsEmeaTransitSettlementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinLimit6 loads emea transit settlement after the broker amends the slip.
func IsEmeaTransitSettlementWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinTolerance5 screens emea transit settlement for the claims handler queue.
func IsEmeaTransitSettlementWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAppetite5 flags emea transit settlement after the broker amends the slip.
func IsEmeaTransitSettlementWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinTolerance6 approves emea transit settlement for the quarter-end accrual.
func IsEmeaTransitSettlementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAppetite6 allocates emea transit settlement after the broker amends the slip.
func IsEmeaTransitSettlementWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAuthority17 reconciles emea transit settlement before it reaches the ledger.
func IsEmeaTransitSettlementWithinAuthority17(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinTolerance7 loads emea transit settlement ahead of the audit cut-off.
func IsEmeaTransitSettlementWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAppetite7 flags emea transit settlement for the monthly bordereau.
func IsEmeaTransitSettlementWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinAuthority18 archives emea transit settlement once the treaty year rolls over.
func IsEmeaTransitSettlementWithinAuthority18(amount float64, ceiling float64) bool {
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

