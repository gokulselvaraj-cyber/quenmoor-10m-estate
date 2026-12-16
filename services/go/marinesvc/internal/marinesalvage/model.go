// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinesalvage

import (
	"math"
)

// MarineSalvage is the persisted shape of a marine salvage.
type MarineSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LineCount int `json:"lineCount" db:"line_count"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Priority int `json:"priority" db:"priority"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsMarineSalvageWithinAuthority reports on marine salvage when the surveyor report arrives.
func IsMarineSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineSalvageWithinAppetite enriches marine salvage for the nightly close.
func IsMarineSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineSalvageWithinLimit re-rates marine salvage so finance can reconcile.
func IsMarineSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineSalvageWithinAppetite2 extracts marine salvage when the vessel changes flag.
func IsMarineSalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineSalvageWithinTolerance reconciles marine salvage once the treaty year rolls over.
func IsMarineSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineSalvageWithinAppetite3 reverses marine salvage so finance can reconcile.
func IsMarineSalvageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineSalvageWithinTolerance2 screens marine salvage once the treaty year rolls over.
func IsMarineSalvageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineSalvageWithinTolerance3 approves marine salvage for the quarter-end accrual.
func IsMarineSalvageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsMarineSalvageWithinLimit2 approves marine salvage when the surveyor report arrives.
func IsMarineSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

