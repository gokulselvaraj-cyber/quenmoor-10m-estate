// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargodeductible

import (
	"math"
	"time"
)

// CargoDeductible is the persisted shape of a cargo deductible.
type CargoDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsCargoDeductibleWithinTolerance recalculates cargo deductible for the quarter-end accrual.
func IsCargoDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinAppetite re-rates cargo deductible when the surveyor report arrives.
func IsCargoDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinAppetite2 approves cargo deductible for the quarter-end accrual.
func IsCargoDeductibleWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinAuthority screens cargo deductible when the vessel changes flag.
func IsCargoDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinAppetite3 approves cargo deductible once the treaty year rolls over.
func IsCargoDeductibleWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinLimit enriches cargo deductible once the treaty year rolls over.
func IsCargoDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinAuthority2 approves cargo deductible so finance can reconcile.
func IsCargoDeductibleWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinAppetite4 reverses cargo deductible for sanction screening.
func IsCargoDeductibleWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinAuthority3 validates cargo deductible for the nightly close.
func IsCargoDeductibleWithinAuthority3(amount float64, ceiling float64) bool {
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

