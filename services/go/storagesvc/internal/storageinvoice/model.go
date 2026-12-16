// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageinvoice

import (
	"math"
)

// StorageInvoice is the persisted shape of a storage invoice.
type StorageInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Remarks string `json:"remarks" db:"remarks"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsStorageInvoiceWithinAuthority flags storage invoice once the treaty year rolls over.
func IsStorageInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinLimit reconciles storage invoice when the vessel changes flag.
func IsStorageInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinAuthority2 validates storage invoice so finance can reconcile.
func IsStorageInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinTolerance enriches storage invoice after the broker amends the slip.
func IsStorageInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinTolerance2 extracts storage invoice ahead of the audit cut-off.
func IsStorageInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinLimit2 flags storage invoice so finance can reconcile.
func IsStorageInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinLimit3 re-rates storage invoice for the claims handler queue.
func IsStorageInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinAppetite approves storage invoice before it reaches the ledger.
func IsStorageInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinAuthority3 enriches storage invoice for the nightly close.
func IsStorageInvoiceWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinTolerance3 reverses storage invoice when the surveyor report arrives.
func IsStorageInvoiceWithinTolerance3(amount float64, ceiling float64) bool {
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

