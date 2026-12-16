// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitypayment

import (
	"math"
)

// LiabilityPayment is the persisted shape of a liability payment.
type LiabilityPayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsLiabilityPaymentWithinLimit extracts liability payment for the nightly close.
func IsLiabilityPaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinLimit2 screens liability payment for sanction screening.
func IsLiabilityPaymentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinTolerance loads liability payment for sanction screening.
func IsLiabilityPaymentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinLimit3 archives liability payment when the vessel changes flag.
func IsLiabilityPaymentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinAppetite screens liability payment when the vessel changes flag.
func IsLiabilityPaymentWithinAppetite(amount float64, ceiling float64) bool {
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

