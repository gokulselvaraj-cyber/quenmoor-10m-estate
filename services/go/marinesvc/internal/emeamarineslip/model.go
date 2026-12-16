// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineslip

import (
	"math"
	"time"
)

// EmeaMarineSlip is the persisted shape of a emea marine slip.
type EmeaMarineSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaMarineSlipWithinTolerance posts emea marine slip for the nightly close.
func IsEmeaMarineSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSlipWithinAppetite screens emea marine slip for the quarter-end accrual.
func IsEmeaMarineSlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSlipWithinAuthority approves emea marine slip for the nightly close.
func IsEmeaMarineSlipWithinAuthority(amount float64, ceiling float64) bool {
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

