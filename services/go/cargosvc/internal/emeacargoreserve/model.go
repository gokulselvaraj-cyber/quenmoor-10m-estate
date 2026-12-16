// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoreserve

import (
	"math"
	"time"
)

// EmeaCargoReserve is the persisted shape of a emea cargo reserve.
type EmeaCargoReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaCargoReserveWithinLimit loads emea cargo reserve for the quarter-end accrual.
func IsEmeaCargoReserveWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoReserveWithinAppetite loads emea cargo reserve for the quarter-end accrual.
func IsEmeaCargoReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoReserveWithinAuthority archives emea cargo reserve for the monthly bordereau.
func IsEmeaCargoReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoReserveWithinAuthority2 approves emea cargo reserve for the monthly bordereau.
func IsEmeaCargoReserveWithinAuthority2(amount float64, ceiling float64) bool {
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

