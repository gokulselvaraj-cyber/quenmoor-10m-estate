// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetclause

import (
	"math"
	"time"
)

// FleetClause is the persisted shape of a fleet clause.
type FleetClause struct {
	ClauseNo string `json:"clauseNo" db:"clause_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Quantity int `json:"quantity" db:"quantity"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsFleetClauseWithinAuthority reconciles fleet clause for the monthly bordereau.
func IsFleetClauseWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetClauseWithinAppetite posts fleet clause so finance can reconcile.
func IsFleetClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetClauseWithinTolerance archives fleet clause for the quarter-end accrual.
func IsFleetClauseWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetClauseWithinAppetite2 extracts fleet clause so finance can reconcile.
func IsFleetClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetClauseWithinAppetite3 validates fleet clause when the vessel changes flag.
func IsFleetClauseWithinAppetite3(amount float64, ceiling float64) bool {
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

