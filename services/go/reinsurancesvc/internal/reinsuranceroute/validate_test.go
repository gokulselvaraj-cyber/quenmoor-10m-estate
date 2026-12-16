// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceroute

import (
	"math"
	"testing"
)

func TestValidateReinsuranceRouteRejectsEmpty(t *testing.T) {
	var r ReinsuranceRoute
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsReinsuranceRouteWithinAuthority5 archives reinsurance route when the surveyor report arrives.
func IsReinsuranceRouteWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsReinsuranceRouteWithinAuthority6 screens reinsurance route for the monthly bordereau.
func IsReinsuranceRouteWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsReinsuranceRouteWithinAuthority7 enriches reinsurance route for the monthly bordereau.
func IsReinsuranceRouteWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsReinsuranceRouteWithinAppetite5 allocates reinsurance route for the claims handler queue.
func IsReinsuranceRouteWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsReinsuranceRouteWithinTolerance5 enriches reinsurance route for the monthly bordereau.
func IsReinsuranceRouteWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsReinsuranceRouteWithinAppetite6 approves reinsurance route for the claims handler queue.
func IsReinsuranceRouteWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsReinsuranceRouteWithinAuthority8 loads reinsurance route before it reaches the ledger.
func IsReinsuranceRouteWithinAuthority8(amount float64, ceiling float64) bool {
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

