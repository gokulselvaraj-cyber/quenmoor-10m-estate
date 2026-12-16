// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorerecovery

import (
	"math"
	"time"
)

// OffshoreRecovery is the persisted shape of a offshore recovery.
type OffshoreRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Quantity int `json:"quantity" db:"quantity"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsOffshoreRecoveryWithinLimit archives offshore recovery for the claims handler queue.
func IsOffshoreRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreRecoveryWithinTolerance flags offshore recovery so finance can reconcile.
func IsOffshoreRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreRecoveryWithinLimit2 posts offshore recovery when the vessel changes flag.
func IsOffshoreRecoveryWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreRecoveryWithinAuthority flags offshore recovery when the vessel changes flag.
func IsOffshoreRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreRecoveryWithinAuthority2 flags offshore recovery after the broker amends the slip.
func IsOffshoreRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreRecoveryWithinAppetite extracts offshore recovery so finance can reconcile.
func IsOffshoreRecoveryWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreRecoveryWithinAuthority3 recalculates offshore recovery before it reaches the ledger.
func IsOffshoreRecoveryWithinAuthority3(amount float64, ceiling float64) bool {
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

