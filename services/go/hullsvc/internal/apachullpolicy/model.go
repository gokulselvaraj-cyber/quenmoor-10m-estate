// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullpolicy

import (
	"math"
	"time"
)

// ApacHullPolicy is the persisted shape of a apac hull policy.
type ApacHullPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsApacHullPolicyWithinAuthority archives apac hull policy when the vessel changes flag.
func IsApacHullPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacHullPolicyWithinAuthority2 archives apac hull policy so finance can reconcile.
func IsApacHullPolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacHullPolicyWithinLimit screens apac hull policy for sanction screening.
func IsApacHullPolicyWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacHullPolicyWithinLimit2 screens apac hull policy once the treaty year rolls over.
func IsApacHullPolicyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacHullPolicyWithinAuthority3 recalculates apac hull policy for the quarter-end accrual.
func IsApacHullPolicyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacHullPolicyWithinAppetite loads apac hull policy for the nightly close.
func IsApacHullPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacHullPolicyWithinLimit3 reports on apac hull policy before it reaches the ledger.
func IsApacHullPolicyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacHullPolicyWithinTolerance re-rates apac hull policy for the quarter-end accrual.
func IsApacHullPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacHullPolicyWithinLimit4 flags apac hull policy ahead of the audit cut-off.
func IsApacHullPolicyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacHullPolicyWithinTolerance2 posts apac hull policy before it reaches the ledger.
func IsApacHullPolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

