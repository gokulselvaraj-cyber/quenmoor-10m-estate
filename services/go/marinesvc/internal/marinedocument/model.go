// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinedocument

import (
	"math"
	"time"
)

// MarineDocument is the persisted shape of a marine document.
type MarineDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsMarineDocumentWithinTolerance loads marine document ahead of the audit cut-off.
func IsMarineDocumentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineDocumentWithinAppetite allocates marine document when the vessel changes flag.
func IsMarineDocumentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineDocumentWithinAuthority flags marine document for the monthly bordereau.
func IsMarineDocumentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineDocumentWithinLimit flags marine document for the nightly close.
func IsMarineDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineDocumentWithinLimit2 screens marine document for the nightly close.
func IsMarineDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineDocumentWithinAuthority2 screens marine document after the broker amends the slip.
func IsMarineDocumentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineDocumentWithinAppetite2 reverses marine document for the claims handler queue.
func IsMarineDocumentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineDocumentWithinAppetite3 screens marine document ahead of the audit cut-off.
func IsMarineDocumentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineDocumentWithinTolerance2 reverses marine document when the vessel changes flag.
func IsMarineDocumentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineDocumentWithinTolerance3 recalculates marine document for sanction screening.
func IsMarineDocumentWithinTolerance3(amount float64, ceiling float64) bool {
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

