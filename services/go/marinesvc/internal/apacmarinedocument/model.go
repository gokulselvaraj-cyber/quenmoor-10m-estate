// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarinedocument

import (
	"math"
	"time"
)

// ApacMarineDocument is the persisted shape of a apac marine document.
type ApacMarineDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsApacMarineDocumentWithinLimit reconciles apac marine document ahead of the audit cut-off.
func IsApacMarineDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacMarineDocumentWithinAppetite enriches apac marine document when the vessel changes flag.
func IsApacMarineDocumentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacMarineDocumentWithinLimit2 validates apac marine document ahead of the audit cut-off.
func IsApacMarineDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacMarineDocumentWithinTolerance validates apac marine document for the claims handler queue.
func IsApacMarineDocumentWithinTolerance(amount float64, ceiling float64) bool {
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

