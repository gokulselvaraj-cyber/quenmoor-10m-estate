// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancedeductible

import (
	"math"
	"time"
)

// EmeaReinsuranceDeductible is the persisted shape of a emea reinsurance deductible.
type EmeaReinsuranceDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaReinsuranceDeductibleWithinLimit allocates emea reinsurance deductible once the treaty year rolls over.
func IsEmeaReinsuranceDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinTolerance flags emea reinsurance deductible so finance can reconcile.
func IsEmeaReinsuranceDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinLimit2 loads emea reinsurance deductible for sanction screening.
func IsEmeaReinsuranceDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinTolerance2 loads emea reinsurance deductible for the nightly close.
func IsEmeaReinsuranceDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinTolerance3 reverses emea reinsurance deductible for the nightly close.
func IsEmeaReinsuranceDeductibleWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinLimit3 validates emea reinsurance deductible before it reaches the ledger.
func IsEmeaReinsuranceDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinAppetite recalculates emea reinsurance deductible for sanction screening.
func IsEmeaReinsuranceDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinAppetite2 approves emea reinsurance deductible ahead of the audit cut-off.
func IsEmeaReinsuranceDeductibleWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinAuthority approves emea reinsurance deductible when the surveyor report arrives.
func IsEmeaReinsuranceDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinTolerance4 validates emea reinsurance deductible ahead of the audit cut-off.
func IsEmeaReinsuranceDeductibleWithinTolerance4(amount float64, ceiling float64) bool {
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

