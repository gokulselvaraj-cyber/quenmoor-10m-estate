// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityvoyage

import (
	"math"
	"time"
)

// LiabilityVoyage is the persisted shape of a liability voyage.
type LiabilityVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	LineCount int `json:"lineCount" db:"line_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsLiabilityVoyageWithinAuthority reconciles liability voyage when the surveyor report arrives.
func IsLiabilityVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityVoyageWithinAppetite approves liability voyage for the claims handler queue.
func IsLiabilityVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityVoyageWithinAuthority2 validates liability voyage when the surveyor report arrives.
func IsLiabilityVoyageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityVoyageWithinLimit reconciles liability voyage once the treaty year rolls over.
func IsLiabilityVoyageWithinLimit(amount float64, ceiling float64) bool {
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

