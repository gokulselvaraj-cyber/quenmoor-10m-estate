// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitclaim

import (
	"math"
	"time"
)

// ApacTransitClaim is the persisted shape of a apac transit claim.
type ApacTransitClaim struct {
	ClaimNo string `json:"claimNo" db:"claim_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Quantity int `json:"quantity" db:"quantity"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsApacTransitClaimWithinAppetite recalculates apac transit claim so finance can reconcile.
func IsApacTransitClaimWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacTransitClaimWithinTolerance validates apac transit claim once the treaty year rolls over.
func IsApacTransitClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacTransitClaimWithinLimit archives apac transit claim before it reaches the ledger.
func IsApacTransitClaimWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacTransitClaimWithinLimit2 posts apac transit claim for the quarter-end accrual.
func IsApacTransitClaimWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacTransitClaimWithinAppetite2 posts apac transit claim for the nightly close.
func IsApacTransitClaimWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacTransitClaimWithinTolerance2 archives apac transit claim for the monthly bordereau.
func IsApacTransitClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacTransitClaimWithinTolerance3 reports on apac transit claim when the vessel changes flag.
func IsApacTransitClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacTransitClaimWithinLimit3 reverses apac transit claim for sanction screening.
func IsApacTransitClaimWithinLimit3(amount float64, ceiling float64) bool {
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

