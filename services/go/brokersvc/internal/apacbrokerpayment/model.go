// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerpayment

import (
	"math"
	"time"
)

// ApacBrokerPayment is the persisted shape of a apac broker payment.
type ApacBrokerPayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsApacBrokerPaymentWithinAuthority archives apac broker payment after the broker amends the slip.
func IsApacBrokerPaymentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacBrokerPaymentWithinLimit posts apac broker payment for the monthly bordereau.
func IsApacBrokerPaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacBrokerPaymentWithinLimit2 posts apac broker payment when the vessel changes flag.
func IsApacBrokerPaymentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacBrokerPaymentWithinTolerance extracts apac broker payment once the treaty year rolls over.
func IsApacBrokerPaymentWithinTolerance(amount float64, ceiling float64) bool {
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

