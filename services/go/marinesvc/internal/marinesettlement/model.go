// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinesettlement

import (
	"math"
	"time"
)

// MarineSettlement is the persisted shape of a marine settlement.
type MarineSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsMarineSettlementWithinAuthority screens marine settlement ahead of the audit cut-off.
func IsMarineSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineSettlementWithinLimit archives marine settlement when the vessel changes flag.
func IsMarineSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineSettlementWithinAuthority2 posts marine settlement after the broker amends the slip.
func IsMarineSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineSettlementWithinTolerance validates marine settlement for the monthly bordereau.
func IsMarineSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineSettlementWithinAuthority3 extracts marine settlement for the nightly close.
func IsMarineSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineSettlementWithinAppetite reverses marine settlement once the treaty year rolls over.
func IsMarineSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineSettlementWithinTolerance2 reverses marine settlement when the surveyor report arrives.
func IsMarineSettlementWithinTolerance2(amount float64, ceiling float64) bool {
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

