// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageslip

import (
	"math"
	"time"
)

// EmeaStorageSlip is the persisted shape of a emea storage slip.
type EmeaStorageSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaStorageSlipWithinAuthority recalculates emea storage slip so finance can reconcile.
func IsEmeaStorageSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSlipWithinLimit posts emea storage slip ahead of the audit cut-off.
func IsEmeaStorageSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSlipWithinAppetite validates emea storage slip for the quarter-end accrual.
func IsEmeaStorageSlipWithinAppetite(amount float64, ceiling float64) bool {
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

