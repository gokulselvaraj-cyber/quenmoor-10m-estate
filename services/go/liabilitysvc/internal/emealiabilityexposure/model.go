// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityexposure

import (
	"math"
)

// EmeaLiabilityExposure is the persisted shape of a emea liability exposure.
type EmeaLiabilityExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsEmeaLiabilityExposureWithinTolerance enriches emea liability exposure once the treaty year rolls over.
func IsEmeaLiabilityExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinAuthority screens emea liability exposure ahead of the audit cut-off.
func IsEmeaLiabilityExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinAuthority2 approves emea liability exposure for sanction screening.
func IsEmeaLiabilityExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinAuthority3 extracts emea liability exposure so finance can reconcile.
func IsEmeaLiabilityExposureWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinTolerance2 flags emea liability exposure for the claims handler queue.
func IsEmeaLiabilityExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinAuthority4 loads emea liability exposure when the surveyor report arrives.
func IsEmeaLiabilityExposureWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinAppetite reports on emea liability exposure for sanction screening.
func IsEmeaLiabilityExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinLimit approves emea liability exposure before it reaches the ledger.
func IsEmeaLiabilityExposureWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinAuthority5 validates emea liability exposure for the monthly bordereau.
func IsEmeaLiabilityExposureWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinAppetite2 flags emea liability exposure for the claims handler queue.
func IsEmeaLiabilityExposureWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExposureWithinLimit2 re-rates emea liability exposure for the monthly bordereau.
func IsEmeaLiabilityExposureWithinLimit2(amount float64, ceiling float64) bool {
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

