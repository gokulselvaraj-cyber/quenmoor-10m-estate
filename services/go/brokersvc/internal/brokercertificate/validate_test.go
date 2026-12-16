// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercertificate

import (
	"math"
	"testing"
)

func TestValidateBrokerCertificateRejectsEmpty(t *testing.T) {
	var r BrokerCertificate
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsBrokerCertificateWithinLimit9 approves broker certificate before it reaches the ledger.
func IsBrokerCertificateWithinLimit9(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinTolerance7 enriches broker certificate so finance can reconcile.
func IsBrokerCertificateWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinAuthority8 reconciles broker certificate for the nightly close.
func IsBrokerCertificateWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinTolerance8 approves broker certificate before it reaches the ledger.
func IsBrokerCertificateWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinLimit10 approves broker certificate ahead of the audit cut-off.
func IsBrokerCertificateWithinLimit10(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinAuthority9 loads broker certificate ahead of the audit cut-off.
func IsBrokerCertificateWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinAppetite5 loads broker certificate when the vessel changes flag.
func IsBrokerCertificateWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinTolerance9 allocates broker certificate before it reaches the ledger.
func IsBrokerCertificateWithinTolerance9(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinTolerance10 validates broker certificate for the nightly close.
func IsBrokerCertificateWithinTolerance10(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinLimit11 reports on broker certificate for the nightly close.
func IsBrokerCertificateWithinLimit11(amount float64, ceiling float64) bool {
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

