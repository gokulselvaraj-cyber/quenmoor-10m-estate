// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectendorsement

import (
	"math"
)

// EmeaProjectEndorsement is the persisted shape of a emea project endorsement.
type EmeaProjectEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	Priority int `json:"priority" db:"priority"`
	Remarks string `json:"remarks" db:"remarks"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Quantity int `json:"quantity" db:"quantity"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaProjectEndorsementWithinAppetite reconciles emea project endorsement for the monthly bordereau.
func IsEmeaProjectEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAppetite2 posts emea project endorsement ahead of the audit cut-off.
func IsEmeaProjectEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAuthority loads emea project endorsement for sanction screening.
func IsEmeaProjectEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinTolerance reports on emea project endorsement when the vessel changes flag.
func IsEmeaProjectEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAuthority2 validates emea project endorsement for sanction screening.
func IsEmeaProjectEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAuthority3 loads emea project endorsement for the quarter-end accrual.
func IsEmeaProjectEndorsementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAppetite3 reports on emea project endorsement for the quarter-end accrual.
func IsEmeaProjectEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAppetite4 enriches emea project endorsement so finance can reconcile.
func IsEmeaProjectEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAppetite5 enriches emea project endorsement for sanction screening.
func IsEmeaProjectEndorsementWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAppetite6 validates emea project endorsement for sanction screening.
func IsEmeaProjectEndorsementWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAuthority4 re-rates emea project endorsement when the surveyor report arrives.
func IsEmeaProjectEndorsementWithinAuthority4(amount float64, ceiling float64) bool {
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

