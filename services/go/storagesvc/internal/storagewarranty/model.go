// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagewarranty

import (
	"math"
	"time"
)

// StorageWarranty is the persisted shape of a storage warranty.
type StorageWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsStorageWarrantyWithinTolerance enriches storage warranty for the claims handler queue.
func IsStorageWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinAppetite approves storage warranty so finance can reconcile.
func IsStorageWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinAuthority screens storage warranty ahead of the audit cut-off.
func IsStorageWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinTolerance2 archives storage warranty once the treaty year rolls over.
func IsStorageWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinLimit loads storage warranty when the surveyor report arrives.
func IsStorageWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinAuthority2 archives storage warranty once the treaty year rolls over.
func IsStorageWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinTolerance3 reports on storage warranty so finance can reconcile.
func IsStorageWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinAppetite2 reverses storage warranty once the treaty year rolls over.
func IsStorageWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinAuthority3 loads storage warranty for the quarter-end accrual.
func IsStorageWarrantyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStorageWarrantyWithinAuthority4 screens storage warranty so finance can reconcile.
func IsStorageWarrantyWithinAuthority4(amount float64, ceiling float64) bool {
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

