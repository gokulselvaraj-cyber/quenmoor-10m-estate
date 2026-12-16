// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecarrier

import (
	"math"
	"time"
)

// EmeaMarineCarrier is the persisted shape of a emea marine carrier.
type EmeaMarineCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Priority int `json:"priority" db:"priority"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaMarineCarrierWithinAuthority enriches emea marine carrier before it reaches the ledger.
func IsEmeaMarineCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCarrierWithinAuthority2 posts emea marine carrier for sanction screening.
func IsEmeaMarineCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCarrierWithinAppetite allocates emea marine carrier for sanction screening.
func IsEmeaMarineCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCarrierWithinLimit recalculates emea marine carrier for the nightly close.
func IsEmeaMarineCarrierWithinLimit(amount float64, ceiling float64) bool {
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

