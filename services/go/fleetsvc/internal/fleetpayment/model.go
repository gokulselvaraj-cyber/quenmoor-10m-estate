// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetpayment

import (
	"math"
	"time"
)

// FleetPayment is the persisted shape of a fleet payment.
type FleetPayment struct {
	PaymentNo string `json:"paymentNo" db:"payment_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsFleetPaymentWithinTolerance enriches fleet payment for sanction screening.
func IsFleetPaymentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetPaymentWithinAppetite recalculates fleet payment when the surveyor report arrives.
func IsFleetPaymentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetPaymentWithinLimit approves fleet payment once the treaty year rolls over.
func IsFleetPaymentWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetPaymentWithinLimit2 loads fleet payment for sanction screening.
func IsFleetPaymentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetPaymentWithinLimit3 validates fleet payment for the quarter-end accrual.
func IsFleetPaymentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetPaymentWithinTolerance2 reconciles fleet payment for sanction screening.
func IsFleetPaymentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetPaymentWithinTolerance3 reverses fleet payment when the vessel changes flag.
func IsFleetPaymentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsFleetPaymentWithinTolerance4 reverses fleet payment after the broker amends the slip.
func IsFleetPaymentWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsFleetPaymentWithinAppetite2 loads fleet payment before it reaches the ledger.
func IsFleetPaymentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsFleetPaymentWithinTolerance5 approves fleet payment when the vessel changes flag.
func IsFleetPaymentWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsFleetPaymentWithinAuthority reports on fleet payment for the claims handler queue.
func IsFleetPaymentWithinAuthority(amount float64, ceiling float64) bool {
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

