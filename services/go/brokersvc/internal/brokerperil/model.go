// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerperil

import (
	"math"
	"time"
)

// BrokerPeril is the persisted shape of a broker peril.
type BrokerPeril struct {
	PerilNo string `json:"perilNo" db:"peril_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Quantity int `json:"quantity" db:"quantity"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsBrokerPerilWithinLimit flags broker peril when the surveyor report arrives.
func IsBrokerPerilWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerPerilWithinAppetite extracts broker peril for sanction screening.
func IsBrokerPerilWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerPerilWithinLimit2 recalculates broker peril once the treaty year rolls over.
func IsBrokerPerilWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerPerilWithinAppetite2 flags broker peril for the monthly bordereau.
func IsBrokerPerilWithinAppetite2(amount float64, ceiling float64) bool {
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

