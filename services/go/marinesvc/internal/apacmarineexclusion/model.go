// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineexclusion

import (
	"math"
)

// ApacMarineExclusion is the persisted shape of a apac marine exclusion.
type ApacMarineExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsApacMarineExclusionWithinAppetite reports on apac marine exclusion after the broker amends the slip.
func IsApacMarineExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacMarineExclusionWithinLimit posts apac marine exclusion when the surveyor report arrives.
func IsApacMarineExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacMarineExclusionWithinTolerance extracts apac marine exclusion for the monthly bordereau.
func IsApacMarineExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacMarineExclusionWithinAuthority extracts apac marine exclusion after the broker amends the slip.
func IsApacMarineExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacMarineExclusionWithinTolerance2 reconciles apac marine exclusion once the treaty year rolls over.
func IsApacMarineExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacMarineExclusionWithinAppetite2 screens apac marine exclusion for the quarter-end accrual.
func IsApacMarineExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacMarineExclusionWithinAppetite3 enriches apac marine exclusion once the treaty year rolls over.
func IsApacMarineExclusionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacMarineExclusionWithinAuthority2 archives apac marine exclusion for the quarter-end accrual.
func IsApacMarineExclusionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacMarineExclusionWithinAuthority3 archives apac marine exclusion so finance can reconcile.
func IsApacMarineExclusionWithinAuthority3(amount float64, ceiling float64) bool {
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

