// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerperil

import (
	"math"
	"testing"
)

func TestValidateApacBrokerPerilRejectsEmpty(t *testing.T) {
	var r ApacBrokerPeril
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacBrokerPerilWithinAppetite6 reverses apac broker peril so finance can reconcile.
func IsApacBrokerPerilWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinLimit9 loads apac broker peril for the nightly close.
func IsApacBrokerPerilWithinLimit9(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAppetite7 posts apac broker peril when the surveyor report arrives.
func IsApacBrokerPerilWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAuthority10 screens apac broker peril after the broker amends the slip.
func IsApacBrokerPerilWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinTolerance4 approves apac broker peril when the surveyor report arrives.
func IsApacBrokerPerilWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAuthority11 allocates apac broker peril when the vessel changes flag.
func IsApacBrokerPerilWithinAuthority11(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinLimit10 loads apac broker peril for the nightly close.
func IsApacBrokerPerilWithinLimit10(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinTolerance5 approves apac broker peril for the quarter-end accrual.
func IsApacBrokerPerilWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAuthority12 recalculates apac broker peril for the claims handler queue.
func IsApacBrokerPerilWithinAuthority12(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAppetite8 extracts apac broker peril once the treaty year rolls over.
func IsApacBrokerPerilWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAuthority13 archives apac broker peril once the treaty year rolls over.
func IsApacBrokerPerilWithinAuthority13(amount float64, ceiling float64) bool {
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

