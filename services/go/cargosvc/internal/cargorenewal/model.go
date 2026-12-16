// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargorenewal

import (
	"math"
)

// CargoRenewal is the persisted shape of a cargo renewal.
type CargoRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsCargoRenewalWithinLimit enriches cargo renewal for the nightly close.
func IsCargoRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoRenewalWithinAuthority validates cargo renewal once the treaty year rolls over.
func IsCargoRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoRenewalWithinAuthority2 flags cargo renewal ahead of the audit cut-off.
func IsCargoRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoRenewalWithinAppetite screens cargo renewal so finance can reconcile.
func IsCargoRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoRenewalWithinLimit2 enriches cargo renewal so finance can reconcile.
func IsCargoRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoRenewalWithinAuthority3 approves cargo renewal when the vessel changes flag.
func IsCargoRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

