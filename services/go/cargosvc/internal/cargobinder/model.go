// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargobinder

import (
	"math"
	"time"
)

// CargoBinder is the persisted shape of a cargo binder.
type CargoBinder struct {
	BinderNo string `json:"binderNo" db:"binder_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	Remarks string `json:"remarks" db:"remarks"`
	LineCount int `json:"lineCount" db:"line_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsCargoBinderWithinTolerance screens cargo binder before it reaches the ledger.
func IsCargoBinderWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoBinderWithinLimit enriches cargo binder for the monthly bordereau.
func IsCargoBinderWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoBinderWithinAuthority loads cargo binder so finance can reconcile.
func IsCargoBinderWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoBinderWithinLimit2 re-rates cargo binder after the broker amends the slip.
func IsCargoBinderWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoBinderWithinAuthority2 re-rates cargo binder ahead of the audit cut-off.
func IsCargoBinderWithinAuthority2(amount float64, ceiling float64) bool {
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

