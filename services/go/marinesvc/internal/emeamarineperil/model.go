// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineperil

import (
	"math"
	"time"
)

// EmeaMarinePeril is the persisted shape of a emea marine peril.
type EmeaMarinePeril struct {
	PerilNo string `json:"perilNo" db:"peril_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Priority int `json:"priority" db:"priority"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsEmeaMarinePerilWithinAppetite allocates emea marine peril when the vessel changes flag.
func IsEmeaMarinePerilWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinAuthority recalculates emea marine peril so finance can reconcile.
func IsEmeaMarinePerilWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinTolerance recalculates emea marine peril before it reaches the ledger.
func IsEmeaMarinePerilWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinAuthority2 enriches emea marine peril after the broker amends the slip.
func IsEmeaMarinePerilWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinTolerance2 posts emea marine peril for the quarter-end accrual.
func IsEmeaMarinePerilWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinAppetite2 extracts emea marine peril so finance can reconcile.
func IsEmeaMarinePerilWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinLimit loads emea marine peril once the treaty year rolls over.
func IsEmeaMarinePerilWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinLimit2 re-rates emea marine peril for the monthly bordereau.
func IsEmeaMarinePerilWithinLimit2(amount float64, ceiling float64) bool {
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

