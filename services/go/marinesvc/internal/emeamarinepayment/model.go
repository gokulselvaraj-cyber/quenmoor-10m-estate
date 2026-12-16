// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinepayment

import (
	"math"
	"time"
)

// EmeaMarinePayment is the persisted shape of a emea marine payment.
type EmeaMarinePayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	Quantity int `json:"quantity" db:"quantity"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaMarinePaymentWithinAuthority loads emea marine payment for the nightly close.
func IsEmeaMarinePaymentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePaymentWithinTolerance recalculates emea marine payment for sanction screening.
func IsEmeaMarinePaymentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePaymentWithinTolerance2 reverses emea marine payment once the treaty year rolls over.
func IsEmeaMarinePaymentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePaymentWithinLimit reverses emea marine payment when the vessel changes flag.
func IsEmeaMarinePaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePaymentWithinTolerance3 posts emea marine payment so finance can reconcile.
func IsEmeaMarinePaymentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePaymentWithinAuthority2 loads emea marine payment so finance can reconcile.
func IsEmeaMarinePaymentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePaymentWithinAuthority3 approves emea marine payment for the monthly bordereau.
func IsEmeaMarinePaymentWithinAuthority3(amount float64, ceiling float64) bool {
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

