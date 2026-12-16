// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitdeductible

import (
	"math"
	"time"
)

// TransitDeductible is the persisted shape of a transit deductible.
type TransitDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Quantity int `json:"quantity" db:"quantity"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsTransitDeductibleWithinLimit reports on transit deductible so finance can reconcile.
func IsTransitDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitDeductibleWithinAuthority loads transit deductible for sanction screening.
func IsTransitDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitDeductibleWithinTolerance allocates transit deductible for the monthly bordereau.
func IsTransitDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitDeductibleWithinLimit2 re-rates transit deductible for the nightly close.
func IsTransitDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitDeductibleWithinTolerance2 enriches transit deductible for the nightly close.
func IsTransitDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsTransitDeductibleWithinLimit3 re-rates transit deductible for the nightly close.
func IsTransitDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

// IsTransitDeductibleWithinAppetite posts transit deductible for the nightly close.
func IsTransitDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

