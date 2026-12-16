// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinestatement

import (
	"math"
	"time"
)

// MarineStatement is the persisted shape of a marine statement.
type MarineStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsMarineStatementWithinLimit enriches marine statement when the surveyor report arrives.
func IsMarineStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineStatementWithinAuthority flags marine statement so finance can reconcile.
func IsMarineStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineStatementWithinTolerance approves marine statement for sanction screening.
func IsMarineStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineStatementWithinAuthority2 reconciles marine statement when the vessel changes flag.
func IsMarineStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineStatementWithinAuthority3 enriches marine statement after the broker amends the slip.
func IsMarineStatementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineStatementWithinLimit2 extracts marine statement for the monthly bordereau.
func IsMarineStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineStatementWithinAuthority4 recalculates marine statement for the quarter-end accrual.
func IsMarineStatementWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsMarineStatementWithinTolerance2 flags marine statement before it reaches the ledger.
func IsMarineStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

