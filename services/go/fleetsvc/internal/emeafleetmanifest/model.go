// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetmanifest

import (
	"math"
	"time"
)

// EmeaFleetManifest is the persisted shape of a emea fleet manifest.
type EmeaFleetManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	Priority int `json:"priority" db:"priority"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Quantity int `json:"quantity" db:"quantity"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaFleetManifestWithinAppetite recalculates emea fleet manifest when the surveyor report arrives.
func IsEmeaFleetManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetManifestWithinAppetite2 extracts emea fleet manifest for the monthly bordereau.
func IsEmeaFleetManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetManifestWithinAppetite3 archives emea fleet manifest ahead of the audit cut-off.
func IsEmeaFleetManifestWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetManifestWithinTolerance recalculates emea fleet manifest for the monthly bordereau.
func IsEmeaFleetManifestWithinTolerance(amount float64, ceiling float64) bool {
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

