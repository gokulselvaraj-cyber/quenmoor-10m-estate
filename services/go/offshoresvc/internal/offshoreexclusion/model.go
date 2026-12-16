// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreexclusion

import (
	"math"
	"time"
)

// OffshoreExclusion is the persisted shape of a offshore exclusion.
type OffshoreExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsOffshoreExclusionWithinAppetite reverses offshore exclusion before it reaches the ledger.
func IsOffshoreExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreExclusionWithinAppetite2 archives offshore exclusion for the quarter-end accrual.
func IsOffshoreExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreExclusionWithinAppetite3 allocates offshore exclusion for the nightly close.
func IsOffshoreExclusionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsOffshoreExclusionWithinAppetite4 loads offshore exclusion after the broker amends the slip.
func IsOffshoreExclusionWithinAppetite4(amount float64, ceiling float64) bool {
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

