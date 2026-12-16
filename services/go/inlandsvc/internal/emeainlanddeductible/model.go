// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlanddeductible

import (
	"math"
	"time"
)

// EmeaInlandDeductible is the persisted shape of a emea inland deductible.
type EmeaInlandDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaInlandDeductibleWithinLimit re-rates emea inland deductible for the claims handler queue.
func IsEmeaInlandDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDeductibleWithinAuthority flags emea inland deductible so finance can reconcile.
func IsEmeaInlandDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDeductibleWithinTolerance extracts emea inland deductible before it reaches the ledger.
func IsEmeaInlandDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDeductibleWithinAppetite screens emea inland deductible before it reaches the ledger.
func IsEmeaInlandDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandDeductibleWithinLimit2 loads emea inland deductible when the vessel changes flag.
func IsEmeaInlandDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

