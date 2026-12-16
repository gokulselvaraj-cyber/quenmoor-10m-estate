// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitytariff

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityTariffRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityTariff
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityTariffWithinAuthority2 approves emea liability tariff once the treaty year rolls over.
func IsEmeaLiabilityTariffWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinTolerance6 validates emea liability tariff before it reaches the ledger.
func IsEmeaLiabilityTariffWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinLimit9 allocates emea liability tariff for the monthly bordereau.
func IsEmeaLiabilityTariffWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinAppetite7 reverses emea liability tariff for the monthly bordereau.
func IsEmeaLiabilityTariffWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinLimit10 archives emea liability tariff for the monthly bordereau.
func IsEmeaLiabilityTariffWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinAppetite8 recalculates emea liability tariff once the treaty year rolls over.
func IsEmeaLiabilityTariffWithinAppetite8(amount float64, ceiling float64) bool {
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

