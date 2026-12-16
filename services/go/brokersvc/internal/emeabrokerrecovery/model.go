// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerrecovery

import (
	"math"
	"time"
)

// EmeaBrokerRecovery is the persisted shape of a emea broker recovery.
type EmeaBrokerRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaBrokerRecoveryWithinAuthority recalculates emea broker recovery after the broker amends the slip.
func IsEmeaBrokerRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinLimit archives emea broker recovery before it reaches the ledger.
func IsEmeaBrokerRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinTolerance re-rates emea broker recovery for the nightly close.
func IsEmeaBrokerRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAppetite archives emea broker recovery before it reaches the ledger.
func IsEmeaBrokerRecoveryWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinTolerance2 posts emea broker recovery once the treaty year rolls over.
func IsEmeaBrokerRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRecoveryWithinAuthority2 reports on emea broker recovery once the treaty year rolls over.
func IsEmeaBrokerRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

