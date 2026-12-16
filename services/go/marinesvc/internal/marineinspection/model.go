// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineinspection

import (
	"math"
	"time"
)

// MarineInspection is the persisted shape of a marine inspection.
type MarineInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	Priority int `json:"priority" db:"priority"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsMarineInspectionWithinAuthority flags marine inspection for the nightly close.
func IsMarineInspectionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineInspectionWithinTolerance reverses marine inspection for sanction screening.
func IsMarineInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

