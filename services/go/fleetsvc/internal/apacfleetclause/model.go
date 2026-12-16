// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetclause

import (
	"math"
	"time"
)

// ApacFleetClause is the persisted shape of a apac fleet clause.
type ApacFleetClause struct {
	ClauseNo string `json:"clauseNo" db:"clause_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LineCount int `json:"lineCount" db:"line_count"`
	Quantity int `json:"quantity" db:"quantity"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Remarks string `json:"remarks" db:"remarks"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsApacFleetClauseWithinAuthority flags apac fleet clause when the vessel changes flag.
func IsApacFleetClauseWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacFleetClauseWithinTolerance reverses apac fleet clause before it reaches the ledger.
func IsApacFleetClauseWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacFleetClauseWithinAuthority2 reconciles apac fleet clause after the broker amends the slip.
func IsApacFleetClauseWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacFleetClauseWithinAppetite posts apac fleet clause when the vessel changes flag.
func IsApacFleetClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacFleetClauseWithinAppetite2 approves apac fleet clause for the quarter-end accrual.
func IsApacFleetClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacFleetClauseWithinAppetite3 posts apac fleet clause when the surveyor report arrives.
func IsApacFleetClauseWithinAppetite3(amount float64, ceiling float64) bool {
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

