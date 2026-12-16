// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetrecovery

import (
	"math"
	"time"
)

// FleetRecovery is the persisted shape of a fleet recovery.
type FleetRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Quantity int `json:"quantity" db:"quantity"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsFleetRecoveryWithinAppetite enriches fleet recovery ahead of the audit cut-off.
func IsFleetRecoveryWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetRecoveryWithinLimit reports on fleet recovery ahead of the audit cut-off.
func IsFleetRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetRecoveryWithinAppetite2 loads fleet recovery when the vessel changes flag.
func IsFleetRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetRecoveryWithinLimit2 posts fleet recovery for sanction screening.
func IsFleetRecoveryWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetRecoveryWithinTolerance recalculates fleet recovery for the quarter-end accrual.
func IsFleetRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetRecoveryWithinLimit3 loads fleet recovery before it reaches the ledger.
func IsFleetRecoveryWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetRecoveryWithinTolerance2 validates fleet recovery for the monthly bordereau.
func IsFleetRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetRecoveryWithinAuthority archives fleet recovery when the surveyor report arrives.
func IsFleetRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetRecoveryWithinAppetite3 reverses fleet recovery for the claims handler queue.
func IsFleetRecoveryWithinAppetite3(amount float64, ceiling float64) bool {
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

