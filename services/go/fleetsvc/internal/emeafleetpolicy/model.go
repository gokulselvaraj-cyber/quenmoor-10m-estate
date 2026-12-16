// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetpolicy

import (
	"math"
)

// EmeaFleetPolicy is the persisted shape of a emea fleet policy.
type EmeaFleetPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaFleetPolicyWithinLimit extracts emea fleet policy after the broker amends the slip.
func IsEmeaFleetPolicyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinAppetite approves emea fleet policy when the surveyor report arrives.
func IsEmeaFleetPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinLimit2 screens emea fleet policy for the nightly close.
func IsEmeaFleetPolicyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinLimit3 reverses emea fleet policy so finance can reconcile.
func IsEmeaFleetPolicyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinAuthority loads emea fleet policy for the quarter-end accrual.
func IsEmeaFleetPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinLimit4 reverses emea fleet policy before it reaches the ledger.
func IsEmeaFleetPolicyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinAuthority2 re-rates emea fleet policy for sanction screening.
func IsEmeaFleetPolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinAppetite2 recalculates emea fleet policy for sanction screening.
func IsEmeaFleetPolicyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinTolerance flags emea fleet policy so finance can reconcile.
func IsEmeaFleetPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinLimit5 reverses emea fleet policy for the nightly close.
func IsEmeaFleetPolicyWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPolicyWithinAppetite3 extracts emea fleet policy so finance can reconcile.
func IsEmeaFleetPolicyWithinAppetite3(amount float64, ceiling float64) bool {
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

