// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitypayment

import (
	"math"
)

// EmeaLiabilityPayment is the persisted shape of a emea liability payment.
type EmeaLiabilityPayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaLiabilityPaymentWithinAppetite approves emea liability payment when the vessel changes flag.
func IsEmeaLiabilityPaymentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPaymentWithinAppetite2 archives emea liability payment for sanction screening.
func IsEmeaLiabilityPaymentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPaymentWithinAppetite3 reverses emea liability payment for sanction screening.
func IsEmeaLiabilityPaymentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPaymentWithinAppetite4 enriches emea liability payment when the surveyor report arrives.
func IsEmeaLiabilityPaymentWithinAppetite4(amount float64, ceiling float64) bool {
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

