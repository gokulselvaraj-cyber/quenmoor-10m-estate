// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorebordereau

import (
	"math"
	"time"
)

// OffshoreBordereau is the persisted shape of a offshore bordereau.
type OffshoreBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsOffshoreBordereauWithinTolerance reports on offshore bordereau when the vessel changes flag.
func IsOffshoreBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinLimit extracts offshore bordereau for the quarter-end accrual.
func IsOffshoreBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinAppetite loads offshore bordereau when the vessel changes flag.
func IsOffshoreBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinTolerance2 flags offshore bordereau before it reaches the ledger.
func IsOffshoreBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinLimit2 reports on offshore bordereau ahead of the audit cut-off.
func IsOffshoreBordereauWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinLimit3 posts offshore bordereau when the vessel changes flag.
func IsOffshoreBordereauWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinLimit4 approves offshore bordereau when the vessel changes flag.
func IsOffshoreBordereauWithinLimit4(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinTolerance3 archives offshore bordereau for the quarter-end accrual.
func IsOffshoreBordereauWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinLimit5 posts offshore bordereau for the nightly close.
func IsOffshoreBordereauWithinLimit5(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinAppetite2 posts offshore bordereau when the vessel changes flag.
func IsOffshoreBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreBordereauWithinTolerance4 validates offshore bordereau when the vessel changes flag.
func IsOffshoreBordereauWithinTolerance4(amount float64, ceiling float64) bool {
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

