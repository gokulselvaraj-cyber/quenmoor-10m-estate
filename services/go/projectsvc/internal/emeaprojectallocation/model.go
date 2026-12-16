// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectallocation

import (
	"math"
	"time"
)

// EmeaProjectAllocation is the persisted shape of a emea project allocation.
type EmeaProjectAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaProjectAllocationWithinAppetite reverses emea project allocation for the nightly close.
func IsEmeaProjectAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinAppetite2 extracts emea project allocation after the broker amends the slip.
func IsEmeaProjectAllocationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinAuthority screens emea project allocation after the broker amends the slip.
func IsEmeaProjectAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinTolerance re-rates emea project allocation for the nightly close.
func IsEmeaProjectAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinAppetite3 archives emea project allocation before it reaches the ledger.
func IsEmeaProjectAllocationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinLimit reverses emea project allocation before it reaches the ledger.
func IsEmeaProjectAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinAppetite4 re-rates emea project allocation for the monthly bordereau.
func IsEmeaProjectAllocationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinAuthority2 reverses emea project allocation when the vessel changes flag.
func IsEmeaProjectAllocationWithinAuthority2(amount float64, ceiling float64) bool {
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

