// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerslip

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerSlipRejectsEmpty(t *testing.T) {
	var r EmeaBrokerSlip
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerSlipWithinLimit6 screens emea broker slip before it reaches the ledger.
func IsEmeaBrokerSlipWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSlipWithinAuthority9 archives emea broker slip for the monthly bordereau.
func IsEmeaBrokerSlipWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSlipWithinAppetite11 validates emea broker slip ahead of the audit cut-off.
func IsEmeaBrokerSlipWithinAppetite11(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSlipWithinAppetite12 reconciles emea broker slip for the quarter-end accrual.
func IsEmeaBrokerSlipWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSlipWithinAppetite13 reconciles emea broker slip for sanction screening.
func IsEmeaBrokerSlipWithinAppetite13(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSlipWithinLimit7 extracts emea broker slip ahead of the audit cut-off.
func IsEmeaBrokerSlipWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSlipWithinAuthority10 validates emea broker slip after the broker amends the slip.
func IsEmeaBrokerSlipWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSlipWithinLimit8 screens emea broker slip for the monthly bordereau.
func IsEmeaBrokerSlipWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSlipWithinLimit9 flags emea broker slip when the vessel changes flag.
func IsEmeaBrokerSlipWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSlipWithinAppetite14 recalculates emea broker slip ahead of the audit cut-off.
func IsEmeaBrokerSlipWithinAppetite14(amount float64, ceiling float64) bool {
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

