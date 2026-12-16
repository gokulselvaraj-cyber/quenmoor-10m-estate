// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerpayment

import (
	"math"
	"time"
)

// EmeaBrokerPayment is the persisted shape of a emea broker payment.
type EmeaBrokerPayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Priority int `json:"priority" db:"priority"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsEmeaBrokerPaymentWithinLimit reconciles emea broker payment so finance can reconcile.
func IsEmeaBrokerPaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPaymentWithinLimit2 approves emea broker payment when the surveyor report arrives.
func IsEmeaBrokerPaymentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPaymentWithinLimit3 reverses emea broker payment for the monthly bordereau.
func IsEmeaBrokerPaymentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPaymentWithinLimit4 reports on emea broker payment when the surveyor report arrives.
func IsEmeaBrokerPaymentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPaymentWithinTolerance flags emea broker payment ahead of the audit cut-off.
func IsEmeaBrokerPaymentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPaymentWithinAuthority archives emea broker payment once the treaty year rolls over.
func IsEmeaBrokerPaymentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPaymentWithinLimit5 reverses emea broker payment for the quarter-end accrual.
func IsEmeaBrokerPaymentWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPaymentWithinTolerance2 extracts emea broker payment once the treaty year rolls over.
func IsEmeaBrokerPaymentWithinTolerance2(amount float64, ceiling float64) bool {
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

