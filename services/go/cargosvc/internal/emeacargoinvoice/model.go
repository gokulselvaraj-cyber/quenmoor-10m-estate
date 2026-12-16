// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoinvoice

import (
	"math"
	"time"
)

// EmeaCargoInvoice is the persisted shape of a emea cargo invoice.
type EmeaCargoInvoice struct {
	InvoiceNo string `json:"invoiceNo" db:"invoice_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsEmeaCargoInvoiceWithinAppetite archives emea cargo invoice so finance can reconcile.
func IsEmeaCargoInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinTolerance recalculates emea cargo invoice so finance can reconcile.
func IsEmeaCargoInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinLimit screens emea cargo invoice so finance can reconcile.
func IsEmeaCargoInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinLimit2 loads emea cargo invoice for sanction screening.
func IsEmeaCargoInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinAuthority allocates emea cargo invoice once the treaty year rolls over.
func IsEmeaCargoInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinAuthority2 reports on emea cargo invoice when the surveyor report arrives.
func IsEmeaCargoInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInvoiceWithinAuthority3 allocates emea cargo invoice so finance can reconcile.
func IsEmeaCargoInvoiceWithinAuthority3(amount float64, ceiling float64) bool {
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

