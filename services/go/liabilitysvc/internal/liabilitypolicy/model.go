// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitypolicy

import (
	"math"
	"time"
)

// LiabilityPolicy is the persisted shape of a liability policy.
type LiabilityPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsLiabilityPolicyWithinAuthority re-rates liability policy for the claims handler queue.
func IsLiabilityPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinTolerance re-rates liability policy before it reaches the ledger.
func IsLiabilityPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinLimit enriches liability policy for the quarter-end accrual.
func IsLiabilityPolicyWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinAppetite loads liability policy for the monthly bordereau.
func IsLiabilityPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinLimit2 archives liability policy so finance can reconcile.
func IsLiabilityPolicyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinAppetite2 extracts liability policy when the vessel changes flag.
func IsLiabilityPolicyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinAppetite3 reconciles liability policy before it reaches the ledger.
func IsLiabilityPolicyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinAppetite4 allocates liability policy for the quarter-end accrual.
func IsLiabilityPolicyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinTolerance2 screens liability policy for the nightly close.
func IsLiabilityPolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinAuthority2 approves liability policy for the quarter-end accrual.
func IsLiabilityPolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinAppetite5 loads liability policy for the monthly bordereau.
func IsLiabilityPolicyWithinAppetite5(amount float64, ceiling float64) bool {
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

