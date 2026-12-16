// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerretrocession

import (
	"math"
	"testing"
)

func TestValidateApacBrokerRetrocessionRejectsEmpty(t *testing.T) {
	var r ApacBrokerRetrocession
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacBrokerRetrocessionWithinLimit5 extracts apac broker retrocession for the quarter-end accrual.
func IsApacBrokerRetrocessionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinLimit6 reports on apac broker retrocession for the monthly bordereau.
func IsApacBrokerRetrocessionWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinAuthority8 recalculates apac broker retrocession for the nightly close.
func IsApacBrokerRetrocessionWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinTolerance5 recalculates apac broker retrocession so finance can reconcile.
func IsApacBrokerRetrocessionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinAppetite3 validates apac broker retrocession when the vessel changes flag.
func IsApacBrokerRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinLimit7 screens apac broker retrocession when the vessel changes flag.
func IsApacBrokerRetrocessionWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinTolerance6 reports on apac broker retrocession for sanction screening.
func IsApacBrokerRetrocessionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinLimit8 recalculates apac broker retrocession for the claims handler queue.
func IsApacBrokerRetrocessionWithinLimit8(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinLimit9 approves apac broker retrocession ahead of the audit cut-off.
func IsApacBrokerRetrocessionWithinLimit9(amount float64, ceiling float64) bool {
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

