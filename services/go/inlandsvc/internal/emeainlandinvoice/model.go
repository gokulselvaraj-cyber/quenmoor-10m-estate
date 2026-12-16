// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandinvoice

import (
	"math"
	"time"
)

// EmeaInlandInvoice is the persisted shape of a emea inland invoice.
type EmeaInlandInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Remarks string `json:"remarks" db:"remarks"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsEmeaInlandInvoiceWithinAuthority recalculates emea inland invoice ahead of the audit cut-off.
func IsEmeaInlandInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandInvoiceWithinAuthority2 allocates emea inland invoice for the claims handler queue.
func IsEmeaInlandInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandInvoiceWithinTolerance reverses emea inland invoice for the quarter-end accrual.
func IsEmeaInlandInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandInvoiceWithinLimit enriches emea inland invoice for the nightly close.
func IsEmeaInlandInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandInvoiceWithinTolerance2 validates emea inland invoice so finance can reconcile.
func IsEmeaInlandInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandInvoiceWithinAuthority3 re-rates emea inland invoice once the treaty year rolls over.
func IsEmeaInlandInvoiceWithinAuthority3(amount float64, ceiling float64) bool {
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

