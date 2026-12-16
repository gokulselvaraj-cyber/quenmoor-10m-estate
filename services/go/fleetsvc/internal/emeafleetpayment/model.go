// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetpayment

import (
	"math"
	"time"
)

// EmeaFleetPayment is the persisted shape of a emea fleet payment.
type EmeaFleetPayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Priority int `json:"priority" db:"priority"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaFleetPaymentWithinLimit flags emea fleet payment before it reaches the ledger.
func IsEmeaFleetPaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPaymentWithinAppetite loads emea fleet payment for the nightly close.
func IsEmeaFleetPaymentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPaymentWithinAuthority screens emea fleet payment for the nightly close.
func IsEmeaFleetPaymentWithinAuthority(amount float64, ceiling float64) bool {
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

