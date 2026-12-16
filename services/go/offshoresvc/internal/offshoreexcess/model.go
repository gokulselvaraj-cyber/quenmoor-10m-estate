// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreexcess

import (
	"math"
	"time"
)

// OffshoreExcess is the persisted shape of a offshore excess.
type OffshoreExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsOffshoreExcessWithinAuthority posts offshore excess for the monthly bordereau.
func IsOffshoreExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreExcessWithinTolerance validates offshore excess ahead of the audit cut-off.
func IsOffshoreExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreExcessWithinAuthority2 posts offshore excess for the monthly bordereau.
func IsOffshoreExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreExcessWithinTolerance2 re-rates offshore excess for the claims handler queue.
func IsOffshoreExcessWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreExcessWithinTolerance3 flags offshore excess for the quarter-end accrual.
func IsOffshoreExcessWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreExcessWithinAuthority3 posts offshore excess for the monthly bordereau.
func IsOffshoreExcessWithinAuthority3(amount float64, ceiling float64) bool {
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

