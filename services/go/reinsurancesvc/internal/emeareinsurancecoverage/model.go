// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecoverage

import (
	"math"
	"time"
)

// EmeaReinsuranceCoverage is the persisted shape of a emea reinsurance coverage.
type EmeaReinsuranceCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	Priority int `json:"priority" db:"priority"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsEmeaReinsuranceCoverageWithinAppetite validates emea reinsurance coverage after the broker amends the slip.
func IsEmeaReinsuranceCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCoverageWithinLimit enriches emea reinsurance coverage for the nightly close.
func IsEmeaReinsuranceCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCoverageWithinLimit2 loads emea reinsurance coverage for the claims handler queue.
func IsEmeaReinsuranceCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCoverageWithinAuthority posts emea reinsurance coverage when the vessel changes flag.
func IsEmeaReinsuranceCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

