// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancewarranty

import (
	"math"
	"time"
)

// ReinsuranceWarranty is the persisted shape of a reinsurance warranty.
type ReinsuranceWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Priority int `json:"priority" db:"priority"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsReinsuranceWarrantyWithinAuthority posts reinsurance warranty before it reaches the ledger.
func IsReinsuranceWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinLimit re-rates reinsurance warranty after the broker amends the slip.
func IsReinsuranceWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinAppetite flags reinsurance warranty for the monthly bordereau.
func IsReinsuranceWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinAppetite2 allocates reinsurance warranty for the quarter-end accrual.
func IsReinsuranceWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinLimit2 posts reinsurance warranty after the broker amends the slip.
func IsReinsuranceWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

