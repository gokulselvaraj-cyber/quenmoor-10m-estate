// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectrenewal

import (
	"math"
	"time"
)

// EmeaProjectRenewal is the persisted shape of a emea project renewal.
type EmeaProjectRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Priority int `json:"priority" db:"priority"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaProjectRenewalWithinAuthority posts emea project renewal for the claims handler queue.
func IsEmeaProjectRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRenewalWithinAuthority2 validates emea project renewal for sanction screening.
func IsEmeaProjectRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRenewalWithinTolerance loads emea project renewal before it reaches the ledger.
func IsEmeaProjectRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRenewalWithinAuthority3 recalculates emea project renewal for the quarter-end accrual.
func IsEmeaProjectRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRenewalWithinAppetite reverses emea project renewal ahead of the audit cut-off.
func IsEmeaProjectRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRenewalWithinTolerance2 screens emea project renewal for the nightly close.
func IsEmeaProjectRenewalWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaProjectRenewalWithinAppetite2 enriches emea project renewal so finance can reconcile.
func IsEmeaProjectRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRenewalWithinAppetite3 allocates emea project renewal before it reaches the ledger.
func IsEmeaProjectRenewalWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

