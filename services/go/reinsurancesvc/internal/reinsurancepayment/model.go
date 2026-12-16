// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancepayment

import (
	"math"
	"time"
)

// ReinsurancePayment is the persisted shape of a reinsurance payment.
type ReinsurancePayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsReinsurancePaymentWithinLimit posts reinsurance payment after the broker amends the slip.
func IsReinsurancePaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinAuthority enriches reinsurance payment for the monthly bordereau.
func IsReinsurancePaymentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsurancePaymentWithinTolerance reconciles reinsurance payment for the nightly close.
func IsReinsurancePaymentWithinTolerance(amount float64, ceiling float64) bool {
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

