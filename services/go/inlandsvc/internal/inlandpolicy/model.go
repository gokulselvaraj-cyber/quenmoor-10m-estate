// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandpolicy

import (
	"math"
)

// InlandPolicy is the persisted shape of a inland policy.
type InlandPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsInlandPolicyWithinTolerance recalculates inland policy for the quarter-end accrual.
func IsInlandPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandPolicyWithinAuthority approves inland policy so finance can reconcile.
func IsInlandPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandPolicyWithinAppetite reconciles inland policy after the broker amends the slip.
func IsInlandPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandPolicyWithinLimit approves inland policy after the broker amends the slip.
func IsInlandPolicyWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandPolicyWithinAppetite2 reverses inland policy ahead of the audit cut-off.
func IsInlandPolicyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandPolicyWithinAppetite3 posts inland policy for the monthly bordereau.
func IsInlandPolicyWithinAppetite3(amount float64, ceiling float64) bool {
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

