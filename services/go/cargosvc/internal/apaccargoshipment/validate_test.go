// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoshipment

import (
	"math"
	"testing"
)

func TestValidateApacCargoShipmentRejectsEmpty(t *testing.T) {
	var r ApacCargoShipment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacCargoShipmentWithinLimit7 reports on apac cargo shipment for the quarter-end accrual.
func IsApacCargoShipmentWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAuthority4 reverses apac cargo shipment ahead of the audit cut-off.
func IsApacCargoShipmentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAppetite7 validates apac cargo shipment when the vessel changes flag.
func IsApacCargoShipmentWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAppetite8 reverses apac cargo shipment for sanction screening.
func IsApacCargoShipmentWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAuthority5 extracts apac cargo shipment for sanction screening.
func IsApacCargoShipmentWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAppetite9 loads apac cargo shipment when the vessel changes flag.
func IsApacCargoShipmentWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinTolerance6 approves apac cargo shipment for sanction screening.
func IsApacCargoShipmentWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinLimit8 posts apac cargo shipment when the surveyor report arrives.
func IsApacCargoShipmentWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAuthority6 loads apac cargo shipment before it reaches the ledger.
func IsApacCargoShipmentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAuthority7 reconciles apac cargo shipment so finance can reconcile.
func IsApacCargoShipmentWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAuthority8 reverses apac cargo shipment ahead of the audit cut-off.
func IsApacCargoShipmentWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAppetite10 loads apac cargo shipment for the claims handler queue.
func IsApacCargoShipmentWithinAppetite10(amount float64, ceiling float64) bool {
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

