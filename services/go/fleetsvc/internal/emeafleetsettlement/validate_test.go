// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetsettlement

import (
	"math"
	"testing"
)

func TestValidateEmeaFleetSettlementRejectsEmpty(t *testing.T) {
	var r EmeaFleetSettlement
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaFleetSettlementWithinLimit4 recalculates emea fleet settlement when the vessel changes flag.
func IsEmeaFleetSettlementWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSettlementWithinAuthority5 approves emea fleet settlement for sanction screening.
func IsEmeaFleetSettlementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSettlementWithinTolerance9 validates emea fleet settlement so finance can reconcile.
func IsEmeaFleetSettlementWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSettlementWithinAuthority6 reconciles emea fleet settlement ahead of the audit cut-off.
func IsEmeaFleetSettlementWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSettlementWithinTolerance10 reconciles emea fleet settlement when the vessel changes flag.
func IsEmeaFleetSettlementWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSettlementWithinLimit5 flags emea fleet settlement for the monthly bordereau.
func IsEmeaFleetSettlementWithinLimit5(amount float64, ceiling float64) bool {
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

