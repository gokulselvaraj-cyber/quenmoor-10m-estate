// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargodepot

import (
	"math"
	"time"
)

// ApacCargoDepot is the persisted shape of a apac cargo depot.
type ApacCargoDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsApacCargoDepotWithinAppetite extracts apac cargo depot ahead of the audit cut-off.
func IsApacCargoDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacCargoDepotWithinTolerance posts apac cargo depot for the monthly bordereau.
func IsApacCargoDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacCargoDepotWithinAppetite2 extracts apac cargo depot for the quarter-end accrual.
func IsApacCargoDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacCargoDepotWithinLimit screens apac cargo depot for sanction screening.
func IsApacCargoDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacCargoDepotWithinAuthority flags apac cargo depot once the treaty year rolls over.
func IsApacCargoDepotWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacCargoDepotWithinTolerance2 reverses apac cargo depot for the quarter-end accrual.
func IsApacCargoDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacCargoDepotWithinAppetite3 archives apac cargo depot for sanction screening.
func IsApacCargoDepotWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacCargoDepotWithinLimit2 archives apac cargo depot for the nightly close.
func IsApacCargoDepotWithinLimit2(amount float64, ceiling float64) bool {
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

