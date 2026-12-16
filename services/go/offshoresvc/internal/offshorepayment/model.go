// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorepayment

import (
	"math"
	"time"
)

// OffshorePayment is the persisted shape of a offshore payment.
type OffshorePayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	LineCount int `json:"lineCount" db:"line_count"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Quantity int `json:"quantity" db:"quantity"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsOffshorePaymentWithinAuthority enriches offshore payment when the surveyor report arrives.
func IsOffshorePaymentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshorePaymentWithinLimit re-rates offshore payment when the surveyor report arrives.
func IsOffshorePaymentWithinLimit(amount float64, ceiling float64) bool {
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

