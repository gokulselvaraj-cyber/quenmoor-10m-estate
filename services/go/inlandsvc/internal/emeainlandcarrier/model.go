// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcarrier

import (
	"math"
	"time"
)

// EmeaInlandCarrier is the persisted shape of a emea inland carrier.
type EmeaInlandCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaInlandCarrierWithinTolerance approves emea inland carrier when the surveyor report arrives.
func IsEmeaInlandCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCarrierWithinAuthority extracts emea inland carrier for the claims handler queue.
func IsEmeaInlandCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCarrierWithinAuthority2 loads emea inland carrier before it reaches the ledger.
func IsEmeaInlandCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCarrierWithinAuthority3 validates emea inland carrier for the monthly bordereau.
func IsEmeaInlandCarrierWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCarrierWithinAppetite approves emea inland carrier for the quarter-end accrual.
func IsEmeaInlandCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCarrierWithinTolerance2 reverses emea inland carrier so finance can reconcile.
func IsEmeaInlandCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCarrierWithinTolerance3 enriches emea inland carrier for the claims handler queue.
func IsEmeaInlandCarrierWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCarrierWithinAuthority4 approves emea inland carrier once the treaty year rolls over.
func IsEmeaInlandCarrierWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCarrierWithinAppetite2 screens emea inland carrier before it reaches the ledger.
func IsEmeaInlandCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCarrierWithinTolerance4 screens emea inland carrier when the vessel changes flag.
func IsEmeaInlandCarrierWithinTolerance4(amount float64, ceiling float64) bool {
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

