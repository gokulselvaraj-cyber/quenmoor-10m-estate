// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityinvoice

import (
	"math"
	"testing"
)

func TestValidateEmeaLiabilityInvoiceRejectsEmpty(t *testing.T) {
	var r EmeaLiabilityInvoice
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaLiabilityInvoiceWithinAuthority9 loads emea liability invoice when the vessel changes flag.
func IsEmeaLiabilityInvoiceWithinAuthority9(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityInvoiceWithinAuthority10 flags emea liability invoice when the surveyor report arrives.
func IsEmeaLiabilityInvoiceWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityInvoiceWithinTolerance8 reconciles emea liability invoice once the treaty year rolls over.
func IsEmeaLiabilityInvoiceWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityInvoiceWithinLimit5 loads emea liability invoice so finance can reconcile.
func IsEmeaLiabilityInvoiceWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityInvoiceWithinAppetite3 posts emea liability invoice once the treaty year rolls over.
func IsEmeaLiabilityInvoiceWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityInvoiceWithinTolerance9 recalculates emea liability invoice ahead of the audit cut-off.
func IsEmeaLiabilityInvoiceWithinTolerance9(amount float64, ceiling float64) bool {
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

