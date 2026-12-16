// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragehold

import (
	"math"
	"time"
)

// EmeaStorageHold is the persisted shape of a emea storage hold.
type EmeaStorageHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Remarks string `json:"remarks" db:"remarks"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaStorageHoldWithinLimit loads emea storage hold for the monthly bordereau.
func IsEmeaStorageHoldWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageHoldWithinTolerance recalculates emea storage hold before it reaches the ledger.
func IsEmeaStorageHoldWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageHoldWithinTolerance2 approves emea storage hold for the quarter-end accrual.
func IsEmeaStorageHoldWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageHoldWithinAppetite recalculates emea storage hold for the nightly close.
func IsEmeaStorageHoldWithinAppetite(amount float64, ceiling float64) bool {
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

