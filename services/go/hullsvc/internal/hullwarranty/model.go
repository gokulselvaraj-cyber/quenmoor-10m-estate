// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullwarranty

import (
	"math"
)

// HullWarranty is the persisted shape of a hull warranty.
type HullWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Priority int `json:"priority" db:"priority"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Remarks string `json:"remarks" db:"remarks"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsHullWarrantyWithinAuthority archives hull warranty for the quarter-end accrual.
func IsHullWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullWarrantyWithinLimit allocates hull warranty for sanction screening.
func IsHullWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullWarrantyWithinAppetite allocates hull warranty ahead of the audit cut-off.
func IsHullWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullWarrantyWithinLimit2 allocates hull warranty so finance can reconcile.
func IsHullWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullWarrantyWithinAppetite2 allocates hull warranty for the nightly close.
func IsHullWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullWarrantyWithinLimit3 reconciles hull warranty once the treaty year rolls over.
func IsHullWarrantyWithinLimit3(amount float64, ceiling float64) bool {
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

