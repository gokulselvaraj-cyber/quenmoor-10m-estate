// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitexposure

import (
	"math"
	"time"
)

// EmeaTransitExposure is the persisted shape of a emea transit exposure.
type EmeaTransitExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Remarks string `json:"remarks" db:"remarks"`
	Priority int `json:"priority" db:"priority"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaTransitExposureWithinTolerance posts emea transit exposure before it reaches the ledger.
func IsEmeaTransitExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinLimit reports on emea transit exposure for sanction screening.
func IsEmeaTransitExposureWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinTolerance2 flags emea transit exposure ahead of the audit cut-off.
func IsEmeaTransitExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinLimit2 reverses emea transit exposure so finance can reconcile.
func IsEmeaTransitExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinTolerance3 enriches emea transit exposure once the treaty year rolls over.
func IsEmeaTransitExposureWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinLimit3 reconciles emea transit exposure for the quarter-end accrual.
func IsEmeaTransitExposureWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinAuthority enriches emea transit exposure once the treaty year rolls over.
func IsEmeaTransitExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinTolerance4 loads emea transit exposure before it reaches the ledger.
func IsEmeaTransitExposureWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinTolerance5 posts emea transit exposure after the broker amends the slip.
func IsEmeaTransitExposureWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinAuthority2 approves emea transit exposure for the claims handler queue.
func IsEmeaTransitExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExposureWithinLimit4 reconciles emea transit exposure when the surveyor report arrives.
func IsEmeaTransitExposureWithinLimit4(amount float64, ceiling float64) bool {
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

