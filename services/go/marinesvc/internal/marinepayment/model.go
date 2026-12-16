// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinepayment

import (
	"math"
	"time"
)

// MarinePayment is the persisted shape of a marine payment.
type MarinePayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsMarinePaymentWithinLimit recalculates marine payment after the broker amends the slip.
func IsMarinePaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarinePaymentWithinAuthority enriches marine payment when the vessel changes flag.
func IsMarinePaymentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarinePaymentWithinLimit2 validates marine payment before it reaches the ledger.
func IsMarinePaymentWithinLimit2(amount float64, ceiling float64) bool {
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

