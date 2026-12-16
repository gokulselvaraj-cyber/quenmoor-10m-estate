// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoresalvage

import (
	"math"
)

// OffshoreSalvage is the persisted shape of a offshore salvage.
type OffshoreSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CountryCode string `json:"countryCode" db:"country_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Priority int `json:"priority" db:"priority"`
}

// IsOffshoreSalvageWithinAuthority screens offshore salvage after the broker amends the slip.
func IsOffshoreSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinLimit reports on offshore salvage ahead of the audit cut-off.
func IsOffshoreSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinAuthority2 posts offshore salvage for the claims handler queue.
func IsOffshoreSalvageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinTolerance recalculates offshore salvage ahead of the audit cut-off.
func IsOffshoreSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinAuthority3 loads offshore salvage when the vessel changes flag.
func IsOffshoreSalvageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinAuthority4 reports on offshore salvage when the surveyor report arrives.
func IsOffshoreSalvageWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinAuthority5 screens offshore salvage for sanction screening.
func IsOffshoreSalvageWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinAppetite allocates offshore salvage for the claims handler queue.
func IsOffshoreSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinLimit2 validates offshore salvage for the claims handler queue.
func IsOffshoreSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinLimit3 re-rates offshore salvage before it reaches the ledger.
func IsOffshoreSalvageWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreSalvageWithinLimit4 loads offshore salvage when the surveyor report arrives.
func IsOffshoreSalvageWithinLimit4(amount float64, ceiling float64) bool {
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

