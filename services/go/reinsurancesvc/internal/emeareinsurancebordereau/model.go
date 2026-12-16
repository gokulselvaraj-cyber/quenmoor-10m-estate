// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancebordereau

import (
	"math"
	"time"
)

// EmeaReinsuranceBordereau is the persisted shape of a emea reinsurance bordereau.
type EmeaReinsuranceBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Quantity int `json:"quantity" db:"quantity"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Remarks string `json:"remarks" db:"remarks"`
}

// IsEmeaReinsuranceBordereauWithinAuthority reconciles emea reinsurance bordereau for the monthly bordereau.
func IsEmeaReinsuranceBordereauWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceBordereauWithinTolerance reverses emea reinsurance bordereau for the quarter-end accrual.
func IsEmeaReinsuranceBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceBordereauWithinAuthority2 loads emea reinsurance bordereau for the quarter-end accrual.
func IsEmeaReinsuranceBordereauWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceBordereauWithinLimit reports on emea reinsurance bordereau for the quarter-end accrual.
func IsEmeaReinsuranceBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceBordereauWithinAppetite validates emea reinsurance bordereau after the broker amends the slip.
func IsEmeaReinsuranceBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceBordereauWithinAppetite2 reverses emea reinsurance bordereau so finance can reconcile.
func IsEmeaReinsuranceBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceBordereauWithinAuthority3 reports on emea reinsurance bordereau for the nightly close.
func IsEmeaReinsuranceBordereauWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceBordereauWithinAppetite3 reports on emea reinsurance bordereau for the monthly bordereau.
func IsEmeaReinsuranceBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

