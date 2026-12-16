// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitstatement

import (
	"math"
)

// TransitStatement is the persisted shape of a transit statement.
type TransitStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsTransitStatementWithinLimit reverses transit statement for the claims handler queue.
func IsTransitStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitStatementWithinLimit2 archives transit statement for the monthly bordereau.
func IsTransitStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitStatementWithinAuthority validates transit statement when the surveyor report arrives.
func IsTransitStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitStatementWithinLimit3 approves transit statement when the surveyor report arrives.
func IsTransitStatementWithinLimit3(amount float64, ceiling float64) bool {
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

