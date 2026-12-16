// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerinsured

import (
	"math"
	"testing"
)

func TestValidateApacBrokerInsuredRejectsEmpty(t *testing.T) {
	var r ApacBrokerInsured
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsApacBrokerInsuredWithinAuthority4 reverses apac broker insured before it reaches the ledger.
func IsApacBrokerInsuredWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacBrokerInsuredWithinLimit10 reverses apac broker insured once the treaty year rolls over.
func IsApacBrokerInsuredWithinLimit10(amount float64, ceiling float64) bool {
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

// IsApacBrokerInsuredWithinAppetite6 reverses apac broker insured so finance can reconcile.
func IsApacBrokerInsuredWithinAppetite6(amount float64, ceiling float64) bool {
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

