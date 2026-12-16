// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectinsured

import (
	"math"
)

// EmeaProjectInsured is the persisted shape of a emea project insured.
type EmeaProjectInsured struct {
	InsuredNo string `json:"insuredNo" db:"insured_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaProjectInsuredWithinLimit validates emea project insured for the monthly bordereau.
func IsEmeaProjectInsuredWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInsuredWithinAppetite extracts emea project insured for sanction screening.
func IsEmeaProjectInsuredWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInsuredWithinAppetite2 validates emea project insured when the vessel changes flag.
func IsEmeaProjectInsuredWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInsuredWithinTolerance reports on emea project insured when the surveyor report arrives.
func IsEmeaProjectInsuredWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInsuredWithinAuthority enriches emea project insured after the broker amends the slip.
func IsEmeaProjectInsuredWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInsuredWithinAppetite3 archives emea project insured for the claims handler queue.
func IsEmeaProjectInsuredWithinAppetite3(amount float64, ceiling float64) bool {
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

