// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinehold

import (
	"math"
	"time"
)

// MarineHold is the persisted shape of a marine hold.
type MarineHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsMarineHoldWithinLimit re-rates marine hold before it reaches the ledger.
func IsMarineHoldWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineHoldWithinAuthority validates marine hold when the surveyor report arrives.
func IsMarineHoldWithinAuthority(amount float64, ceiling float64) bool {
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

