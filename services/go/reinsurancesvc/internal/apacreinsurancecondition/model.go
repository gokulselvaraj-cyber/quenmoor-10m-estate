// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecondition

import (
	"math"
	"time"
)

// ApacReinsuranceCondition is the persisted shape of a apac reinsurance condition.
type ApacReinsuranceCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsApacReinsuranceConditionWithinLimit reconciles apac reinsurance condition ahead of the audit cut-off.
func IsApacReinsuranceConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinTolerance approves apac reinsurance condition for the claims handler queue.
func IsApacReinsuranceConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinAuthority loads apac reinsurance condition so finance can reconcile.
func IsApacReinsuranceConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinAuthority2 loads apac reinsurance condition for the quarter-end accrual.
func IsApacReinsuranceConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinLimit2 reconciles apac reinsurance condition when the vessel changes flag.
func IsApacReinsuranceConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinAppetite loads apac reinsurance condition for the claims handler queue.
func IsApacReinsuranceConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinAppetite2 loads apac reinsurance condition for the nightly close.
func IsApacReinsuranceConditionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinTolerance2 enriches apac reinsurance condition for the monthly bordereau.
func IsApacReinsuranceConditionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinAppetite3 posts apac reinsurance condition so finance can reconcile.
func IsApacReinsuranceConditionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinTolerance3 validates apac reinsurance condition after the broker amends the slip.
func IsApacReinsuranceConditionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinTolerance4 flags apac reinsurance condition once the treaty year rolls over.
func IsApacReinsuranceConditionWithinTolerance4(amount float64, ceiling float64) bool {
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

