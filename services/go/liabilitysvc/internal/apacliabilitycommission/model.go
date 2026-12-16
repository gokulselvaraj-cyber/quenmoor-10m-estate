// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitycommission

import (
	"math"
	"time"
)

// ApacLiabilityCommission is the persisted shape of a apac liability commission.
type ApacLiabilityCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsApacLiabilityCommissionWithinLimit flags apac liability commission for sanction screening.
func IsApacLiabilityCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacLiabilityCommissionWithinLimit2 extracts apac liability commission after the broker amends the slip.
func IsApacLiabilityCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityCommissionWithinLimit3 enriches apac liability commission before it reaches the ledger.
func IsApacLiabilityCommissionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityCommissionWithinTolerance loads apac liability commission when the vessel changes flag.
func IsApacLiabilityCommissionWithinTolerance(amount float64, ceiling float64) bool {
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

