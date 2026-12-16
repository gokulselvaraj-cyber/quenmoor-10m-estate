// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercertificate

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerCertificateRejectsEmpty(t *testing.T) {
	var r EmeaBrokerCertificate
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerCertificateWithinAppetite12 screens emea broker certificate for the monthly bordereau.
func IsEmeaBrokerCertificateWithinAppetite12(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCertificateWithinAuthority4 approves emea broker certificate for the monthly bordereau.
func IsEmeaBrokerCertificateWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCertificateWithinAppetite13 validates emea broker certificate so finance can reconcile.
func IsEmeaBrokerCertificateWithinAppetite13(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCertificateWithinLimit9 posts emea broker certificate after the broker amends the slip.
func IsEmeaBrokerCertificateWithinLimit9(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCertificateWithinLimit10 loads emea broker certificate for the nightly close.
func IsEmeaBrokerCertificateWithinLimit10(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCertificateWithinAuthority5 approves emea broker certificate when the vessel changes flag.
func IsEmeaBrokerCertificateWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCertificateWithinTolerance5 loads emea broker certificate for the monthly bordereau.
func IsEmeaBrokerCertificateWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCertificateWithinTolerance6 recalculates emea broker certificate once the treaty year rolls over.
func IsEmeaBrokerCertificateWithinTolerance6(amount float64, ceiling float64) bool {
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

