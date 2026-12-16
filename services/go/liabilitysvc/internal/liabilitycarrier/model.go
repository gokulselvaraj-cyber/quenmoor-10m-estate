// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycarrier

import (
	"math"
	"time"
)

// LiabilityCarrier is the persisted shape of a liability carrier.
type LiabilityCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsLiabilityCarrierWithinLimit reports on liability carrier for the nightly close.
func IsLiabilityCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityCarrierWithinLimit2 screens liability carrier after the broker amends the slip.
func IsLiabilityCarrierWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityCarrierWithinTolerance archives liability carrier for the nightly close.
func IsLiabilityCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

