// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinevoyage

import (
	"math"
	"time"
)

// MarineVoyage is the persisted shape of a marine voyage.
type MarineVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Priority int `json:"priority" db:"priority"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsMarineVoyageWithinAuthority allocates marine voyage so finance can reconcile.
func IsMarineVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineVoyageWithinTolerance enriches marine voyage for the quarter-end accrual.
func IsMarineVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineVoyageWithinAuthority2 posts marine voyage when the vessel changes flag.
func IsMarineVoyageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineVoyageWithinAppetite enriches marine voyage once the treaty year rolls over.
func IsMarineVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineVoyageWithinAppetite2 validates marine voyage for the monthly bordereau.
func IsMarineVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

