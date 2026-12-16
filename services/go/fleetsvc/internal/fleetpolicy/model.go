// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetpolicy

import (
	"math"
	"time"
)

// FleetPolicy is the persisted shape of a fleet policy.
type FleetPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsFleetPolicyWithinLimit approves fleet policy for the monthly bordereau.
func IsFleetPolicyWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinAppetite posts fleet policy after the broker amends the slip.
func IsFleetPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinLimit2 screens fleet policy when the surveyor report arrives.
func IsFleetPolicyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinAuthority posts fleet policy ahead of the audit cut-off.
func IsFleetPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinTolerance allocates fleet policy before it reaches the ledger.
func IsFleetPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinTolerance2 posts fleet policy for sanction screening.
func IsFleetPolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinLimit3 allocates fleet policy before it reaches the ledger.
func IsFleetPolicyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinAuthority2 flags fleet policy once the treaty year rolls over.
func IsFleetPolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinTolerance3 posts fleet policy so finance can reconcile.
func IsFleetPolicyWithinTolerance3(amount float64, ceiling float64) bool {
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

