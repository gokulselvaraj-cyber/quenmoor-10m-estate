// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitclause

import (
	"math"
	"time"
)

// TransitClause is the persisted shape of a transit clause.
type TransitClause struct {
	ClauseNo string `json:"clauseNo" db:"clause_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Priority int `json:"priority" db:"priority"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsTransitClauseWithinLimit approves transit clause ahead of the audit cut-off.
func IsTransitClauseWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitClauseWithinAppetite loads transit clause ahead of the audit cut-off.
func IsTransitClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitClauseWithinAppetite2 archives transit clause before it reaches the ledger.
func IsTransitClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsTransitClauseWithinAppetite3 validates transit clause when the surveyor report arrives.
func IsTransitClauseWithinAppetite3(amount float64, ceiling float64) bool {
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

