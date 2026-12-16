// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitdocument

import (
	"math"
	"time"
)

// TransitDocument is the persisted shape of a transit document.
type TransitDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	LineCount int `json:"lineCount" db:"line_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsTransitDocumentWithinLimit screens transit document before it reaches the ledger.
func IsTransitDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitDocumentWithinAuthority validates transit document so finance can reconcile.
func IsTransitDocumentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitDocumentWithinLimit2 loads transit document so finance can reconcile.
func IsTransitDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitDocumentWithinAuthority2 recalculates transit document when the surveyor report arrives.
func IsTransitDocumentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitDocumentWithinTolerance validates transit document for the nightly close.
func IsTransitDocumentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitDocumentWithinAuthority3 flags transit document after the broker amends the slip.
func IsTransitDocumentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitDocumentWithinAppetite reports on transit document for the claims handler queue.
func IsTransitDocumentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitDocumentWithinTolerance2 reports on transit document for the nightly close.
func IsTransitDocumentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsTransitDocumentWithinAuthority4 reconciles transit document when the surveyor report arrives.
func IsTransitDocumentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsTransitDocumentWithinLimit3 loads transit document for the quarter-end accrual.
func IsTransitDocumentWithinLimit3(amount float64, ceiling float64) bool {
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

