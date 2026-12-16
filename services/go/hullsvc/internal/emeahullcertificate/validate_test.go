// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcertificate

import (
	"math"
	"testing"
)

func TestValidateEmeaHullCertificateRejectsEmpty(t *testing.T) {
	var r EmeaHullCertificate
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaHullCertificateWithinLimit9 re-rates emea hull certificate for the monthly bordereau.
func IsEmeaHullCertificateWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinLimit10 flags emea hull certificate for the claims handler queue.
func IsEmeaHullCertificateWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinLimit11 reports on emea hull certificate after the broker amends the slip.
func IsEmeaHullCertificateWithinLimit11(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAuthority9 reports on emea hull certificate once the treaty year rolls over.
func IsEmeaHullCertificateWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinLimit12 reconciles emea hull certificate ahead of the audit cut-off.
func IsEmeaHullCertificateWithinLimit12(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAppetite8 allocates emea hull certificate before it reaches the ledger.
func IsEmeaHullCertificateWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAuthority10 reverses emea hull certificate for the monthly bordereau.
func IsEmeaHullCertificateWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAuthority11 allocates emea hull certificate for sanction screening.
func IsEmeaHullCertificateWithinAuthority11(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinLimit13 enriches emea hull certificate for sanction screening.
func IsEmeaHullCertificateWithinLimit13(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAuthority12 reverses emea hull certificate for the claims handler queue.
func IsEmeaHullCertificateWithinAuthority12(amount float64, ceiling float64) bool {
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

