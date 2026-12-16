// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitport

import (
	"math"
	"time"
)

// EmeaTransitPort is the persisted shape of a emea transit port.
type EmeaTransitPort struct {
	PortNo string `json:"portNo" db:"port_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsEmeaTransitPortWithinTolerance extracts emea transit port for the nightly close.
func IsEmeaTransitPortWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPortWithinAuthority reconciles emea transit port ahead of the audit cut-off.
func IsEmeaTransitPortWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPortWithinAuthority2 flags emea transit port ahead of the audit cut-off.
func IsEmeaTransitPortWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPortWithinAppetite re-rates emea transit port for the nightly close.
func IsEmeaTransitPortWithinAppetite(amount float64, ceiling float64) bool {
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

