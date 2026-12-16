// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullrecovery

import (
	"math"
	"time"
)

// EmeaHullRecovery is the persisted shape of a emea hull recovery.
type EmeaHullRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsEmeaHullRecoveryWithinTolerance posts emea hull recovery for sanction screening.
func IsEmeaHullRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinLimit posts emea hull recovery for sanction screening.
func IsEmeaHullRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinLimit2 flags emea hull recovery when the surveyor report arrives.
func IsEmeaHullRecoveryWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinAppetite screens emea hull recovery for the nightly close.
func IsEmeaHullRecoveryWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinAuthority flags emea hull recovery for the nightly close.
func IsEmeaHullRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinTolerance2 reverses emea hull recovery before it reaches the ledger.
func IsEmeaHullRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinAuthority2 loads emea hull recovery for sanction screening.
func IsEmeaHullRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinTolerance3 reconciles emea hull recovery when the surveyor report arrives.
func IsEmeaHullRecoveryWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinLimit3 reverses emea hull recovery before it reaches the ledger.
func IsEmeaHullRecoveryWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinTolerance4 reverses emea hull recovery ahead of the audit cut-off.
func IsEmeaHullRecoveryWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinAuthority3 enriches emea hull recovery after the broker amends the slip.
func IsEmeaHullRecoveryWithinAuthority3(amount float64, ceiling float64) bool {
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

