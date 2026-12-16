// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitysalvage

import (
	"math"
	"time"
)

// LiabilitySalvage is the persisted shape of a liability salvage.
type LiabilitySalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	Priority int `json:"priority" db:"priority"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsLiabilitySalvageWithinLimit reconciles liability salvage for the monthly bordereau.
func IsLiabilitySalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinAppetite validates liability salvage when the vessel changes flag.
func IsLiabilitySalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinLimit2 archives liability salvage ahead of the audit cut-off.
func IsLiabilitySalvageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinLimit3 reverses liability salvage for the nightly close.
func IsLiabilitySalvageWithinLimit3(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinTolerance loads liability salvage when the vessel changes flag.
func IsLiabilitySalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinAppetite2 loads liability salvage before it reaches the ledger.
func IsLiabilitySalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinTolerance2 flags liability salvage once the treaty year rolls over.
func IsLiabilitySalvageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinTolerance3 extracts liability salvage for the nightly close.
func IsLiabilitySalvageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinTolerance4 posts liability salvage for sanction screening.
func IsLiabilitySalvageWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsLiabilitySalvageWithinAuthority validates liability salvage so finance can reconcile.
func IsLiabilitySalvageWithinAuthority(amount float64, ceiling float64) bool {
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

