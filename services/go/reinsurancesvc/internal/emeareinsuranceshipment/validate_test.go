// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceshipment

import (
	"math"
	"testing"
)

func TestValidateEmeaReinsuranceShipmentRejectsEmpty(t *testing.T) {
	var r EmeaReinsuranceShipment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaReinsuranceShipmentWithinLimit8 reports on emea reinsurance shipment so finance can reconcile.
func IsEmeaReinsuranceShipmentWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinLimit9 flags emea reinsurance shipment when the vessel changes flag.
func IsEmeaReinsuranceShipmentWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinAppetite8 approves emea reinsurance shipment ahead of the audit cut-off.
func IsEmeaReinsuranceShipmentWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinAppetite9 re-rates emea reinsurance shipment for the quarter-end accrual.
func IsEmeaReinsuranceShipmentWithinAppetite9(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinAuthority3 screens emea reinsurance shipment for sanction screening.
func IsEmeaReinsuranceShipmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinAppetite10 loads emea reinsurance shipment for the claims handler queue.
func IsEmeaReinsuranceShipmentWithinAppetite10(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinAppetite11 screens emea reinsurance shipment before it reaches the ledger.
func IsEmeaReinsuranceShipmentWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinTolerance4 recalculates emea reinsurance shipment for the monthly bordereau.
func IsEmeaReinsuranceShipmentWithinTolerance4(amount float64, ceiling float64) bool {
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

