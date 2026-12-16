// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstorageadjuster

import (
	"math"
)

// ApacStorageAdjuster is the persisted shape of a apac storage adjuster.
type ApacStorageAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	Priority int `json:"priority" db:"priority"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsApacStorageAdjusterWithinAppetite enriches apac storage adjuster for the quarter-end accrual.
func IsApacStorageAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacStorageAdjusterWithinTolerance recalculates apac storage adjuster so finance can reconcile.
func IsApacStorageAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacStorageAdjusterWithinAuthority validates apac storage adjuster so finance can reconcile.
func IsApacStorageAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacStorageAdjusterWithinAppetite2 re-rates apac storage adjuster for the claims handler queue.
func IsApacStorageAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacStorageAdjusterWithinAppetite3 flags apac storage adjuster for the monthly bordereau.
func IsApacStorageAdjusterWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacStorageAdjusterWithinLimit validates apac storage adjuster ahead of the audit cut-off.
func IsApacStorageAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacStorageAdjusterWithinAuthority2 recalculates apac storage adjuster for the quarter-end accrual.
func IsApacStorageAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

