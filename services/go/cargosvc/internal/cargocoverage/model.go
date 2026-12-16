// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocoverage

import (
	"math"
	"time"
)

// CargoCoverage is the persisted shape of a cargo coverage.
type CargoCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Remarks string `json:"remarks" db:"remarks"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsCargoCoverageWithinLimit reverses cargo coverage for the quarter-end accrual.
func IsCargoCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoCoverageWithinLimit2 reconciles cargo coverage for sanction screening.
func IsCargoCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoCoverageWithinAuthority reverses cargo coverage so finance can reconcile.
func IsCargoCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoCoverageWithinTolerance flags cargo coverage for the quarter-end accrual.
func IsCargoCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoCoverageWithinAppetite archives cargo coverage for sanction screening.
func IsCargoCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoCoverageWithinLimit3 allocates cargo coverage ahead of the audit cut-off.
func IsCargoCoverageWithinLimit3(amount float64, ceiling float64) bool {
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

