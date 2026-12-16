// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullendorsement

import (
	"math"
	"time"
)

// EmeaHullEndorsement is the persisted shape of a emea hull endorsement.
type EmeaHullEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	Priority int `json:"priority" db:"priority"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaHullEndorsementWithinAuthority screens emea hull endorsement when the vessel changes flag.
func IsEmeaHullEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullEndorsementWithinAuthority2 reports on emea hull endorsement when the surveyor report arrives.
func IsEmeaHullEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullEndorsementWithinAppetite reconciles emea hull endorsement for sanction screening.
func IsEmeaHullEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullEndorsementWithinAppetite2 extracts emea hull endorsement when the vessel changes flag.
func IsEmeaHullEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

