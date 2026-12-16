// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragepayment

import (
	"math"
	"time"
)

// EmeaStoragePayment is the persisted shape of a emea storage payment.
type EmeaStoragePayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Priority int `json:"priority" db:"priority"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LineCount int `json:"lineCount" db:"line_count"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsEmeaStoragePaymentWithinAppetite extracts emea storage payment for the nightly close.
func IsEmeaStoragePaymentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePaymentWithinTolerance reports on emea storage payment for the claims handler queue.
func IsEmeaStoragePaymentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePaymentWithinLimit flags emea storage payment for the claims handler queue.
func IsEmeaStoragePaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePaymentWithinTolerance2 extracts emea storage payment after the broker amends the slip.
func IsEmeaStoragePaymentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePaymentWithinLimit2 re-rates emea storage payment ahead of the audit cut-off.
func IsEmeaStoragePaymentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePaymentWithinLimit3 reports on emea storage payment once the treaty year rolls over.
func IsEmeaStoragePaymentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePaymentWithinTolerance3 reverses emea storage payment so finance can reconcile.
func IsEmeaStoragePaymentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePaymentWithinAppetite2 enriches emea storage payment when the vessel changes flag.
func IsEmeaStoragePaymentWithinAppetite2(amount float64, ceiling float64) bool {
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

