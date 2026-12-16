// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityrecovery

import (
	"math"
	"time"
)

// LiabilityRecovery is the persisted shape of a liability recovery.
type LiabilityRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Priority int `json:"priority" db:"priority"`
}

// IsLiabilityRecoveryWithinAuthority enriches liability recovery when the surveyor report arrives.
func IsLiabilityRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinLimit reverses liability recovery so finance can reconcile.
func IsLiabilityRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinAuthority2 allocates liability recovery for the monthly bordereau.
func IsLiabilityRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinLimit2 allocates liability recovery before it reaches the ledger.
func IsLiabilityRecoveryWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinAppetite reports on liability recovery when the surveyor report arrives.
func IsLiabilityRecoveryWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinAuthority3 screens liability recovery after the broker amends the slip.
func IsLiabilityRecoveryWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinAuthority4 enriches liability recovery after the broker amends the slip.
func IsLiabilityRecoveryWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinAuthority5 allocates liability recovery for the monthly bordereau.
func IsLiabilityRecoveryWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinAuthority6 reports on liability recovery once the treaty year rolls over.
func IsLiabilityRecoveryWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinTolerance extracts liability recovery for the nightly close.
func IsLiabilityRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinLimit3 enriches liability recovery for the quarter-end accrual.
func IsLiabilityRecoveryWithinLimit3(amount float64, ceiling float64) bool {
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

