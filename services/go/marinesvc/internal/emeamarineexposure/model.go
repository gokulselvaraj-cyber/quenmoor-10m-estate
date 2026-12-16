// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineexposure

import (
	"math"
	"time"
)

// EmeaMarineExposure is the persisted shape of a emea marine exposure.
type EmeaMarineExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsEmeaMarineExposureWithinLimit re-rates emea marine exposure once the treaty year rolls over.
func IsEmeaMarineExposureWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExposureWithinAuthority allocates emea marine exposure when the surveyor report arrives.
func IsEmeaMarineExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExposureWithinAuthority2 approves emea marine exposure for the monthly bordereau.
func IsEmeaMarineExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

