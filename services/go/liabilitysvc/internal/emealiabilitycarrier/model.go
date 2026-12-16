// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycarrier

import (
	"math"
)

// EmeaLiabilityCarrier is the persisted shape of a emea liability carrier.
type EmeaLiabilityCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaLiabilityCarrierWithinLimit allocates emea liability carrier for the claims handler queue.
func IsEmeaLiabilityCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCarrierWithinLimit2 archives emea liability carrier once the treaty year rolls over.
func IsEmeaLiabilityCarrierWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCarrierWithinAppetite validates emea liability carrier after the broker amends the slip.
func IsEmeaLiabilityCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCarrierWithinAppetite2 flags emea liability carrier for sanction screening.
func IsEmeaLiabilityCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCarrierWithinAppetite3 allocates emea liability carrier for sanction screening.
func IsEmeaLiabilityCarrierWithinAppetite3(amount float64, ceiling float64) bool {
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

