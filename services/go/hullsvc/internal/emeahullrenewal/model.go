// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullrenewal

import (
	"math"
	"time"
)

// EmeaHullRenewal is the persisted shape of a emea hull renewal.
type EmeaHullRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaHullRenewalWithinAuthority reports on emea hull renewal for the monthly bordereau.
func IsEmeaHullRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullRenewalWithinAuthority2 recalculates emea hull renewal for sanction screening.
func IsEmeaHullRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRenewalWithinLimit approves emea hull renewal for the claims handler queue.
func IsEmeaHullRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullRenewalWithinTolerance loads emea hull renewal for the nightly close.
func IsEmeaHullRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullRenewalWithinTolerance2 archives emea hull renewal for the monthly bordereau.
func IsEmeaHullRenewalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRenewalWithinAuthority3 validates emea hull renewal before it reaches the ledger.
func IsEmeaHullRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullRenewalWithinAuthority4 posts emea hull renewal for the claims handler queue.
func IsEmeaHullRenewalWithinAuthority4(amount float64, ceiling float64) bool {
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

