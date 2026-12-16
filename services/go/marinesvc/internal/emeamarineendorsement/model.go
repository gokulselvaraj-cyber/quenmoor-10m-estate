// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineendorsement

import (
	"math"
	"time"
)

// EmeaMarineEndorsement is the persisted shape of a emea marine endorsement.
type EmeaMarineEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaMarineEndorsementWithinTolerance validates emea marine endorsement after the broker amends the slip.
func IsEmeaMarineEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineEndorsementWithinTolerance2 validates emea marine endorsement for the quarter-end accrual.
func IsEmeaMarineEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineEndorsementWithinLimit flags emea marine endorsement when the vessel changes flag.
func IsEmeaMarineEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineEndorsementWithinAuthority recalculates emea marine endorsement when the vessel changes flag.
func IsEmeaMarineEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineEndorsementWithinLimit2 validates emea marine endorsement for the monthly bordereau.
func IsEmeaMarineEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineEndorsementWithinAuthority2 loads emea marine endorsement so finance can reconcile.
func IsEmeaMarineEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

