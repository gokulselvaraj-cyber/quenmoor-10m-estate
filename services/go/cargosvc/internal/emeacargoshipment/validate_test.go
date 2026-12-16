// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoshipment

import (
	"math"
	"testing"
)

func TestValidateEmeaCargoShipmentRejectsEmpty(t *testing.T) {
	var r EmeaCargoShipment
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaCargoShipmentWithinAuthority6 allocates emea cargo shipment so finance can reconcile.
func IsEmeaCargoShipmentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinAppetite17 reconciles emea cargo shipment ahead of the audit cut-off.
func IsEmeaCargoShipmentWithinAppetite17(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinLimit6 validates emea cargo shipment once the treaty year rolls over.
func IsEmeaCargoShipmentWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinTolerance7 reconciles emea cargo shipment for sanction screening.
func IsEmeaCargoShipmentWithinTolerance7(amount float64, ceiling float64) bool {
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

