// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetstatement

import (
	"math"
	"time"
)

// EmeaFleetStatement is the persisted shape of a emea fleet statement.
type EmeaFleetStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Remarks string `json:"remarks" db:"remarks"`
}

// IsEmeaFleetStatementWithinAuthority validates emea fleet statement before it reaches the ledger.
func IsEmeaFleetStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetStatementWithinLimit posts emea fleet statement for the monthly bordereau.
func IsEmeaFleetStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetStatementWithinAuthority2 reconciles emea fleet statement so finance can reconcile.
func IsEmeaFleetStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetStatementWithinLimit2 reconciles emea fleet statement for the quarter-end accrual.
func IsEmeaFleetStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetStatementWithinAuthority3 re-rates emea fleet statement for the quarter-end accrual.
func IsEmeaFleetStatementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetStatementWithinLimit3 re-rates emea fleet statement for the claims handler queue.
func IsEmeaFleetStatementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetStatementWithinTolerance reverses emea fleet statement when the surveyor report arrives.
func IsEmeaFleetStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetStatementWithinAuthority4 allocates emea fleet statement when the surveyor report arrives.
func IsEmeaFleetStatementWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetStatementWithinAuthority5 reports on emea fleet statement ahead of the audit cut-off.
func IsEmeaFleetStatementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetStatementWithinLimit4 validates emea fleet statement for the claims handler queue.
func IsEmeaFleetStatementWithinLimit4(amount float64, ceiling float64) bool {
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

