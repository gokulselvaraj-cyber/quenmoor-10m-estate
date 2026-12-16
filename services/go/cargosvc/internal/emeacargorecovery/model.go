// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargorecovery

import (
	"math"
	"time"
)

// EmeaCargoRecovery is the persisted shape of a emea cargo recovery.
type EmeaCargoRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Quantity int `json:"quantity" db:"quantity"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsEmeaCargoRecoveryWithinAppetite enriches emea cargo recovery for the monthly bordereau.
func IsEmeaCargoRecoveryWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRecoveryWithinLimit validates emea cargo recovery for the claims handler queue.
func IsEmeaCargoRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRecoveryWithinAuthority screens emea cargo recovery ahead of the audit cut-off.
func IsEmeaCargoRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRecoveryWithinTolerance re-rates emea cargo recovery after the broker amends the slip.
func IsEmeaCargoRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRecoveryWithinAuthority2 recalculates emea cargo recovery so finance can reconcile.
func IsEmeaCargoRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRecoveryWithinAppetite2 loads emea cargo recovery for the nightly close.
func IsEmeaCargoRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRecoveryWithinAppetite3 archives emea cargo recovery after the broker amends the slip.
func IsEmeaCargoRecoveryWithinAppetite3(amount float64, ceiling float64) bool {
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

