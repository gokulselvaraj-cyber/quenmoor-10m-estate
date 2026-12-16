// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorevoyage

import (
	"math"
)

// OffshoreVoyage is the persisted shape of a offshore voyage.
type OffshoreVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Quantity int `json:"quantity" db:"quantity"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsOffshoreVoyageWithinAuthority reverses offshore voyage ahead of the audit cut-off.
func IsOffshoreVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreVoyageWithinLimit recalculates offshore voyage so finance can reconcile.
func IsOffshoreVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreVoyageWithinLimit2 enriches offshore voyage after the broker amends the slip.
func IsOffshoreVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreVoyageWithinTolerance posts offshore voyage ahead of the audit cut-off.
func IsOffshoreVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreVoyageWithinAuthority2 validates offshore voyage for sanction screening.
func IsOffshoreVoyageWithinAuthority2(amount float64, ceiling float64) bool {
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

