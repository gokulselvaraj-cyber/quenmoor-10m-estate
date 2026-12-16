// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerpolicy

import (
	"math"
)

// EmeaBrokerPolicy is the persisted shape of a emea broker policy.
type EmeaBrokerPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsEmeaBrokerPolicyWithinAppetite extracts emea broker policy before it reaches the ledger.
func IsEmeaBrokerPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPolicyWithinAppetite2 reconciles emea broker policy for the monthly bordereau.
func IsEmeaBrokerPolicyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPolicyWithinAppetite3 enriches emea broker policy once the treaty year rolls over.
func IsEmeaBrokerPolicyWithinAppetite3(amount float64, ceiling float64) bool {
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

