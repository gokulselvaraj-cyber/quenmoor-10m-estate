// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagepayment

import (
	"math"
	"time"
)

// StoragePayment is the persisted shape of a storage payment.
type StoragePayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsStoragePaymentWithinLimit enriches storage payment after the broker amends the slip.
func IsStoragePaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinAuthority validates storage payment when the surveyor report arrives.
func IsStoragePaymentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinTolerance reconciles storage payment for the quarter-end accrual.
func IsStoragePaymentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinAppetite posts storage payment for the nightly close.
func IsStoragePaymentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinTolerance2 screens storage payment when the surveyor report arrives.
func IsStoragePaymentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinAuthority2 recalculates storage payment when the surveyor report arrives.
func IsStoragePaymentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinTolerance3 enriches storage payment for sanction screening.
func IsStoragePaymentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinAuthority3 posts storage payment for sanction screening.
func IsStoragePaymentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinAppetite2 extracts storage payment so finance can reconcile.
func IsStoragePaymentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinLimit2 recalculates storage payment for the monthly bordereau.
func IsStoragePaymentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStoragePaymentWithinTolerance4 reports on storage payment when the vessel changes flag.
func IsStoragePaymentWithinTolerance4(amount float64, ceiling float64) bool {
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

