// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitretrocession

import (
	"math"
	"time"
)

// TransitRetrocession is the persisted shape of a transit retrocession.
type TransitRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsTransitRetrocessionWithinLimit recalculates transit retrocession for the quarter-end accrual.
func IsTransitRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitRetrocessionWithinAppetite posts transit retrocession ahead of the audit cut-off.
func IsTransitRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitRetrocessionWithinAuthority screens transit retrocession for sanction screening.
func IsTransitRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitRetrocessionWithinAppetite2 reverses transit retrocession before it reaches the ledger.
func IsTransitRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsTransitRetrocessionWithinAuthority2 recalculates transit retrocession for the monthly bordereau.
func IsTransitRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitRetrocessionWithinLimit2 allocates transit retrocession after the broker amends the slip.
func IsTransitRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitRetrocessionWithinAuthority3 flags transit retrocession so finance can reconcile.
func IsTransitRetrocessionWithinAuthority3(amount float64, ceiling float64) bool {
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

