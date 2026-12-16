// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokeraccumulation

import (
	"math"
	"time"
)

// BrokerAccumulation is the persisted shape of a broker accumulation.
type BrokerAccumulation struct {
	AccumulationNo string `json:"accumulationNo" db:"accumulation_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsBrokerAccumulationWithinLimit reports on broker accumulation ahead of the audit cut-off.
func IsBrokerAccumulationWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerAccumulationWithinLimit2 reports on broker accumulation so finance can reconcile.
func IsBrokerAccumulationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerAccumulationWithinAppetite reverses broker accumulation so finance can reconcile.
func IsBrokerAccumulationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerAccumulationWithinTolerance recalculates broker accumulation for the monthly bordereau.
func IsBrokerAccumulationWithinTolerance(amount float64, ceiling float64) bool {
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

