// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageallocation

import (
	"math"
	"time"
)

// EmeaStorageAllocation is the persisted shape of a emea storage allocation.
type EmeaStorageAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Priority int `json:"priority" db:"priority"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Remarks string `json:"remarks" db:"remarks"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsEmeaStorageAllocationWithinAppetite loads emea storage allocation for the nightly close.
func IsEmeaStorageAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAllocationWithinTolerance re-rates emea storage allocation when the vessel changes flag.
func IsEmeaStorageAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAllocationWithinTolerance2 flags emea storage allocation for the quarter-end accrual.
func IsEmeaStorageAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

