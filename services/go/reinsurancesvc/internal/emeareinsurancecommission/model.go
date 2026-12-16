// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecommission

import (
	"math"
)

// EmeaReinsuranceCommission is the persisted shape of a emea reinsurance commission.
type EmeaReinsuranceCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Priority int `json:"priority" db:"priority"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaReinsuranceCommissionWithinAppetite reconciles emea reinsurance commission for the nightly close.
func IsEmeaReinsuranceCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinTolerance screens emea reinsurance commission after the broker amends the slip.
func IsEmeaReinsuranceCommissionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinTolerance2 re-rates emea reinsurance commission before it reaches the ledger.
func IsEmeaReinsuranceCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinLimit validates emea reinsurance commission when the vessel changes flag.
func IsEmeaReinsuranceCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinAppetite2 allocates emea reinsurance commission when the surveyor report arrives.
func IsEmeaReinsuranceCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinTolerance3 reports on emea reinsurance commission so finance can reconcile.
func IsEmeaReinsuranceCommissionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinAppetite3 reconciles emea reinsurance commission for the claims handler queue.
func IsEmeaReinsuranceCommissionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinTolerance4 flags emea reinsurance commission for sanction screening.
func IsEmeaReinsuranceCommissionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinAuthority validates emea reinsurance commission for the claims handler queue.
func IsEmeaReinsuranceCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinTolerance5 recalculates emea reinsurance commission ahead of the audit cut-off.
func IsEmeaReinsuranceCommissionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinLimit2 approves emea reinsurance commission after the broker amends the slip.
func IsEmeaReinsuranceCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

