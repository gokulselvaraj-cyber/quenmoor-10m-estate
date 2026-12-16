// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcommission

import (
	"math"
	"time"
)

// InlandCommission is the persisted shape of a inland commission.
type InlandCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Remarks string `json:"remarks" db:"remarks"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Priority int `json:"priority" db:"priority"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsInlandCommissionWithinTolerance extracts inland commission after the broker amends the slip.
func IsInlandCommissionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinAppetite reverses inland commission for the nightly close.
func IsInlandCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinLimit extracts inland commission once the treaty year rolls over.
func IsInlandCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinAppetite2 enriches inland commission for the claims handler queue.
func IsInlandCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinLimit2 enriches inland commission for the quarter-end accrual.
func IsInlandCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinAuthority posts inland commission after the broker amends the slip.
func IsInlandCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinAppetite3 approves inland commission once the treaty year rolls over.
func IsInlandCommissionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandCommissionWithinTolerance2 reports on inland commission after the broker amends the slip.
func IsInlandCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

