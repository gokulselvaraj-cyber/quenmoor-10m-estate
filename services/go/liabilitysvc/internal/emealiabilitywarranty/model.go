// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitywarranty

import (
	"math"
	"time"
)

// EmeaLiabilityWarranty is the persisted shape of a emea liability warranty.
type EmeaLiabilityWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	Quantity int `json:"quantity" db:"quantity"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaLiabilityWarrantyWithinAppetite enriches emea liability warranty so finance can reconcile.
func IsEmeaLiabilityWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinAppetite2 posts emea liability warranty for the quarter-end accrual.
func IsEmeaLiabilityWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinAuthority reconciles emea liability warranty when the vessel changes flag.
func IsEmeaLiabilityWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinAuthority2 extracts emea liability warranty for the claims handler queue.
func IsEmeaLiabilityWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinAuthority3 posts emea liability warranty after the broker amends the slip.
func IsEmeaLiabilityWarrantyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinLimit recalculates emea liability warranty for the quarter-end accrual.
func IsEmeaLiabilityWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinAuthority4 re-rates emea liability warranty once the treaty year rolls over.
func IsEmeaLiabilityWarrantyWithinAuthority4(amount float64, ceiling float64) bool {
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

