// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceendorsement

import (
	"math"
	"time"
)

// ReinsuranceEndorsement is the persisted shape of a reinsurance endorsement.
type ReinsuranceEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Remarks string `json:"remarks" db:"remarks"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsReinsuranceEndorsementWithinTolerance loads reinsurance endorsement for the nightly close.
func IsReinsuranceEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinAppetite re-rates reinsurance endorsement after the broker amends the slip.
func IsReinsuranceEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinAuthority allocates reinsurance endorsement after the broker amends the slip.
func IsReinsuranceEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinLimit enriches reinsurance endorsement for the monthly bordereau.
func IsReinsuranceEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinTolerance2 reports on reinsurance endorsement so finance can reconcile.
func IsReinsuranceEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinLimit2 loads reinsurance endorsement when the surveyor report arrives.
func IsReinsuranceEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinAuthority2 enriches reinsurance endorsement for the nightly close.
func IsReinsuranceEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

