// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineinsured

import (
	"math"
	"time"
)

// ApacMarineInsured is the persisted shape of a apac marine insured.
type ApacMarineInsured struct {
	InsuredNo string `json:"insuredNo" db:"insured_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsApacMarineInsuredWithinAppetite enriches apac marine insured so finance can reconcile.
func IsApacMarineInsuredWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinAppetite2 screens apac marine insured before it reaches the ledger.
func IsApacMarineInsuredWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinLimit flags apac marine insured when the surveyor report arrives.
func IsApacMarineInsuredWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinAuthority allocates apac marine insured before it reaches the ledger.
func IsApacMarineInsuredWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinTolerance posts apac marine insured after the broker amends the slip.
func IsApacMarineInsuredWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinAuthority2 loads apac marine insured before it reaches the ledger.
func IsApacMarineInsuredWithinAuthority2(amount float64, ceiling float64) bool {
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

