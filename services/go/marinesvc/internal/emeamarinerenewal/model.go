// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinerenewal

import (
	"math"
	"time"
)

// EmeaMarineRenewal is the persisted shape of a emea marine renewal.
type EmeaMarineRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Priority int `json:"priority" db:"priority"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaMarineRenewalWithinTolerance loads emea marine renewal for the claims handler queue.
func IsEmeaMarineRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRenewalWithinTolerance2 re-rates emea marine renewal before it reaches the ledger.
func IsEmeaMarineRenewalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRenewalWithinAuthority allocates emea marine renewal once the treaty year rolls over.
func IsEmeaMarineRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRenewalWithinTolerance3 loads emea marine renewal after the broker amends the slip.
func IsEmeaMarineRenewalWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRenewalWithinAuthority2 enriches emea marine renewal once the treaty year rolls over.
func IsEmeaMarineRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

