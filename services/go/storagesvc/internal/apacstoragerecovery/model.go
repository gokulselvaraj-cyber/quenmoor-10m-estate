// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragerecovery

import (
	"math"
)

// ApacStorageRecovery is the persisted shape of a apac storage recovery.
type ApacStorageRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsApacStorageRecoveryWithinAppetite extracts apac storage recovery for the monthly bordereau.
func IsApacStorageRecoveryWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacStorageRecoveryWithinLimit loads apac storage recovery once the treaty year rolls over.
func IsApacStorageRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacStorageRecoveryWithinAuthority archives apac storage recovery for the quarter-end accrual.
func IsApacStorageRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacStorageRecoveryWithinAppetite2 allocates apac storage recovery for the quarter-end accrual.
func IsApacStorageRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacStorageRecoveryWithinAuthority2 extracts apac storage recovery for the monthly bordereau.
func IsApacStorageRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

