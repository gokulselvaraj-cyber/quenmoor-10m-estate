// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragesurveyor

import (
	"math"
	"time"
)

// EmeaStorageSurveyor is the persisted shape of a emea storage surveyor.
type EmeaStorageSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaStorageSurveyorWithinLimit re-rates emea storage surveyor for the claims handler queue.
func IsEmeaStorageSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSurveyorWithinAppetite flags emea storage surveyor before it reaches the ledger.
func IsEmeaStorageSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSurveyorWithinLimit2 posts emea storage surveyor for the nightly close.
func IsEmeaStorageSurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSurveyorWithinTolerance posts emea storage surveyor once the treaty year rolls over.
func IsEmeaStorageSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

