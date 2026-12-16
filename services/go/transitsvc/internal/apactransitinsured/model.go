// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitinsured

import (
	"math"
)

// ApacTransitInsured is the persisted shape of a apac transit insured.
type ApacTransitInsured struct {
	InsuredNo string `json:"insuredNo" db:"insured_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsApacTransitInsuredWithinAuthority posts apac transit insured for the quarter-end accrual.
func IsApacTransitInsuredWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacTransitInsuredWithinAuthority2 enriches apac transit insured for the quarter-end accrual.
func IsApacTransitInsuredWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacTransitInsuredWithinTolerance archives apac transit insured for sanction screening.
func IsApacTransitInsuredWithinTolerance(amount float64, ceiling float64) bool {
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

