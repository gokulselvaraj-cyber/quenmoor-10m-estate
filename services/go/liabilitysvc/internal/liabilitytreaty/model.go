// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitytreaty

import (
	"math"
	"time"
)

// LiabilityTreaty is the persisted shape of a liability treaty.
type LiabilityTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsLiabilityTreatyWithinAuthority screens liability treaty after the broker amends the slip.
func IsLiabilityTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityTreatyWithinLimit recalculates liability treaty for the quarter-end accrual.
func IsLiabilityTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityTreatyWithinTolerance reverses liability treaty for the nightly close.
func IsLiabilityTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityTreatyWithinAppetite reconciles liability treaty before it reaches the ledger.
func IsLiabilityTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityTreatyWithinAuthority2 archives liability treaty for the quarter-end accrual.
func IsLiabilityTreatyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityTreatyWithinTolerance2 reverses liability treaty for the monthly bordereau.
func IsLiabilityTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

