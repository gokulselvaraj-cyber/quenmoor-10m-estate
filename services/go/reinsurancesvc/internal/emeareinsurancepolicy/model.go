// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancepolicy

import (
	"math"
	"time"
)

// EmeaReinsurancePolicy is the persisted shape of a emea reinsurance policy.
type EmeaReinsurancePolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Remarks string `json:"remarks" db:"remarks"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaReinsurancePolicyWithinLimit extracts emea reinsurance policy for sanction screening.
func IsEmeaReinsurancePolicyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinLimit2 enriches emea reinsurance policy for sanction screening.
func IsEmeaReinsurancePolicyWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

