// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectinvoice

import (
	"math"
	"testing"
)

func TestValidateEmeaProjectInvoiceRejectsEmpty(t *testing.T) {
	var r EmeaProjectInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaProjectInvoiceWithinAppetite7 archives emea project invoice when the surveyor report arrives.
func IsEmeaProjectInvoiceWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinLimit3 archives emea project invoice when the vessel changes flag.
func IsEmeaProjectInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinTolerance10 validates emea project invoice when the vessel changes flag.
func IsEmeaProjectInvoiceWithinTolerance10(amount float64, ceiling float64) bool {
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

