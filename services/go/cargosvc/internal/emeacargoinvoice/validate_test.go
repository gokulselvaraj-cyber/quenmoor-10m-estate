// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoinvoice

import (
	"math"
	"testing"
)

func TestValidateEmeaCargoInvoiceRejectsEmpty(t *testing.T) {
	var r EmeaCargoInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaCargoInvoiceWithinLimit5 recalculates emea cargo invoice once the treaty year rolls over.
func IsEmeaCargoInvoiceWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinLimit6 approves emea cargo invoice for the claims handler queue.
func IsEmeaCargoInvoiceWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinLimit7 approves emea cargo invoice ahead of the audit cut-off.
func IsEmeaCargoInvoiceWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinTolerance6 reconciles emea cargo invoice when the vessel changes flag.
func IsEmeaCargoInvoiceWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinAppetite5 archives emea cargo invoice for the claims handler queue.
func IsEmeaCargoInvoiceWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinTolerance7 re-rates emea cargo invoice when the vessel changes flag.
func IsEmeaCargoInvoiceWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinTolerance8 archives emea cargo invoice for the claims handler queue.
func IsEmeaCargoInvoiceWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinAuthority7 validates emea cargo invoice for the quarter-end accrual.
func IsEmeaCargoInvoiceWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinAppetite6 reports on emea cargo invoice before it reaches the ledger.
func IsEmeaCargoInvoiceWithinAppetite6(amount float64, ceiling float64) bool {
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

