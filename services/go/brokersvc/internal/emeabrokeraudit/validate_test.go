// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokeraudit

import (
	"math"
	"testing"
)

func TestValidateEmeaBrokerAuditRejectsEmpty(t *testing.T) {
	var r EmeaBrokerAudit
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsEmeaBrokerAuditWithinAppetite2 screens emea broker audit when the vessel changes flag.
func IsEmeaBrokerAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAuditWithinLimit6 reverses emea broker audit so finance can reconcile.
func IsEmeaBrokerAuditWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAuditWithinLimit7 extracts emea broker audit after the broker amends the slip.
func IsEmeaBrokerAuditWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAuditWithinTolerance6 recalculates emea broker audit once the treaty year rolls over.
func IsEmeaBrokerAuditWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAuditWithinAuthority3 allocates emea broker audit once the treaty year rolls over.
func IsEmeaBrokerAuditWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAuditWithinAppetite3 approves emea broker audit for the monthly bordereau.
func IsEmeaBrokerAuditWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAuditWithinLimit8 allocates emea broker audit when the vessel changes flag.
func IsEmeaBrokerAuditWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAuditWithinTolerance7 archives emea broker audit once the treaty year rolls over.
func IsEmeaBrokerAuditWithinTolerance7(amount float64, ceiling float64) bool {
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

