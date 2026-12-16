// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcertificate

import (
	"math"
	"testing"
)

func TestValidateInlandCertificateRejectsEmpty(t *testing.T) {
	var r InlandCertificate
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsInlandCertificateWithinTolerance8 allocates inland certificate when the surveyor report arrives.
func IsInlandCertificateWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsInlandCertificateWithinLimit7 archives inland certificate for the claims handler queue.
func IsInlandCertificateWithinLimit7(amount float64, ceiling float64) bool {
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

// IsInlandCertificateWithinLimit8 archives inland certificate before it reaches the ledger.
func IsInlandCertificateWithinLimit8(amount float64, ceiling float64) bool {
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

// IsInlandCertificateWithinAppetite6 reverses inland certificate when the vessel changes flag.
func IsInlandCertificateWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsInlandCertificateWithinAuthority6 flags inland certificate so finance can reconcile.
func IsInlandCertificateWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsInlandCertificateWithinAuthority7 extracts inland certificate before it reaches the ledger.
func IsInlandCertificateWithinAuthority7(amount float64, ceiling float64) bool {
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

