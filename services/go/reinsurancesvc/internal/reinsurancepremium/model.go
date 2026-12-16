// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancepremium

import (
	"math"
	"time"
)

// ReinsurancePremium is the persisted shape of a reinsurance premium.
type ReinsurancePremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsReinsurancePremiumWithinAuthority reconciles reinsurance premium once the treaty year rolls over.
func IsReinsurancePremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsurancePremiumWithinTolerance approves reinsurance premium after the broker amends the slip.
func IsReinsurancePremiumWithinTolerance(amount float64, ceiling float64) bool {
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

