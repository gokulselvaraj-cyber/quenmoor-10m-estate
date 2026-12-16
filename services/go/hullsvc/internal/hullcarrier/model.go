// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcarrier

import (
	"math"
	"time"
)

// HullCarrier is the persisted shape of a hull carrier.
type HullCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsHullCarrierWithinTolerance enriches hull carrier after the broker amends the slip.
func IsHullCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullCarrierWithinTolerance2 reconciles hull carrier after the broker amends the slip.
func IsHullCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullCarrierWithinAppetite flags hull carrier when the vessel changes flag.
func IsHullCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullCarrierWithinLimit reverses hull carrier ahead of the audit cut-off.
func IsHullCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullCarrierWithinTolerance3 reports on hull carrier when the surveyor report arrives.
func IsHullCarrierWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsHullCarrierWithinLimit2 reconciles hull carrier when the surveyor report arrives.
func IsHullCarrierWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullCarrierWithinAuthority loads hull carrier after the broker amends the slip.
func IsHullCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullCarrierWithinLimit3 flags hull carrier for the monthly bordereau.
func IsHullCarrierWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullCarrierWithinAppetite2 reports on hull carrier once the treaty year rolls over.
func IsHullCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullCarrierWithinAppetite3 recalculates hull carrier for sanction screening.
func IsHullCarrierWithinAppetite3(amount float64, ceiling float64) bool {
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

