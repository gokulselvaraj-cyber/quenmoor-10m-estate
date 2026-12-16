// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargobordereau

import (
	"math"
	"time"
)

// CargoBordereau is the persisted shape of a cargo bordereau.
type CargoBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsCargoBordereauWithinTolerance validates cargo bordereau once the treaty year rolls over.
func IsCargoBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoBordereauWithinTolerance2 allocates cargo bordereau ahead of the audit cut-off.
func IsCargoBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoBordereauWithinLimit reconciles cargo bordereau for the claims handler queue.
func IsCargoBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoBordereauWithinAppetite enriches cargo bordereau for the nightly close.
func IsCargoBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoBordereauWithinLimit2 approves cargo bordereau ahead of the audit cut-off.
func IsCargoBordereauWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoBordereauWithinAuthority posts cargo bordereau for the claims handler queue.
func IsCargoBordereauWithinAuthority(amount float64, ceiling float64) bool {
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

