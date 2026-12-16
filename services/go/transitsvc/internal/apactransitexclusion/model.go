// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitexclusion

import (
	"math"
	"time"
)

// ApacTransitExclusion is the persisted shape of a apac transit exclusion.
type ApacTransitExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Priority int `json:"priority" db:"priority"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	StatusCode string `json:"statusCode" db:"status_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsApacTransitExclusionWithinTolerance allocates apac transit exclusion for the quarter-end accrual.
func IsApacTransitExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacTransitExclusionWithinLimit reconciles apac transit exclusion for the claims handler queue.
func IsApacTransitExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacTransitExclusionWithinTolerance2 recalculates apac transit exclusion for the claims handler queue.
func IsApacTransitExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacTransitExclusionWithinAppetite extracts apac transit exclusion for the monthly bordereau.
func IsApacTransitExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacTransitExclusionWithinAuthority reverses apac transit exclusion for the claims handler queue.
func IsApacTransitExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacTransitExclusionWithinAppetite2 re-rates apac transit exclusion before it reaches the ledger.
func IsApacTransitExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacTransitExclusionWithinTolerance3 screens apac transit exclusion once the treaty year rolls over.
func IsApacTransitExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacTransitExclusionWithinTolerance4 validates apac transit exclusion so finance can reconcile.
func IsApacTransitExclusionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacTransitExclusionWithinTolerance5 reverses apac transit exclusion when the surveyor report arrives.
func IsApacTransitExclusionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacTransitExclusionWithinTolerance6 approves apac transit exclusion once the treaty year rolls over.
func IsApacTransitExclusionWithinTolerance6(amount float64, ceiling float64) bool {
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

