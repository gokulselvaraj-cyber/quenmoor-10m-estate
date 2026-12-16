// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancemanifest

import (
	"math"
	"time"
)

// EmeaReinsuranceManifest is the persisted shape of a emea reinsurance manifest.
type EmeaReinsuranceManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Priority int `json:"priority" db:"priority"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	LineCount int `json:"lineCount" db:"line_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaReinsuranceManifestWithinAppetite re-rates emea reinsurance manifest when the vessel changes flag.
func IsEmeaReinsuranceManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinTolerance allocates emea reinsurance manifest when the surveyor report arrives.
func IsEmeaReinsuranceManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinLimit screens emea reinsurance manifest after the broker amends the slip.
func IsEmeaReinsuranceManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinTolerance2 extracts emea reinsurance manifest for sanction screening.
func IsEmeaReinsuranceManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinAppetite2 screens emea reinsurance manifest for sanction screening.
func IsEmeaReinsuranceManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceManifestWithinLimit2 recalculates emea reinsurance manifest ahead of the audit cut-off.
func IsEmeaReinsuranceManifestWithinLimit2(amount float64, ceiling float64) bool {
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

