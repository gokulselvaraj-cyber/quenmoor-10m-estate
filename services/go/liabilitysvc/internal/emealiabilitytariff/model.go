// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitytariff

import (
	"math"
	"time"
)

// EmeaLiabilityTariff is the persisted shape of a emea liability tariff.
type EmeaLiabilityTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaLiabilityTariffWithinTolerance re-rates emea liability tariff when the vessel changes flag.
func IsEmeaLiabilityTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinLimit re-rates emea liability tariff for the monthly bordereau.
func IsEmeaLiabilityTariffWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinLimit2 flags emea liability tariff for the quarter-end accrual.
func IsEmeaLiabilityTariffWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinTolerance2 approves emea liability tariff when the surveyor report arrives.
func IsEmeaLiabilityTariffWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinAppetite reports on emea liability tariff after the broker amends the slip.
func IsEmeaLiabilityTariffWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinLimit3 reverses emea liability tariff before it reaches the ledger.
func IsEmeaLiabilityTariffWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinAppetite2 flags emea liability tariff after the broker amends the slip.
func IsEmeaLiabilityTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityTariffWithinLimit4 flags emea liability tariff for the monthly bordereau.
func IsEmeaLiabilityTariffWithinLimit4(amount float64, ceiling float64) bool {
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

