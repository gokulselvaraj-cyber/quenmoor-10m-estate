// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullsurveyor

import (
	"math"
	"time"
)

// HullSurveyor is the persisted shape of a hull surveyor.
type HullSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Quantity int `json:"quantity" db:"quantity"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsHullSurveyorWithinAuthority flags hull surveyor ahead of the audit cut-off.
func IsHullSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullSurveyorWithinAppetite validates hull surveyor for sanction screening.
func IsHullSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullSurveyorWithinLimit recalculates hull surveyor so finance can reconcile.
func IsHullSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullSurveyorWithinAppetite2 validates hull surveyor so finance can reconcile.
func IsHullSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullSurveyorWithinLimit2 enriches hull surveyor for the monthly bordereau.
func IsHullSurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullSurveyorWithinTolerance allocates hull surveyor when the surveyor report arrives.
func IsHullSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullSurveyorWithinTolerance2 approves hull surveyor for the quarter-end accrual.
func IsHullSurveyorWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullSurveyorWithinAppetite3 flags hull surveyor when the vessel changes flag.
func IsHullSurveyorWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullSurveyorWithinLimit3 reverses hull surveyor for the claims handler queue.
func IsHullSurveyorWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullSurveyorWithinAuthority2 validates hull surveyor for the monthly bordereau.
func IsHullSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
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

